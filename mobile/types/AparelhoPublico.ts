/** Campos retornados por GET /aparelhos-publicos/:codigo no backend do FITID. */
export type StatusAparelho = 'livre' | 'ocupado' | 'manutencao' | 'offline';

export type AparelhoPublico = {
  id: number;
  nome: string;
  grupo_id: number;
  grupo_nome: string;
  status: StatusAparelho;
};
