USE fitid;

-- FITID - Auditoria segura do banco atual (não altera dados)
-- Execute antes e depois da migração 2026-10-28_consolidacao_auditoria.sql.

SELECT '1. SESSOES EM ANDAMENTO' AS secao;
SELECT su.id, su.token, su.aluno_id, al.nome AS aluno, su.aparelho_id, ap.nome AS aparelho,
       su.inicio, su.ultima_atividade, su.status
FROM sessoes_uso su
JOIN alunos al ON al.id = su.aluno_id
JOIN aparelhos ap ON ap.id = su.aparelho_id
WHERE su.status = 'em_andamento'
ORDER BY su.inicio;

SELECT '2. APARELHOS OCUPADOS SEM SESSAO' AS secao;
SELECT ap.id, ap.nome, ap.status
FROM aparelhos ap
LEFT JOIN sessoes_uso su
  ON su.aparelho_id = ap.id AND su.status = 'em_andamento'
WHERE ap.ativo = 1 AND ap.status = 'ocupado' AND su.id IS NULL;

SELECT '3. SESSAO EM ANDAMENTO COM APARELHO NAO OCUPADO' AS secao;
SELECT su.id AS sessao_id, ap.id AS aparelho_id, ap.nome, ap.status
FROM sessoes_uso su
JOIN aparelhos ap ON ap.id = su.aparelho_id
WHERE su.status = 'em_andamento' AND ap.status <> 'ocupado';

SELECT '4. DUPLICIDADES ATIVAS - GRUPOS' AS secao;
SELECT academia_id, LOWER(TRIM(nome)) AS nome_normalizado, COUNT(*) AS total,
       GROUP_CONCAT(id ORDER BY id) AS ids
FROM grupos_equipamento
WHERE ativo = 1
GROUP BY academia_id, LOWER(TRIM(nome))
HAVING COUNT(*) > 1;

SELECT '5. DUPLICIDADES ATIVAS - APARELHOS' AS secao;
SELECT academia_id, LOWER(TRIM(nome)) AS nome_normalizado, COUNT(*) AS total,
       GROUP_CONCAT(id ORDER BY id) AS ids
FROM aparelhos
WHERE ativo = 1
GROUP BY academia_id, LOWER(TRIM(nome))
HAVING COUNT(*) > 1;

SELECT '6. DUPLICIDADES ATIVAS - EXERCICIOS' AS secao;
SELECT academia_id, LOWER(TRIM(nome)) AS nome_normalizado, COUNT(*) AS total,
       GROUP_CONCAT(id ORDER BY id) AS ids
FROM exercicios
WHERE ativo = 1
GROUP BY academia_id, LOWER(TRIM(nome))
HAVING COUNT(*) > 1;

SELECT '7. DUPLICIDADES ATIVAS - PLANOS DO MESMO ALUNO' AS secao;
SELECT academia_id, aluno_id, LOWER(TRIM(nome)) AS nome_normalizado, COUNT(*) AS total,
       GROUP_CONCAT(id ORDER BY id) AS ids
FROM planos_treino
WHERE ativo = 1
GROUP BY academia_id, aluno_id, LOWER(TRIM(nome))
HAVING COUNT(*) > 1;

SELECT '8. EXERCICIO REPETIDO NO MESMO PLANO' AS secao;
SELECT academia_id, plano_id, exercicio_id, COUNT(*) AS total,
       GROUP_CONCAT(id ORDER BY id) AS ids
FROM plano_exercicios
GROUP BY academia_id, plano_id, exercicio_id
HAVING COUNT(*) > 1;

SELECT '9. RESIDUOS DE AUDITORIA - REVISAR MANUALMENTE' AS secao;
SELECT 'alunos' AS origem, id, nome, status AS detalhe
FROM alunos WHERE LOWER(nome) LIKE '%auditoria%'
UNION ALL
SELECT 'grupos', id, nome, IF(ativo = 1, 'ativo', 'inativo')
FROM grupos_equipamento WHERE LOWER(nome) LIKE '%auditoria%'
UNION ALL
SELECT 'aparelhos', id, nome, CONCAT(IF(ativo = 1, 'ativo', 'inativo'), ' / ', status)
FROM aparelhos WHERE LOWER(nome) LIKE '%auditoria%'
UNION ALL
SELECT 'exercicios', id, nome, IF(ativo = 1, 'ativo', 'inativo')
FROM exercicios WHERE LOWER(nome) LIKE '%auditoria%'
UNION ALL
SELECT 'planos_treino', id, nome, IF(ativo = 1, 'ativo', 'inativo')
FROM planos_treino WHERE LOWER(nome) LIKE '%auditoria%'
ORDER BY origem, id;

SELECT '10. INTEGRIDADE DE REFERENCIAS PRINCIPAIS' AS secao;
SELECT 'plano_exercicio_sem_plano' AS problema, COUNT(*) AS total
FROM plano_exercicios pe LEFT JOIN planos_treino pt ON pt.id = pe.plano_id WHERE pt.id IS NULL
UNION ALL
SELECT 'plano_exercicio_sem_exercicio', COUNT(*)
FROM plano_exercicios pe LEFT JOIN exercicios e ON e.id = pe.exercicio_id WHERE e.id IS NULL
UNION ALL
SELECT 'historico_sem_aluno', COUNT(*)
FROM historico h LEFT JOIN alunos a ON a.id = h.aluno_id WHERE a.id IS NULL
UNION ALL
SELECT 'historico_sem_aparelho', COUNT(*)
FROM historico h LEFT JOIN aparelhos a ON a.id = h.aparelho_id WHERE a.id IS NULL;


SELECT '11. STATUS FORA DO DOMINIO ESPERADO' AS secao;
SELECT 'alunos.status' AS campo, id, nome AS registro, status AS valor
FROM alunos
WHERE status NOT IN ('ativo', 'inativo')
UNION ALL
SELECT 'aparelhos.status', id, nome, status
FROM aparelhos
WHERE status NOT IN ('livre', 'ocupado', 'manutencao', 'offline')
UNION ALL
SELECT 'historico.status', id, exercicio, status
FROM historico
WHERE status NOT IN ('concluido', 'cancelado', 'abandonado')
UNION ALL
SELECT 'sessoes_uso.status', id, exercicio, status
FROM sessoes_uso
WHERE status NOT IN ('em_andamento', 'concluido', 'cancelado', 'abandonado');

SELECT '12. ITENS DE TREINO COM VALORES INVALIDOS' AS secao;
SELECT id, plano_id, exercicio_id, series, repeticoes, descanso_segundos, ordem
FROM plano_exercicios
WHERE series <= 0
   OR repeticoes <= 0
   OR descanso_segundos < 0
   OR descanso_segundos > 600
   OR ordem <= 0;

SELECT '13. RFID VAZIO OU DUPLICADO POR ACADEMIA' AS secao;
SELECT 'rfid_vazio' AS problema, academia_id, NULL AS rfid, COUNT(*) AS total, GROUP_CONCAT(id ORDER BY id) AS ids
FROM alunos
WHERE TRIM(COALESCE(rfid, '')) = ''
GROUP BY academia_id
UNION ALL
SELECT 'rfid_duplicado', academia_id, UPPER(TRIM(rfid)), COUNT(*), GROUP_CONCAT(id ORDER BY id)
FROM alunos
WHERE TRIM(COALESCE(rfid, '')) <> ''
GROUP BY academia_id, UPPER(TRIM(rfid))
HAVING COUNT(*) > 1;
