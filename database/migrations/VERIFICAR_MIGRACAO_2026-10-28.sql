USE fitid;

-- Verifica se as proteções da migração foram instaladas.
SELECT TABLE_NAME, INDEX_NAME, NON_UNIQUE,
       GROUP_CONCAT(COLUMN_NAME ORDER BY SEQ_IN_INDEX SEPARATOR ',') AS colunas
FROM information_schema.STATISTICS
WHERE TABLE_SCHEMA = DATABASE()
  AND INDEX_NAME IN (
    'uq_grupos_nome_ativo',
    'uq_aparelhos_nome_ativo',
    'uq_exercicios_nome_ativo',
    'uq_planos_nome_ativo',
    'uq_plano_exercicio_unico'
  )
GROUP BY TABLE_NAME, INDEX_NAME, NON_UNIQUE
ORDER BY TABLE_NAME, INDEX_NAME;

-- Relatório final de duplicidades, compatível com ONLY_FULL_GROUP_BY.
SELECT 'grupos_equipamento' AS entidade, academia_id, LOWER(TRIM(nome)) AS chave, COUNT(*) AS total
FROM grupos_equipamento WHERE ativo = 1
GROUP BY academia_id, LOWER(TRIM(nome)) HAVING COUNT(*) > 1;

SELECT 'aparelhos' AS entidade, academia_id, LOWER(TRIM(nome)) AS chave, COUNT(*) AS total
FROM aparelhos WHERE ativo = 1
GROUP BY academia_id, LOWER(TRIM(nome)) HAVING COUNT(*) > 1;

SELECT 'exercicios' AS entidade, academia_id, LOWER(TRIM(nome)) AS chave, COUNT(*) AS total
FROM exercicios WHERE ativo = 1
GROUP BY academia_id, LOWER(TRIM(nome)) HAVING COUNT(*) > 1;

SELECT 'planos_treino' AS entidade, academia_id, chave, COUNT(*) AS total
FROM (
  SELECT academia_id, CONCAT(aluno_id, ':', LOWER(TRIM(nome))) AS chave
  FROM planos_treino
  WHERE ativo = 1
) x
GROUP BY academia_id, chave
HAVING COUNT(*) > 1;

SELECT 'plano_exercicios' AS entidade, academia_id, chave, COUNT(*) AS total
FROM (
  SELECT academia_id, CONCAT(plano_id, ':', exercicio_id) AS chave
  FROM plano_exercicios
) x
GROUP BY academia_id, chave
HAVING COUNT(*) > 1;
