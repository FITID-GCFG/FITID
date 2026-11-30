import styles from './StatCard.module.css';

interface StatCardProps {
  label: string;
  value: string | number;
  hint?: string;
}

export function StatCard({ label, value, hint }: StatCardProps) {
  return (
    <div className={styles.card}>
      <div className={styles.indicator} aria-hidden="true" />

      <p className={styles.label}>{label}</p>

      <p className={styles.value}>{value}</p>

      {hint && <p className={styles.hint}>{hint}</p>}
    </div>
  );
}