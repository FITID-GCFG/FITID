import { useEffect, useMemo, useState } from 'react';
import { Link, useNavigate } from 'react-router-dom';
import { api } from '../../../services/api';
import type { AlunoLogado, HistoricoUso, TreinoItem } from '../../../types';
import { formatDateTime } from '../../../utils/format';
import styles from './AlunoPerfil.module.css';

/*
 * APIs desta página:
 * GET /aluno-logado: confirma a sessão do aluno identificado.
 * GET /alunos/:id/treinos: retorna os exercícios do treino do aluno.
 * GET /alunos/:id/historico-recente: retorna as utilizações recentes.
 * POST /logout-aluno: encerra a sessão do aluno.
 */

export function AlunoPerfil() {
  const navigate = useNavigate();
  const [aluno, setAluno] = useState<AlunoLogado | null>(null);
  const [treinos, setTreinos] = useState<TreinoItem[]>([]);
  const [historico, setHistorico] = useState<HistoricoUso[]>([]);
  const [erro, setErro] = useState('');
  async function carregar() { try { const logado = await api.get<{ logado: boolean; aluno: AlunoLogado }>('/aluno-logado'); if (!logado.logado) { navigate('/aluno-login'); return; } setAluno(logado.aluno); const [t, h] = await Promise.all([api.get<TreinoItem[]>(`/alunos/${logado.aluno.id}/treinos`), api.get<HistoricoUso[]>(`/alunos/${logado.aluno.id}/historico-recente`)]); setTreinos(t); setHistorico(h); } catch (e) { setErro(e instanceof Error ? e.message : 'Faça login novamente.'); } }
  useEffect(() => { carregar(); }, []);
  const agrupados = useMemo(() => { const map = new Map<number, { nome: string; objetivo: string | null; itens: TreinoItem[] }>(); treinos.forEach((item) => { if (!map.has(item.plano_id)) map.set(item.plano_id, { nome: item.plano_nome, objetivo: item.objetivo, itens: [] }); map.get(item.plano_id)!.itens.push(item); }); return Array.from(map.values()); }, [treinos]);
  async function sair() { await api.post('/logout-aluno'); navigate('/aluno-login'); }

  return (
    <main className={styles.page}>
      <div className={`container ${styles.stack}`}>
        <header className={styles.hero}>
          <div className={styles.heroText}>
            <span className="badge">Perfil do aluno</span>
            <h1 className={styles.nome}>Olá, {aluno?.nome || 'aluno'}</h1>
            <div className="actions">
              <Link className="btn secondary" to={`/publico?academia=${aluno?.academia_codigo || 'fitcenter'}`}>Ver lotação</Link>
              <button className="btn secondary" onClick={sair}>Sair</button>
            </div>
          </div>

          <aside className={styles.idCard}>
            <div className={styles.idItem}>
              <span className={styles.idLabel}>Academia</span>
              <strong className={styles.idValue}>{aluno?.academia_nome || '---'}</strong>
            </div>
            <div className={styles.idItem}>
              <span className={styles.idLabel}>RFID</span>
              <strong className={`${styles.idValue} ${styles.rfid}`}>{aluno?.rfid || '---'}</strong>
            </div>
          </aside>
        </header>

        {erro && <div className="empty-state">{erro}</div>}

        <section className={styles.stats} aria-label="Resumo">
          <div className={styles.stat}>
            <strong className={styles.statValue}>{agrupados.length}</strong>
            <span className={styles.statLabel}>Planos</span>
          </div>
          <div className={styles.stat}>
            <strong className={styles.statValue}>{treinos.length}</strong>
            <span className={styles.statLabel}>Exercícios</span>
          </div>
          <div className={styles.stat}>
            <strong className={styles.statValue}>{historico.length}</strong>
            <span className={styles.statLabel}>Usos recentes</span>
          </div>
        </section>

        <div className={styles.layout}>
          <section className={styles.column}>
            <h2 className={styles.columnTitle}>Meus treinos</h2>
            {agrupados.length ? agrupados.map((plano, i) => (
              <article className={styles.planCard} key={plano.nome}>
                <header className={styles.planHeader}>
                  <span className={styles.planIndex}>{String(i + 1).padStart(2, '0')}</span>
                  <div>
                    <h3>{plano.nome}</h3>
                    <p className={styles.muted}>{plano.objetivo || 'Sem objetivo cadastrado'}</p>
                  </div>
                  <span className={styles.planCount}>{plano.itens.length} exercícios</span>
                </header>
                {plano.itens.map((item) => (
                  <div className={styles.exercise} key={item.id}>
                    <span className={styles.ordem}>{item.ordem}</span>
                    <div className={styles.exInfo}>
                      <strong>{item.exercicio}</strong>
                      <span className={styles.muted}>{item.grupo_nome}</span>
                    </div>
                    <div className={styles.metric}>
                      <strong className={styles.metricValue}>{item.series}×{item.repeticoes}</strong>
                      <span className={styles.metricLabel}>séries × repetições</span>
                    </div>
                  </div>
                ))}
              </article>
            )) : <div className="empty-state">Nenhum treino cadastrado.</div>}
          </section>

          <aside className={`${styles.column} ${styles.aside}`}>
            <h2 className={styles.columnTitle}>Histórico recente</h2>
            <div className={styles.historyPanel}>
              {historico.length ? (
                <div className={styles.timeline}>
                  {historico.map((h, index) => (
                    <div className={styles.historyItem} key={index}>
                      <strong>{h.exercicio}</strong>
                      <span className={styles.muted}>{h.aparelho_nome}</span>
                      <span className={styles.historyDate}>{formatDateTime(h.data_execucao)}</span>
                    </div>
                  ))}
                </div>
              ) : <div className="empty-state">Nenhum histórico registrado ainda.</div>}
            </div>
          </aside>
        </div>
      </div>
    </main>
  );
}