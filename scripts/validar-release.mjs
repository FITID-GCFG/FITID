/*
 * Verificação estática básica do pacote FITID (Node >=18).
 * Não substitui `npm run check`, `npm run build` nem os testes reais no Expo Go.
 */
import { readFileSync, existsSync, readdirSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { fileURLToPath } from 'node:url';
import { resolve, dirname, join, relative } from 'node:path';
import { execFileSync } from 'node:child_process';

const raiz = resolve(dirname(fileURLToPath(import.meta.url)), '..');
const erros = [];
const existe = (p) => existsSync(join(raiz,p));
const texto = (p) => readFileSync(join(raiz,p),'utf8');
const hash = (p) => createHash('sha256').update(readFileSync(join(raiz,p))).digest('hex');

for (const p of ['web/package.json','mobile/package.json','backend/package.json','database/fitid.sql',
  'mobile/app/(auth)/lotacao.tsx','mobile/services/api.ts','docs/AUDITORIA_FINAL_PW3_PAM2_2026-11-26.md',
  'firmware/fitid_firmware_v4_gif/fitid_firmware_v4_gif.ino',
  'firmware/checkpoints/fitid_firmware_v4_gif_validado_2026-10-28/fitid_firmware_v4_gif.ino']) {
  if (!existe(p)) erros.push(`Arquivo obrigatório ausente: ${p}`);
}
if (existe('firmware/fitid_firmware_v4_gif/fitid_firmware_v4_gif.ino') &&
    existe('firmware/checkpoints/fitid_firmware_v4_gif_validado_2026-10-28/fitid_firmware_v4_gif.ino')) {
  if (hash('firmware/fitid_firmware_v4_gif/fitid_firmware_v4_gif.ino') !==
      hash('firmware/checkpoints/fitid_firmware_v4_gif_validado_2026-10-28/fitid_firmware_v4_gif.ino')) {
    erros.push('Firmware V4 divergiu do checkpoint validado.');
  }
}
for (const f of ['backend/server.js','backend/database.js','backend/config.js','backend/gif-cache.js']) {
  try { execFileSync(process.execPath,['--check',join(raiz,f)],{stdio:'pipe'}); }
  catch { erros.push(`Erro de sintaxe no backend: ${f}`); }
}
const encontrados=[];
function procurar(caminho){
  for(const item of readdirSync(caminho,{withFileTypes:true})) {
    if(['node_modules','.git','.expo','dist','build','cache'].includes(item.name)) continue;
    const f=join(caminho,item.name);
    if(item.isDirectory()) procurar(f);
    else if(['.env','.env.local','.env.development','.env.production','config.h'].includes(item.name)) encontrados.push(relative(raiz,f));
  }
}
procurar(raiz);
if(encontrados.length) erros.push('Arquivo(s) de configuração privada no pacote: '+encontrados.join(', '));
if(!texto('backend/server.js').includes('app.get("/aparelhos-publicos/:codigo"')) erros.push('Rota de lotação perdida.');
if(!texto('mobile/services/api.ts').includes('/aparelhos-publicos/')) erros.push('Mobile não consulta rota pública real.');

if(erros.length) { console.error('Falhas:\n'+erros.map(e=>'- '+e).join('\n')); process.exitCode=1; }
else console.log('OK: estrutura, sintaxe backend, integração Mobile pública, checkpoint V4 e arquivos privados.');
