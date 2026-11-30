const fs = require('fs/promises');
const path = require('path');
const crypto = require('crypto');
const net = require('net');
const dns = require('dns').promises;

const CACHE_DIR = path.join(__dirname, 'cache', 'gifs');
const PUBLIC_DIR = path.join(__dirname, 'public');
const MAX_GIF_BYTES = Math.max(64 * 1024, Number(process.env.GIF_MAX_BYTES || 3 * 1024 * 1024));
const CACHE_TTL_HOURS = Math.max(1, Number(process.env.GIF_CACHE_TTL_HOURS || 168));
const FETCH_TIMEOUT_MS = Math.max(1000, Number(process.env.GIF_FETCH_TIMEOUT_MS || 12000));

function gifCacheKey(source) {
    return crypto.createHash('sha256').update(String(source || '')).digest('hex').slice(0, 16);
}

function ehGif(buffer) {
    if (!Buffer.isBuffer(buffer) || buffer.length < 6) return false;
    const assinatura = buffer.subarray(0, 6).toString('ascii');
    return assinatura === 'GIF87a' || assinatura === 'GIF89a';
}

function ipv4Privado(ip) {
    if (net.isIP(ip) !== 4) return false;
    const [a, b] = ip.split('.').map(Number);
    return a === 0
        || a === 10
        || a === 127
        || (a === 169 && b === 254)
        || (a === 172 && b >= 16 && b <= 31)
        || (a === 192 && b === 168)
        || (a >= 224); // multicast/reservado
}

function ipv6Privado(ip) {
    if (net.isIP(ip) !== 6) return false;
    const valor = ip.toLowerCase();
    return valor === '::'
        || valor === '::1'
        || valor.startsWith('fc')
        || valor.startsWith('fd')
        || valor.startsWith('fe8')
        || valor.startsWith('fe9')
        || valor.startsWith('fea')
        || valor.startsWith('feb');
}

async function hostRemotoPermitido(url) {
    const host = url.hostname.toLowerCase();
    if (!host || host === 'localhost' || host.endsWith('.local')) return false;
    if (ipv4Privado(host) || ipv6Privado(host)) return false;

    // Evita que um hostname aparentemente público resolva para a rede local.
    try {
        const enderecos = await dns.lookup(host, { all: true, verbatim: true });
        if (!enderecos.length) throw new Error('Host do GIF não possui endereço de rede válido.');
        return enderecos.every(({ address }) => !ipv4Privado(address) && !ipv6Privado(address));
    } catch (err) {
        if (err && String(err.message || '').includes('não possui endereço')) throw err;
        throw new Error('Não foi possível resolver o host do GIF. Verifique a conexão com a internet/DNS do backend.');
    }
}

async function urlRemotaValida(source) {
    let url;
    try {
        url = new URL(source);
    } catch {
        return null;
    }
    if (!['http:', 'https:'].includes(url.protocol)) return null;
    if (!(await hostRemotoPermitido(url))) return null;
    return url;
}

async function lerGifLocal(source) {
    if (!String(source).startsWith('/media/')) return null;
    const relativo = String(source).replace(/^\/+/, '');
    const absoluto = path.resolve(PUBLIC_DIR, relativo);
    const raizPublica = path.resolve(PUBLIC_DIR) + path.sep;
    if (!absoluto.startsWith(raizPublica)) throw new Error('Caminho local de GIF inválido.');

    const buffer = await fs.readFile(absoluto);
    if (buffer.length > MAX_GIF_BYTES) throw new Error(`GIF local excede o limite de ${MAX_GIF_BYTES} bytes.`);
    if (!ehGif(buffer)) throw new Error('Arquivo local não é um GIF válido.');
    return { buffer, origemCache: 'local' };
}

async function lerCache(caminho) {
    try {
        const [buffer, stat] = await Promise.all([fs.readFile(caminho), fs.stat(caminho)]);
        if (!ehGif(buffer) || buffer.length > MAX_GIF_BYTES) return null;
        return { buffer, stat };
    } catch {
        return null;
    }
}

async function baixarComLimite(response, controller) {
    if (!response.body) throw new Error('Resposta do GIF não possui corpo.');
    const reader = response.body.getReader();
    const partes = [];
    let total = 0;

    try {
        while (true) {
            const { done, value } = await reader.read();
            if (done) break;
            if (!value?.length) continue;
            total += value.length;
            if (total > MAX_GIF_BYTES) {
                controller.abort();
                throw new Error(`GIF remoto excede o limite de ${MAX_GIF_BYTES} bytes.`);
            }
            partes.push(Buffer.from(value));
        }
    } finally {
        reader.releaseLock();
    }
    return Buffer.concat(partes, total);
}

async function fetchComRedirectSeguro(source, controller) {
    let atual = await urlRemotaValida(source);
    if (!atual) throw new Error('URL do GIF não é permitida. Use http/https público ou /media/... local.');

    for (let redirecionamentos = 0; redirecionamentos <= 5; redirecionamentos++) {
        const response = await fetch(atual, {
            redirect: 'manual',
            signal: controller.signal,
            headers: { 'User-Agent': 'FITID/1.0 GIF cache' }
        });

        if (![301, 302, 303, 307, 308].includes(response.status)) return response;
        if (redirecionamentos === 5) throw new Error('GIF excedeu o limite de redirecionamentos.');

        const location = response.headers.get('location');
        if (!location) throw new Error('Redirecionamento do GIF não informou destino.');
        const proxima = new URL(location, atual);
        atual = await urlRemotaValida(proxima.toString());
        if (!atual) throw new Error('Redirecionamento do GIF apontou para um destino não permitido.');
    }

    throw new Error('Não foi possível resolver a URL do GIF.');
}

async function baixarGifRemoto(source, caminhoCache) {
    const controller = new AbortController();
    const timeout = setTimeout(() => controller.abort(), FETCH_TIMEOUT_MS);
    try {
        const response = await fetchComRedirectSeguro(source, controller);
        if (!response.ok) throw new Error(`Servidor do GIF respondeu HTTP ${response.status}.`);

        const tamanhoDeclarado = Number(response.headers.get('content-length') || 0);
        if (tamanhoDeclarado > MAX_GIF_BYTES) throw new Error(`GIF remoto excede o limite de ${MAX_GIF_BYTES} bytes.`);

        const buffer = await baixarComLimite(response, controller);
        if (!ehGif(buffer)) throw new Error('A URL cadastrada não retornou um GIF válido.');

        await fs.mkdir(CACHE_DIR, { recursive: true });
        const temporario = `${caminhoCache}.tmp-${process.pid}-${Date.now()}`;
        try {
            await fs.writeFile(temporario, buffer);
            await fs.rename(temporario, caminhoCache);
        } catch (err) {
            await fs.rm(temporario, { force: true }).catch(() => {});
            throw err;
        }
        return { buffer, origemCache: 'miss' };
    } catch (err) {
        if (err?.name === 'AbortError') throw new Error('Tempo limite excedido ao obter o GIF.');
        throw err;
    } finally {
        clearTimeout(timeout);
    }
}

async function obterGif(source) {
    const origem = String(source || '').trim();
    if (!origem) throw new Error('Exercício não possui GIF cadastrado.');

    const local = await lerGifLocal(origem);
    if (local) return local;

    const chave = gifCacheKey(origem);
    const caminhoCache = path.join(CACHE_DIR, `${chave}.gif`);
    const cache = await lerCache(caminhoCache);
    if (cache) {
        const idadeMs = Date.now() - cache.stat.mtimeMs;
        if (idadeMs <= CACHE_TTL_HOURS * 60 * 60 * 1000) {
            return { buffer: cache.buffer, origemCache: 'hit' };
        }
    }

    try {
        return await baixarGifRemoto(origem, caminhoCache);
    } catch (err) {
        // Para apresentação, um cache antigo válido é melhor do que perder a animação
        // por indisponibilidade temporária da internet externa.
        if (cache) return { buffer: cache.buffer, origemCache: 'stale' };
        throw err;
    }
}

module.exports = {
    MAX_GIF_BYTES,
    gifCacheKey,
    obterGif
};
