
import { Link } from 'react-router-dom';
import styles from './Home.module.css';

const funcionalidades = [
  {
    numero: '01',
    titulo: 'Identificação RFID',
    descricao:
      'Aproxime a pulseira do leitor e o aparelho reconhece quem vai treinar.',
    tag: 'IDENTIFICAÇÃO',
  },
  {
    numero: '02',
    titulo: 'Gestão de aparelhos',
    descricao:
      'Veja quais aparelhos estão livres, ocupados ou em manutenção.',
    tag: 'EQUIPAMENTOS',
  },
  {
    numero: '03',
    titulo: 'Treinos conectados',
    descricao:
      'Confira no aparelho o exercício, as séries e as repetições do seu treino.',
    tag: 'TREINAMENTO',
  },
  {
    numero: '04',
    titulo: 'Acompanhamento',
    descricao:
      'Consulte o histórico de uso e acompanhe a rotina da academia.',
    tag: 'HISTÓRICO',
  },
];

const tecnologias = [
  { sigla: 'RE', nome: 'React', detalhe: 'Interface web' },
  { sigla: 'TS', nome: 'TypeScript', detalhe: 'Tipagem e organização' },
  { sigla: 'RF', nome: 'RFID', detalhe: 'Identificação por radiofrequência' },
  { sigla: '32', nome: 'ESP32', detalhe: 'Integração com hardware' },
];

const etapas = [
  {
    numero: '01',
    titulo: 'Identificar',
    descricao: 'O aluno aproxima sua pulseira RFID do leitor.',
  },
  {
    numero: '02',
    titulo: 'Reconhecer',
    descricao: 'O sistema relaciona a identificação ao aluno e ao aparelho.',
  },
  {
    numero: '03',
    titulo: 'Treinar',
    descricao: 'A tela mostra o exercício, as séries e as repetições do treino.',
  },
  {
    numero: '04',
    titulo: 'Registrar',
    descricao: 'Ao encerrar a sessão, o sistema registra o uso e libera o aparelho.',
  },
];

export function Home() {
  return (
    <main className={styles.page}>
      <div className={styles.backgroundGlow} aria-hidden="true" />

      <div className={styles.shell}>
        <nav className={styles.nav} aria-label="Navegação principal">
          <Link to="/" className={styles.logo} aria-label="FITID - Início">
            FITID<span className={styles.logoDot}>.</span>
          </Link>

          <div className={styles.links}>
            <a href="#sobre">O projeto</a>
            <a href="#funcionalidades">Funcionalidades</a>
            <Link to="/publico?academia=fitcenter">Lotação</Link>
            <Link to="/aluno-login">Aluno</Link>
            <Link className={styles.navButton} to="/login">
              Painel
            </Link>
          </div>
        </nav>

        <section className={styles.hero}>
          <div className={styles.left}>
            <span className={styles.badge}>
              RFID · ESP32 · TEMPO REAL
            </span>

            <h1>
              Seu treino,
              <span className={styles.titleAccent}>a um toque.</span>
            </h1>

            <p>
              Aproxime sua pulseira, confira o exercício na tela do aparelho e comece a treinar. O FITID registra o uso e ajuda a academia a acompanhar a rotina dos alunos.
            </p>

            <div className={styles.actions}>
              <Link className={styles.primary} to="/login">
                Entrar no painel <span aria-hidden="true">↗</span>
              </Link>

              <Link
                className={styles.secondary}
                to="/publico?academia=fitcenter"
              >
                Ver lotação
              </Link>
            </div>

            <div className={styles.heroFootnote}>
              <span className={styles.liveDot} />
              <span>DA PULSEIRA AO TREINO</span>
            </div>
          </div>

          <aside
            className={styles.right}
            aria-label="Demonstração do sistema FITID"
          >
            <div className={styles.status}>
              <div className={styles.windowBar} aria-hidden="true">
                <span />
                <span />
                <span />
                <span className={styles.windowLabel}>FITID / SISTEMA</span>
              </div>

              <div className={styles.statusContent}>
                <div className={styles.statusHeading}>
                  <span className={styles.statusIndicator} />
                  <small>PASSO A PASSO</small>
                </div>

                <h2>Seu treino no FITID</h2>

                <div className={styles.timeline}>
                  {etapas.map((etapa) => (
                    <div key={etapa.numero}>
                      <span className={styles.timelineNumber}>
                        {etapa.numero}
                      </span>
                      {etapa.titulo}
                    </div>
                  ))}
                </div>

                <div className={styles.metrics}>
                  <div>
                    <strong>RFID</strong>
                    <span>Identificação</span>
                  </div>

                  <div>
                    <strong>ESP32</strong>
                    <span>Hardware</span>
                  </div>

                  <div>
                    <strong>LIVE</strong>
                    <span>Tempo real</span>
                  </div>

                  <div>
                    <strong>DADOS</strong>
                    <span>Registro de treino</span>
                  </div>
                </div>

                <div className={styles.panelFooter}>
                  <span>FITID</span>
                  <span>ACADEMIA CONECTADA</span>
                </div>
              </div>
            </div>
          </aside>
        </section>

        <section id="sobre" className={styles.aboutSection}>
          <div className={styles.sectionIntro}>
            <span className={styles.sectionEyebrow}>
              <span /> CONHEÇA O FITID
            </span>

            <h2>
              O treino no aparelho.
              <span> A gestão no painel.</span>
            </h2>

            <p>
              Quem treina precisa saber o que fazer. Quem cuida da academia precisa saber o que está acontecendo. Criamos o FITID para reunir essas duas rotinas, da ficha de treino à ocupação dos aparelhos.
            </p>

            <a href="#funcionalidades" className={styles.textLink}>
              Conhecer os recursos <span aria-hidden="true">↘</span>
            </a>
          </div>

          <div className={styles.aboutVisual} aria-hidden="true">
            <div className={styles.visualGrid} />
            <div className={styles.visualOrb} />
            <div className={styles.visualRing} />

            <div className={styles.rfidCard}>
              <span className={styles.rfidCardLabel}>FITID / RFID</span>
              <div className={styles.rfidSymbol}>
                <span />
                <span />
                <span />
              </div>
              <strong>IDENTIFICAÇÃO</strong>
              <span className={styles.rfidCardLine} />
              <span className={styles.rfidCardFooter}>
                ACADEMIA CONECTADA
              </span>
            </div>

            <span className={`${styles.visualTag} ${styles.tagTop}`}>
              <span /> CONECTADO
            </span>

            <span className={`${styles.visualTag} ${styles.tagBottom}`}>
              RFID / 001
            </span>
          </div>
        </section>

        <section
          id="funcionalidades"
          className={styles.featuresSection}
        >
          <div className={styles.sectionHeader}>
            <div>
              <span className={styles.sectionEyebrow}>
                <span /> RECURSOS DA PLATAFORMA
              </span>
              <h2>
                O que você pode <span>fazer.</span>
              </h2>
            </div>

            <p>
              Do cadastro do aluno ao fim do exercício, veja como o FITID ajuda no dia a dia.
            </p>
          </div>

          <div className={styles.featureGrid}>
            {funcionalidades.map((item) => (
              <article className={styles.featureCard} key={item.numero}>
                <div className={styles.featureTop}>
                  <span className={styles.featureNumber}>
                    / {item.numero}
                  </span>
                  <span className={styles.featureArrow} aria-hidden="true">
                    ↗
                  </span>
                </div>

                <div>
                  <span className={styles.featureTag}>{item.tag}</span>
                  <h3>{item.titulo}</h3>
                  <p>{item.descricao}</p>
                </div>
              </article>
            ))}
          </div>
        </section>

        <section className={styles.workflowSection}>
          <div className={styles.workflowIntro}>
            <span className={styles.sectionEyebrow}>
              <span /> COMO FUNCIONA
            </span>

            <h2>
              Da pulseira
              <span> ao histórico.</span>
            </h2>

            <p>
              Veja o que acontece desde o momento em que você chega ao aparelho.
            </p>
          </div>

          <div className={styles.workflowList}>
            {etapas.map((etapa, index) => (
              <article className={styles.workflowStep} key={etapa.numero}>
                <span className={styles.workflowNumber}>
                  {etapa.numero}
                </span>

                <div className={styles.workflowText}>
                  <h3>{etapa.titulo}</h3>
                  <p>{etapa.descricao}</p>
                </div>

                {index < etapas.length - 1 && (
                  <span className={styles.workflowConnector} aria-hidden="true">
                    ↓
                  </span>
                )}
              </article>
            ))}
          </div>
        </section>

        <section className={styles.techSection}>
          <div className={styles.techHeading}>
            <span className={styles.sectionEyebrow}>
              <span /> BASE TECNOLÓGICA
            </span>

            <h2>
              Por dentro do <span>FITID.</span>
            </h2>

            <p>
              O site, o sistema de identificação e a placa do aparelho trabalham juntos. Conheça parte das tecnologias que usamos.
            </p>
          </div>

          <div className={styles.techGrid}>
            {tecnologias.map((tecnologia) => (
              <article className={styles.techCard} key={tecnologia.nome}>
                <span className={styles.techIcon}>{tecnologia.sigla}</span>
                <div>
                  <h3>{tecnologia.nome}</h3>
                  <p>{tecnologia.detalhe}</p>
                </div>
                <span className={styles.techArrow} aria-hidden="true">
                  ↗
                </span>
              </article>
            ))}
          </div>
        </section>

        <section className={styles.ctaSection}>
          <div className={styles.ctaGlow} aria-hidden="true" />

          <div className={styles.ctaContent}>
            <span className={styles.sectionEyebrow}>
              <span /> EXPLORE A PLATAFORMA
            </span>

            <h2>
              Quer conhecer o FITID
              <span> de perto?</span>
            </h2>

            <p>
              Acesse o painel da academia ou conheça a história do nosso projeto.
            </p>
          </div>

          <div className={styles.ctaActions}>
            <Link className={styles.primary} to="/login">
              Acessar painel <span aria-hidden="true">↗</span>
            </Link>

            <Link className={styles.secondary} to="/sobre">
              Sobre o projeto
            </Link>
          </div>
        </section>

        <footer className={styles.footer}>
          <Link to="/" className={styles.footerLogo}>
            FITID<span>.</span>
          </Link>

          <p>
            Seu treino começa na pulseira.
          </p>

          <span className={styles.footerCopyright}>
            FITID · PROJETO TCC
          </span>
        </footer>
      </div>
    </main>
  );
}
