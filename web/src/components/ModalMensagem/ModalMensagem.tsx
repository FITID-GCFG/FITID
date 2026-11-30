import { useEffect } from 'react';
import styles from './ModalMensagem.module.css';

interface ModalMensagemProps {
  aberto: boolean;
  titulo: string;
  mensagem: string;
  dados?: unknown;
  mostrarDetalhes?: boolean;
  onFechar: () => void;
}

export function ModalMensagem({ aberto, titulo, mensagem, onFechar }: ModalMensagemProps) {
  useEffect(() => {
    if (!aberto) return;

    function handleKeyDown(event: KeyboardEvent) {
      if (event.key === 'Escape') onFechar();
    }

    window.addEventListener('keydown', handleKeyDown);
    return () => window.removeEventListener('keydown', handleKeyDown);
  }, [aberto, onFechar]);

  if (!aberto) return null;

  return (
    <div
      className={styles.backdrop}
      role="presentation"
      onMouseDown={(event) => {
        if (event.target === event.currentTarget) onFechar();
      }}
    >
      <section
        className={styles.modal}
        role="dialog"
        aria-modal="true"
        aria-labelledby="modal-mensagem-titulo"
        aria-describedby="modal-mensagem-descricao"
      >
        <header className={styles.header}>
          <div className={styles.titleGroup}>
            <span className={styles.indicator} aria-hidden="true" />
            <h2 id="modal-mensagem-titulo">{titulo}</h2>
          </div>
          <button type="button" className={styles.close} onClick={onFechar} aria-label="Fechar modal">×</button>
        </header>
        <div className={styles.body}>
          <p id="modal-mensagem-descricao" className={styles.message}>{mensagem}</p>
        </div>
        <footer className={styles.footer}>
          <button type="button" className={styles.confirm} onClick={onFechar}>Entendi</button>
        </footer>
      </section>
    </div>
  );
}
