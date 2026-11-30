import type { AparelhoPublico, StatusAparelho } from '../types/AparelhoPublico';

/*
 * API pública compartilhada pela Web e pelo Mobile.
 * A identificação por Firebase não autoriza leitura de dados privados do MySQL:
 * por isso esta integração utiliza somente GET /aparelhos-publicos/:codigo.
 * Para acessar treinos privados, será necessário vincular o Firebase UID ao aluno
 * e verificar o token no backend antes de retornar informações pessoais.
 */
const configuracao = process.env.EXPO_PUBLIC_API_URL?.trim().replace(/\/$/, '');
const STATUS_VALIDOS: readonly StatusAparelho[] = ['livre', 'ocupado', 'manutencao', 'offline'];

export function obterEnderecoApi(): string {
  if (!configuracao || !/^https?:\/\//i.test(configuracao) || configuracao.includes('SEU_IP')) {
    throw new Error('Configure EXPO_PUBLIC_API_URL no mobile/.env.development com o IP do computador e a porta 3000.');
  }
  return configuracao;
}

export async function consultarLotacao(codigoAcademia: string, signal?: AbortSignal): Promise<AparelhoPublico[]> {
  const codigo = codigoAcademia.trim().toLowerCase();
  if (!codigo) throw new Error('Informe o código da academia para consultar a lotação.');

  const endereco = obterEnderecoApi();
  let response: Response;
  try {
    response = await fetch(`${endereco}/aparelhos-publicos/${encodeURIComponent(codigo)}`, { signal });
  } catch (erro) {
    if (signal?.aborted) throw erro;
    throw new Error('Não foi possível acessar o servidor. Confira a rede do celular, o IP do backend e o firewall do computador.');
  }
  let dados: unknown;
  try { dados = await response.json(); } catch { throw new Error('Resposta inválida do servidor FITID.'); }

  if (!response.ok) {
    if (dados && typeof dados === 'object' && 'mensagem' in dados && typeof dados.mensagem === 'string') {
      throw new Error(dados.mensagem);
    }
    throw new Error(`Não foi possível consultar a lotação (HTTP ${response.status}).`);
  }
  if (!Array.isArray(dados) || !dados.every((item) =>
    item && typeof item.id === 'number' && typeof item.nome === 'string' &&
    typeof item.grupo_nome === 'string' && STATUS_VALIDOS.includes(item.status))) {
    throw new Error('O servidor devolveu dados de aparelhos em formato inesperado.');
  }
  return dados as AparelhoPublico[];
}
