USE fitid;

-- FITID - Limpeza CONSERVADORA dos registros temporários usados na auditoria manual de 28/10/2026.
-- O script mira somente os nomes de teste usados durante a auditoria desta conversa.
-- Ele NÃO remove nenhum aluno/aparelho com histórico ou sessão, e NÃO toca em Bruce/Carlos/Bartolomeu.
-- Execute primeiro database/auditoria_estado_atual_2026-10-28.sql e revise o que será atingido.

START TRANSACTION;

-- 1) Itens pertencentes ao plano temporário, apenas quando nunca foram usados por histórico/sessão.
DELETE pe
FROM plano_exercicios pe
JOIN planos_treino pt ON pt.id = pe.plano_id
LEFT JOIN historico h ON h.plano_exercicio_id = pe.id
LEFT JOIN sessoes_uso su ON su.plano_exercicio_id = pe.id
WHERE LOWER(TRIM(pt.nome)) LIKE 'treino teste auditoria%'
  AND h.id IS NULL
  AND su.id IS NULL;

-- 2) Plano temporário vazio e sem qualquer sessão/histórico por seus itens.
DELETE pt
FROM planos_treino pt
LEFT JOIN plano_exercicios pe ON pe.plano_id = pt.id
WHERE LOWER(TRIM(pt.nome)) LIKE 'treino teste auditoria%'
  AND pe.id IS NULL;

-- 3) Alunos de teste, somente se não tiverem histórico, sessão ou plano restante.
DELETE a
FROM alunos a
LEFT JOIN historico h ON h.aluno_id = a.id
LEFT JOIN sessoes_uso su ON su.aluno_id = a.id
LEFT JOIN planos_treino pt ON pt.aluno_id = a.id
WHERE (
       LOWER(TRIM(a.nome)) LIKE 'aluno teste auditoria%'
    OR LOWER(TRIM(a.nome)) LIKE 'aluno teste treino%'
)
  AND h.id IS NULL
  AND su.id IS NULL
  AND pt.id IS NULL;

-- 4) Exercícios temporários sem itens de treino restantes.
DELETE e
FROM exercicios e
LEFT JOIN plano_exercicios pe ON pe.exercicio_id = e.id
WHERE (
       LOWER(TRIM(e.nome)) LIKE 'exercício teste auditoria%'
    OR LOWER(TRIM(e.nome)) LIKE 'exercicio teste auditoria%'
    OR LOWER(TRIM(e.nome)) IN ('exercício teste 2', 'exercicio teste 2')
)
  AND pe.id IS NULL;

-- 5) Aparelhos temporários, somente se nunca tiveram histórico nem sessão.
DELETE ap
FROM aparelhos ap
LEFT JOIN historico h ON h.aparelho_id = ap.id
LEFT JOIN sessoes_uso su ON su.aparelho_id = ap.id
WHERE LOWER(TRIM(ap.nome)) LIKE 'aparelho teste auditoria%'
  AND h.id IS NULL
  AND su.id IS NULL;

-- 6) Grupos temporários sem aparelho/exercício restante.
DELETE g
FROM grupos_equipamento g
LEFT JOIN aparelhos ap ON ap.grupo_id = g.id
LEFT JOIN exercicios e ON e.grupo_id = g.id
WHERE (
       LOWER(TRIM(g.nome)) LIKE 'grupo teste auditoria%'
    OR LOWER(TRIM(g.nome)) LIKE 'grupo exercício auditoria%'
    OR LOWER(TRIM(g.nome)) LIKE 'grupo exercicio auditoria%'
)
  AND ap.id IS NULL
  AND e.id IS NULL;

COMMIT;

-- Resultado: se algo permanecer, houve vínculo e o registro foi intencionalmente preservado.
SELECT 'RESÍDUOS DE AUDITORIA QUE PERMANECERAM (REVISAR)' AS secao;
SELECT 'alunos' AS origem, id, nome FROM alunos
WHERE LOWER(nome) LIKE '%teste%auditoria%' OR LOWER(nome) LIKE 'aluno teste treino%'
UNION ALL
SELECT 'grupos', id, nome FROM grupos_equipamento
WHERE LOWER(nome) LIKE '%teste%auditoria%' OR LOWER(nome) LIKE 'grupo%exercício%auditoria%' OR LOWER(nome) LIKE 'grupo%exercicio%auditoria%'
UNION ALL
SELECT 'aparelhos', id, nome FROM aparelhos WHERE LOWER(nome) LIKE 'aparelho teste auditoria%'
UNION ALL
SELECT 'exercicios', id, nome FROM exercicios
WHERE LOWER(nome) LIKE '%teste%auditoria%' OR LOWER(nome) IN ('exercício teste 2', 'exercicio teste 2')
UNION ALL
SELECT 'planos_treino', id, nome FROM planos_treino WHERE LOWER(nome) LIKE 'treino teste auditoria%'
ORDER BY origem, id;