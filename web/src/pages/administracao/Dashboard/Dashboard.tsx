import { useEffect, useState } from 'react';
import { StatCard } from '../../../components/StatCard/StatCard';
import { api } from '../../../services/api';
import type { Aluno, Aparelho, DashboardData } from '../../../types';
import { formatDateTime } from '../../../utils/format';
import styles from './Dashboard.module.css';

/*
 * APIs desta página:
 * GET /dashboard-inteligente: retorna check-ins, último uso, exercício mais usado e histórico recente.
 * GET /alunos e GET /aparelhos: retornam os cadastros da academia para os indicadores do painel.
 * Todas as chamadas usam a sessão da academia autenticada.
 */

export function Dashboard() {
  const [dashboard, setDashboard] = useState<DashboardData | null>(null);
  const [alunos, setAlunos] = useState<Aluno[]>([]);
  const [aparelhos, setAparelhos] = useState<Aparelho[]>([]);
  const [erro, setErro] = useState('');

  async function carregar() {
    try {
      const [dados, listaAlunos, listaAparelhos] = await Promise.all([
        api.get<DashboardData>('/dashboard-inteligente'),
        api.get<Aluno[]>('/alunos'),
        api.get<Aparelho[]>('/aparelhos')
      ]);
      setDashboard(dados);
      setAlunos(listaAlunos);
      setAparelhos(listaAparelhos);
    } catch (error) {
      setErro(error instanceof Error ? error.message : 'Erro ao carregar dashboard.');
    }
  }

  useEffect(() => { carregar(); }, []);

  const alunosAtivos = alunos.filter((a) => a.status === 'ativo').length;
  const livres = aparelhos.filter((a) => a.status === 'livre').length;
  const ocupados = aparelhos.filter((a) => a.status === 'ocupado').length;

  return (
    <section className={styles.page}>
      <div className={styles.topo}>
        <div>
          <h1 className="page-title">Painel Geral</h1>
          <p className="page-subtitle">Veja como está sua academia e acompanhe os últimos registros de treino.</p>
        </div>
        <button className="btn secondary" onClick={carregar}>Atualizar</button>
      </div>

      {erro && <div className="empty-state">{erro}</div>}

      <div className={styles.kpis}>
        <StatCard label="Alunos ativos" value={alunosAtivos} hint={`${alunos.length} cadastro(s) visível(is)`} />
        <StatCard label="Aparelhos livres" value={livres} hint="Disponíveis para uso" />
        <StatCard label="Aparelhos ocupados" value={ocupados} hint="Em uso no momento" />
        <StatCard label="Check-ins hoje" value={dashboard?.checkinsHoje.total ?? 0} hint="Exercícios finalizados" />
      </div>

      {aparelhos.length > 0 && (
        <div className={styles.ocupacao}>
          <div className={styles.ocupacaoHead}>
            <strong>Ocupação dos aparelhos</strong>
            <span>{ocupados} de {aparelhos.length} em uso</span>
          </div>
          <div className={styles.barra}>
            <span className={styles.barraOcupado} style={{ width: `${(ocupados / aparelhos.length) * 100}%` }} />
            <span className={styles.barraLivre} style={{ width: `${(livres / aparelhos.length) * 100}%` }} />
          </div>
          <div className={styles.legenda}>
            <span><i className={`${styles.ponto} ${styles.pontoOcupado}`} />Ocupados</span>
            <span><i className={`${styles.ponto} ${styles.pontoLivre}`} />Livres</span>
          </div>
        </div>
      )}

      <div className={styles.layout}>
        <div className={styles.painel}>
          <div className={styles.painelHead}>
            <h2>Histórico recente</h2>
            <p>Últimas execuções registradas.</p>
          </div>
          {dashboard?.historicoRecente.length ? dashboard.historicoRecente.map((item, index) => (
            <div className={styles.feedItem} key={`${item.nome}-${item.data_execucao}-${index}`}>
              <div className={styles.feedMain}>
                <strong>{item.nome}</strong>
                <span>{item.exercicio} em {item.aparelho_nome}</span>
              </div>
              <span className={styles.feedData}>{formatDateTime(item.data_execucao)}</span>
            </div>
          )) : <div className={styles.vazio}><div className="empty-state">Nenhum histórico recente.</div></div>}
        </div>

        <div className={styles.painel}>
          <div className={styles.painelHead}>
            <h2>Indicadores</h2>
            <p>Uso e frequência da academia.</p>
          </div>
          <div className={styles.destaque}>
            <span className={styles.destaqueLabel}>Exercício mais usado</span>
            <strong className={styles.destaqueValor}>{dashboard?.exercicioMaisUsado?.exercicio ?? 'Nenhum'}</strong>
          </div>
          <div className={styles.destaque}>
            <span className={styles.destaqueLabel}>Último aluno</span>
            <strong className={styles.destaqueValor}>{dashboard?.ultimoAluno?.nome ?? 'Nenhum'}</strong>
          </div>
          {dashboard?.alunosAtivos.length ? (
            <>
              <div className={styles.subtitulo}>Usos por aluno</div>
              {dashboard.alunosAtivos.map((aluno) => (
                <div className={styles.usoItem} key={aluno.nome}>
                  <strong>{aluno.nome}</strong>
                  <span>{aluno.total} usos</span>
                </div>
              ))}
            </>
          ) : null}
        </div>
      </div>
    </section>
  );
}