import { readFileSync } from 'node:fs';
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { runInNewContext } from 'node:vm';
import ts from 'typescript';

// Testa a função real com fetch controlado, sem rede, Firebase ou MySQL.
const codigo = ts.transpileModule(readFileSync(new URL('../services/api.ts', import.meta.url), 'utf8'), {
  compilerOptions: { module: ts.ModuleKind.CommonJS, target: ts.ScriptTarget.ES2020 }
}).outputText;
const base = 'http://192.0.2.10:3000';
function carregar(url, fetch) {
  const exports = {};
  runInNewContext(codigo, { exports, process: { env: { EXPO_PUBLIC_API_URL: url } }, fetch });
  return exports;
}
const resposta = (dados, status = 200) => ({ ok: status >= 200 && status < 300, status, json: async () => dados });
const aparelho = { id: 1, nome: 'Supino', grupo_nome: 'Peito', status: 'livre' };

test('consulta a rota compartilhada e normaliza o código', async () => {
  const signal = new AbortController().signal;
  const api = carregar(base + '/', async (url, opcoes) => {
    assert.equal(url, base + '/aparelhos-publicos/fitcenter');
    assert.equal(opcoes.signal, signal);
    return resposta([aparelho]);
  });
  assert.equal(JSON.stringify(await api.consultarLotacao(' FITCENTER ', signal)), JSON.stringify([aparelho]));
});
test('código vazio não faz consulta', async () => {
  const api = carregar(base, async () => { assert.fail('Não deve consultar'); });
  await assert.rejects(api.consultarLotacao(' '), /Informe o código/);
});
test('configuração ausente não é confundida com erro de rede', async () => {
  const api = carregar(undefined, async () => { assert.fail('Não deve consultar'); });
  await assert.rejects(api.consultarLotacao('fitcenter'), /Configure EXPO_PUBLIC_API_URL/);
});
test('academia sem aparelhos retorna lista vazia', async () => {
  const api = carregar(base, async () => resposta([]));
  assert.equal((await api.consultarLotacao('fitcenter')).length, 0);
});
test('academia inexistente preserva a mensagem da API', async () => {
  const api = carregar(base, async () => resposta({ mensagem: 'Academia não encontrada.' }, 404));
  await assert.rejects(api.consultarLotacao('inexistente'), /Academia não encontrada/);
});
test('resposta inesperada não vira lista válida', async () => {
  const api = carregar(base, async () => resposta([{ ...aparelho, status: 'desconhecido' }]));
  await assert.rejects(api.consultarLotacao('fitcenter'), /formato inesperado/);
});
test('erro de rede é tratado', async () => {
  const api = carregar(base, async () => { throw new Error('rede'); });
  await assert.rejects(api.consultarLotacao('fitcenter'), /Não foi possível acessar o servidor/);
});
test('resposta não JSON é tratada', async () => {
  const api = carregar(base, async () => ({ ok: true, status: 200, json: async () => { throw new Error('JSON'); } }));
  await assert.rejects(api.consultarLotacao('fitcenter'), /Resposta inválida/);
});
