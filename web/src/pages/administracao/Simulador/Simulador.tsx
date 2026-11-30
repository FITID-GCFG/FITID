import { useEffect, useMemo, useState } from 'react';
import { useNavigate } from 'react-router-dom';
import { useAuth } from '../../../contexts/AuthContext';
import { api } from '../../../services/api';
import type { Aluno, Aparelho, SessaoUso } from '../../../types';
import styles from './Simulador.module.css';

/*
 * APIs desta página:
 * GET /alunos e /aparelhos: carregam os dados usados na simulação.
 * GET /dispositivo/:codigo/:aparelhoId/:rfid: simula a leitura RFID e cria/retorna uma sessão de uso compatível.
 * POST /demo/liberar-sessoes: encerra sessões de demonstração para liberar os aparelhos.
 */

export function Simulador() {
  const { usuario } = useAuth();
  const navigate = useNavigate();
  const [alunos, setAlunos] = useState<Aluno[]>([]);
  const [aparelhos, setAparelhos] = useState<Aparelho[]>([]);
  const [alunoId, setAlunoId] = useState(0);
  const [aparelhoId, setAparelhoId] = useState(0);
  const [erro, setErro] = useState('');
  const [carregando, setCarregando] = useState(false);
  const aluno = useMemo(() => alunos.find((a) => a.id === alunoId), [alunos, alunoId]);

  async function carregar() {
    try {
      const [a, ap] = await Promise.all([api.get<Aluno[]>('/alunos'), api.get<Aparelho[]>('/aparelhos')]);
      setAlunos(a.filter((x) => x.status === 'ativo'));
      setAparelhos(ap);
      setAlunoId((atual) => atual && a.some((x) => x.id === atual) ? atual : (a.find((x) => x.status === 'ativo')?.id || 0));
      setAparelhoId((atual) => atual && ap.some((x) => x.id === atual && x.status === 'livre') ? atual : (ap.find((x) => x.status === 'livre')?.id || 0));
    } catch (e) { setErro(e instanceof Error ? e.message : 'Erro ao carregar simulador.'); }
  }

  useEffect(() => {
    carregar();
    const id = window.setInterval(carregar, 5000);
    return () => window.clearInterval(id);
  }, []);

  async function iniciar() {
    if (!usuario || !aluno || !aparelhoId) return;
    try {
      setCarregando(true); setErro('');
      const sessao = await api.get<SessaoUso>(`/dispositivo/${usuario.academia_codigo}/${aparelhoId}/${encodeURIComponent(aluno.rfid)}`);
      navigate(`/aparelho/${sessao.sessao_token}`);
    } catch (e) { setErro(e instanceof Error ? e.message : 'Não foi possível iniciar a sessão.'); }
    finally { setCarregando(false); }
  }

  async function liberarDemo() {
    if (!confirm('Liberar todas as sessões abertas desta academia para a demonstração?')) return;
    try {
      const r = await api.post<{ mensagem: string }>('/demo/liberar-sessoes');
      alert(r.mensagem); await carregar();
    } catch (e) { setErro(e instanceof Error ? e.message : 'Erro ao liberar sessões.'); }
  }

  return (
    <section className={styles.page}>
      <header className={styles.header}>
        <div className={styles.headerContent}>
          <span className={styles.eyebrow}>DEMONSTRAÇÃO RFID</span>
          <h1 className="page-title">Simulador RFID</h1>
          <p className={styles.headerDescription}>
            Alternativa de demonstração ao ESP32 + RC522. Escolha aluno e aparelho e inicie o mesmo fluxo real da API.
          </p>
        </div>
        <button className={styles.releaseButton} onClick={liberarDemo}>Liberar ocupações da demo</button>
      </header>

      {erro && <div className={styles.error}><span className={styles.errorMark}>!</span><span>{erro}</span></div>}

      <div className="grid grid-2">
        <div className={styles.panel}>
          <div className={styles.panelHeader}>
            <span className={styles.panelIcon}>RFID</span>
            <div>
              <h2 className={styles.panelTitle}>Identificar aluno e aparelho</h2>
              <p className={styles.panelDescription}>Os dados abaixo usam os cadastros ativos da academia conectada.</p>
            </div>
          </div>

          <div className={styles.form}>
            <div className={styles.field}>
              <label className={styles.label}>Aluno / pulseira</label>
              <select className={styles.select} value={alunoId} onChange={(e) => setAlunoId(Number(e.target.value))}>
                {alunos.map((a) => <option key={a.id} value={a.id}>{a.nome} • RFID {a.rfid}</option>)}
              </select>
              <p className={styles.fieldHint}>Somente alunos ativos são exibidos.</p>
            </div>

            {aluno && (
              <div className={styles.selectedStudent}>
                <span className={styles.studentAvatar}>{aluno.nome.slice(0, 2).toUpperCase()}</span>
                <div className={styles.studentInfo}>
                  <span className={styles.studentName}>{aluno.nome}</span>
                  <span className={styles.studentRfid}>RFID {aluno.rfid}</span>
                </div>
              </div>
            )}

            <div className={styles.field}>
              <label className={styles.label}>Aparelho físico</label>
              <select className={styles.select} value={aparelhoId} onChange={(e) => setAparelhoId(Number(e.target.value))}>
                {aparelhos.map((a) => <option key={a.id} value={a.id} disabled={a.status !== 'livre'}>{a.nome} • {a.grupo_nome} • {a.status}</option>)}
              </select>
              <p className={styles.fieldHint}>Aparelhos indisponíveis permanecem visíveis, mas não podem ser selecionados.</p>
            </div>

            <button className={styles.startButton} onClick={iniciar} disabled={carregando || !alunoId || !aparelhoId}>
              {carregando ? 'Identificando...' : 'Aproximar pulseira / iniciar sessão'}
            </button>
          </div>
        </div>

        <aside className={styles.demoPanel}>
          <h2 className={styles.demoTitle}>O que será demonstrado</h2>
          <p className={styles.demoDescription}>Teste como o aparelho reconhece o aluno, apresenta o treino e registra a sessão.</p>
          <div className={styles.steps}>
            {[
              ['01', 'Identifica a academia e a máquina', 'Usa o contexto da academia logada e o aparelho selecionado.'],
              ['02', 'Reconhece o RFID', 'Associa a pulseira ao aluno ativo cadastrado.'],
              ['03', 'Encontra o exercício compatível', 'Cruza o treino do aluno com o grupo do equipamento.'],
              ['04', 'Ocupa somente o aparelho escolhido', 'A sessão de uso controla a disponibilidade em tempo real.'],
              ['05', 'Abre a tela do equipamento', 'Exibe o exercício e os dados da sessão criada.'],
              ['06', 'Registra e libera', 'Ao finalizar, grava histórico e devolve o aparelho ao estado livre.'],
            ].map(([numero, titulo, descricao]) => (
              <div className={styles.step} key={numero}>
                <span className={styles.stepNumber}>{numero}</span>
                <div className={styles.stepContent}>
                  <span className={styles.stepTitle}>{titulo}</span>
                  <span className={styles.stepDescription}>{descricao}</span>
                </div>
              </div>
            ))}
          </div>
          <div className={styles.notice}><strong>Feira:</strong><span>O protótipo físico permanece a demonstração principal; este simulador é a alternativa segura para validar o fluxo pela Web.</span></div>
        </aside>
      </div>
    </section>
  );
}
