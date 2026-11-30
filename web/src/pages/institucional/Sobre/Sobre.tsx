import styles from './Sobre.module.css';
import gustavo from './integrantes/gustavo.jpg';
import giovanne from './integrantes/giovanne.jpg';
import caleb from './integrantes/caleb.jpg';
import fabricio from './integrantes/fabricio.jpg';

const tecnologias = [
  {
    categoria: 'Aplicação web',
    nome: 'React, Vite e TypeScript',
    descricao:
      'Usamos essas ferramentas para construir as telas do painel e organizar o código.',
    sigla: 'WEB',
  },
  {
    categoria: 'Formulários e navegação',
    nome: 'React Router, React Hook Form e Zod',
    descricao:
      'Cuidam da navegação, dos formulários e da validação dos dados.',
    sigla: 'UI',
  },
  {
    categoria: 'Autenticação',
    nome: 'Firebase Authentication',
    descricao:
      'Faz o login por e-mail e senha no painel e no aplicativo.',
    sigla: 'AUTH',
  },
  {
    categoria: 'Backend e dados',
    nome: 'Node.js, Express, Socket.IO e MySQL',
    descricao:
      'A API recebe as solicitações, o MySQL guarda os dados e o Socket.IO atualiza a ocupação.',
    sigla: 'API',
  },
  {
    categoria: 'Aplicativo mobile',
    nome: 'React Native, Expo e Expo Router',
    descricao:
      'O app permite entrar na conta e consultar a disponibilidade dos aparelhos. Treinos individuais ainda estão em planejamento.',
    sigla: 'APP',
  },
  {
    categoria: 'Protótipo físico',
    nome: 'ESP32-S3, RFID RC522 e display',
    descricao:
      'O leitor identifica a pulseira, a placa consulta a API e a tela exibe o exercício com uma animação.',
    sigla: 'RFID',
  },
];

const funcionalidades = [
  {
    numero: '01',
    titulo: 'Gestão de alunos',
    descricao:
      'Cadastre alunos e mantenha seus dados atualizados.',
  },
  {
    numero: '02',
    titulo: 'Grupos de equipamento',
    descricao:
      'Agrupe aparelhos que permitem os mesmos exercícios.',
  },
  {
    numero: '03',
    titulo: 'Aparelhos e exercícios',
    descricao:
      'Cadastre os aparelhos e indique quais exercícios podem ser feitos neles.',
  },
  {
    numero: '04',
    titulo: 'Planos de treino',
    descricao:
      'Monte a ficha de cada aluno com exercícios, séries, repetições e ordem.',
  },
  {
    numero: '05',
    titulo: 'Histórico e estatísticas',
    descricao:
      'Veja os registros de treino e acompanhe o uso dos aparelhos.',
  },
  {
    numero: '06',
    titulo: 'Simulador RFID',
    descricao:
      'Teste o funcionamento do aparelho sem precisar do protótipo físico.',
  },
];

const integrantes = [
  { nome: 'Gustavo Squisatti Silva', foto: gustavo },
  { nome: 'Giovanne Vieira Reinaldi', foto: giovanne },
  { nome: 'Caleb Costa Jorge', foto: caleb },
  { nome: 'Fabricio De Campos Costa', foto: fabricio },
];

export function Sobre() {
  return (
    <section className={`grid ${styles.page}`}>
      <div className="section-header">
        <div>
          <span className={styles.eyebrow}>CONHEÇA O PROJETO</span>
          <h1 className="page-title">Sobre o FITID</h1>
          <p className="page-subtitle">
            Conheça o projeto que desenvolvemos na Etec de Hortolândia.
          </p>
        </div>
      </div>

      <section className={styles.hero}>
        <div className={styles.heroContent}>
          <span className={styles.heroTag}>
            <span className={styles.statusDot} />
            NOSSO PROJETO
          </span>

          <h2>
            E se a sua ficha de treino estivesse no próprio aparelho?
          </h2>

          <p>
            Essa é a ideia do FITID, nosso Trabalho de Conclusão de Curso em Desenvolvimento de Sistemas. Ao aproximar uma pulseira RFID, o aluno encontra na tela do aparelho o exercício que precisa fazer. Enquanto isso, a academia pode acompanhar o uso dos equipamentos pelo painel.
          </p>

          <div className={styles.heroFooter}>
            <div>
              <span className={styles.heroFooterLabel}>PLATAFORMA</span>
              <strong>Web, app e protótipo</strong>
            </div>
            <div>
              <span className={styles.heroFooterLabel}>IDENTIFICAÇÃO</span>
              <strong>Tecnologia RFID</strong>
            </div>
          </div>
        </div>

        <div className={styles.visual} aria-hidden="true">
          <div className={styles.visualGlow} />
          <div className={styles.rfidCircle}>
            <div className={styles.rfidInner}>
              <span className={styles.rfidSymbol}>RFID</span>
              <span className={styles.rfidLine} />
              <span className={styles.rfidCaption}>IDENTIFICAÇÃO</span>
            </div>
          </div>
          <span className={`${styles.node} ${styles.nodeTop}`}>
            <span />
            Aluno
          </span>
          <span className={`${styles.node} ${styles.nodeRight}`}>
            <span />
            Aparelho
          </span>
          <span className={`${styles.node} ${styles.nodeBottom}`}>
            <span />
            Treino
          </span>
        </div>
      </section>

      <div className={styles.sectionHeading}>
        <div>
          <span className={styles.eyebrow}>PROPÓSITO</span>
          <h2>Por que o FITID existe?</h2>
        </div>
        <p>
          O que queremos melhorar na rotina de quem treina e de quem trabalha na academia.
        </p>
      </div>

      <div className={styles.objectiveGrid}>
        <article className={styles.objectiveCard}>
          <span className={styles.cardIcon}>01</span>
          <h3>Uma ficha organizada</h3>
          <p>
            Deixar os cadastros, os treinos e o histórico em um só lugar.
          </p>
        </article>

        <article className={styles.objectiveCard}>
          <span className={styles.cardIcon}>02</span>
          <h3>Menos dúvidas no treino</h3>
          <p>
            Mostrar ao aluno o exercício que está na ficha assim que ele aproxima a pulseira.
          </p>
        </article>

        <article className={styles.objectiveCard}>
          <span className={styles.cardIcon}>03</span>
          <h3>Acompanhar a academia</h3>
          <p>
            Ajudar a equipe a entender como os aparelhos estão sendo utilizados.
          </p>
        </article>
      </div>

      <section className={styles.workflow}>
        <div className={styles.sectionHeading}>
          <div>
            <span className={styles.eyebrow}>FLUXO DO SISTEMA</span>
            <h2>Como o FITID funciona</h2>
          </div>
          <p>
            Quatro passos, da identificação ao acompanhamento do treino.
          </p>
        </div>

        <div className={styles.steps}>
          <article className={styles.step}>
            <span className={styles.stepNumber}>01</span>
            <div>
              <h3>Identificação</h3>
              <p>
                O aluno aproxima o cartão ou a pulseira RFID do leitor.
              </p>
            </div>
          </article>

          <span className={styles.stepConnector} aria-hidden="true" />

          <article className={styles.step}>
            <span className={styles.stepNumber}>02</span>
            <div>
              <h3>Consulta do treino</h3>
              <p>
                O aparelho consulta a ficha e mostra o exercício previsto.
              </p>
            </div>
          </article>

          <span className={styles.stepConnector} aria-hidden="true" />

          <article className={styles.step}>
            <span className={styles.stepNumber}>03</span>
            <div>
              <h3>Registro de utilização</h3>
              <p>
                Ao finalizar a sessão, o sistema registra o uso e libera o aparelho.
              </p>
            </div>
          </article>

          <span className={styles.stepConnector} aria-hidden="true" />

          <article className={styles.step}>
            <span className={styles.stepNumber}>04</span>
            <div>
              <h3>Acompanhamento</h3>
              <p>
                A equipe pode consultar o histórico, as estatísticas e a ocupação pelo painel.
              </p>
            </div>
          </article>
        </div>
      </section>

      <section className={styles.featuresSection}>
        <div className={styles.sectionHeading}>
          <div>
            <span className={styles.eyebrow}>RECURSOS</span>
            <h2>Funcionalidades do FITID</h2>
          </div>
          <p>
            Veja o que já está disponível no sistema.
          </p>
        </div>

        <div className={styles.featureGrid}>
          {funcionalidades.map((funcionalidade) => (
            <article className={styles.featureCard} key={funcionalidade.numero}>
              <span className={styles.featureNumber}>
                {funcionalidade.numero}
              </span>
              <h3>{funcionalidade.titulo}</h3>
              <p>{funcionalidade.descricao}</p>
            </article>
          ))}
        </div>
      </section>

      <section className={styles.technologySection}>
        <div className={styles.sectionHeading}>
          <div>
            <span className={styles.eyebrow}>DESENVOLVIMENTO</span>
            <h2>Tecnologias utilizadas</h2>
          </div>
          <p>
            As ferramentas que usamos para fazer o site, o aplicativo e o protótipo funcionarem juntos.
          </p>
        </div>

        <div className={styles.technologyGrid}>
          {tecnologias.map((tecnologia) => (
            <article className={styles.technologyCard} key={tecnologia.categoria}>
              <div className={styles.technologyTop}>
                <span className={styles.technologyIcon}>
                  {tecnologia.sigla}
                </span>
                <span className={styles.technologyCategory}>
                  {tecnologia.categoria}
                </span>
              </div>
              <h3>{tecnologia.nome}</h3>
              <p>{tecnologia.descricao}</p>
            </article>
          ))}
        </div>
      </section>

      <section className={styles.teamSection}>
        <div className={styles.teamIntro}>
          <span className={styles.eyebrow}>EQUIPE DO PROJETO</span>
          <h2>Quem está por trás do FITID</h2>
          <p>
            Somos quatro estudantes do curso de Desenvolvimento de Sistemas da Etec de Hortolândia. O FITID é o resultado do nosso trabalho em equipe.
          </p>
        </div>

        <div className={styles.teamGrid}>
          {integrantes.map((integrante, index) => (
            <article className={styles.memberCard} key={integrante.nome}>
              <img
                className={styles.memberAvatar}
                src={integrante.foto}
                alt=""
              />
              <div className={styles.memberInfo}>
                <span>INTEGRANTE {String(index + 1).padStart(2, '0')}</span>
                <h3>{integrante.nome}</h3>
              </div>
              <span className={styles.memberMark} aria-hidden="true">
                +
              </span>
            </article>
          ))}
        </div>
      </section>

      <footer className={styles.closing}>
        <div className={styles.closingMark}>F</div>
        <div>
          <h2>FITID</h2>
          <p>
            Seu treino começa na pulseira.
          </p>
        </div>
        <span className={styles.closingLabel}>SISTEMA DE GESTÃO</span>
      </footer>
    </section>
  );
}