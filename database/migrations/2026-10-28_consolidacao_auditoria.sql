-- Distribuição pública: UID fictício para seed de demonstração. Não substitui uma tag física cadastrada.
USE fitid;

-- FITID - Consolidação pós-auditoria funcional (28/10/2026)
-- Objetivos:
-- 1) impedir nomes duplicados entre aparelhos/exercícios/treinos ATIVOS;
-- 2) impedir o mesmo exercício duas vezes no mesmo treino;
-- 3) preservar a estratégia de remoção lógica (ativo=0).
--
-- IMPORTANTE: este script NÃO apaga nem mescla dados automaticamente.
-- Se houver duplicidades ativas, o índice correspondente é apenas adiado e
-- um aviso é retornado. Corrija as duplicidades e execute a migração novamente.

SET @schema_name = DATABASE();

-- Esta migração é cumulativa: também garante os campos introduzidos na integração física de 26/10.
SET @sql = IF(
  EXISTS(
    SELECT 1 FROM information_schema.COLUMNS
    WHERE TABLE_SCHEMA = @schema_name AND TABLE_NAME = 'plano_exercicios' AND COLUMN_NAME = 'descanso_segundos'
  ),
  'SELECT ''plano_exercicios.descanso_segundos já existe'' AS info',
  'ALTER TABLE plano_exercicios ADD COLUMN descanso_segundos INT NOT NULL DEFAULT 45 AFTER repeticoes'
);
PREPARE stmt FROM @sql; EXECUTE stmt; DEALLOCATE PREPARE stmt;

SET @sql = IF(
  EXISTS(
    SELECT 1 FROM information_schema.COLUMNS
    WHERE TABLE_SCHEMA = @schema_name AND TABLE_NAME = 'sessoes_uso' AND COLUMN_NAME = 'descanso_segundos'
  ),
  'SELECT ''sessoes_uso.descanso_segundos já existe'' AS info',
  'ALTER TABLE sessoes_uso ADD COLUMN descanso_segundos INT NOT NULL DEFAULT 45 AFTER repeticoes'
);
PREPARE stmt FROM @sql; EXECUTE stmt; DEALLOCATE PREPARE stmt;

-- Mantém a decisão física já validada: a tag fictícia do Bruce substitui apenas o RFID fictício antigo.
UPDATE alunos a
JOIN academias ac ON ac.id = a.academia_id
SET a.rfid = 'AA:00:00:02'
WHERE ac.codigo = 'fitcenter'
  AND a.nome = 'Bruce'
  AND a.rfid = '123456';


-- ---------------------------------------------------------
-- CORREÇÃO DE MÍDIA SEED: o projeto antigo associava "Remada baixa"
-- a um GIF de "remada alta com barra". É melhor ficar sem animação
-- do que demonstrar o movimento errado. A alteração é condicionada
-- exatamente à URL antiga conhecida.
-- ---------------------------------------------------------
UPDATE exercicios
SET gif = NULL
WHERE LOWER(TRIM(nome)) = 'remada baixa'
  AND gif LIKE '%/remada-alta-com-barra.gif';

-- ---------------------------------------------------------
-- GRUPOS: nome único somente entre registros ATIVOS.
-- Bancos antigos podiam ter UNIQUE(academia_id, nome), o que conflitava
-- com a remoção lógica e impedia reutilizar o nome depois de remover um grupo.
-- ---------------------------------------------------------
SET @sql = IF(
  EXISTS(
    SELECT 1 FROM information_schema.COLUMNS
    WHERE TABLE_SCHEMA = @schema_name AND TABLE_NAME = 'grupos_equipamento' AND COLUMN_NAME = 'nome_ativo'
  ),
  'SELECT ''grupos_equipamento.nome_ativo já existe'' AS info',
  'ALTER TABLE grupos_equipamento ADD COLUMN nome_ativo VARCHAR(100) GENERATED ALWAYS AS (CASE WHEN ativo = 1 THEN LOWER(TRIM(nome)) ELSE NULL END) STORED'
);
PREPARE stmt FROM @sql; EXECUTE stmt; DEALLOCATE PREPARE stmt;

SET @tem_dup = (
  SELECT COUNT(*) FROM (
    SELECT academia_id, LOWER(TRIM(nome)) nome_normalizado
    FROM grupos_equipamento WHERE ativo = 1
    GROUP BY academia_id, LOWER(TRIM(nome)) HAVING COUNT(*) > 1
  ) d
);
SET @indice_existe = (
  SELECT COUNT(*) FROM information_schema.STATISTICS
  WHERE TABLE_SCHEMA = @schema_name AND TABLE_NAME = 'grupos_equipamento' AND INDEX_NAME = 'uq_grupos_nome_ativo'
);
SET @sql = IF(@indice_existe > 0,
  'SELECT ''uq_grupos_nome_ativo já existe'' AS info',
  IF(@tem_dup = 0,
    'CREATE UNIQUE INDEX uq_grupos_nome_ativo ON grupos_equipamento (academia_id, nome_ativo)',
    'SELECT ''ATENÇÃO: existem grupos ativos duplicados; índice não criado.'' AS aviso'
  )
);
PREPARE stmt FROM @sql; EXECUTE stmt; DEALLOCATE PREPARE stmt;

-- Localiza um UNIQUE legado composto exatamente por academia_id,nome.
SET @indice_grupo_legado = (
  SELECT indice FROM (
    SELECT INDEX_NAME AS indice,
           GROUP_CONCAT(COLUMN_NAME ORDER BY SEQ_IN_INDEX SEPARATOR ',') AS colunas,
           MIN(NON_UNIQUE) AS nao_unico
    FROM information_schema.STATISTICS
    WHERE TABLE_SCHEMA = @schema_name AND TABLE_NAME = 'grupos_equipamento'
    GROUP BY INDEX_NAME
  ) x
  WHERE x.nao_unico = 0
    AND x.colunas = 'academia_id,nome'
    AND x.indice <> 'uq_grupos_nome_ativo'
  LIMIT 1
);
SET @indice_grupo_novo_ok = (
  SELECT COUNT(*) FROM information_schema.STATISTICS
  WHERE TABLE_SCHEMA = @schema_name AND TABLE_NAME = 'grupos_equipamento' AND INDEX_NAME = 'uq_grupos_nome_ativo'
);
SET @sql = IF(@indice_grupo_legado IS NOT NULL AND @indice_grupo_novo_ok > 0,
  CONCAT('ALTER TABLE grupos_equipamento DROP INDEX `', REPLACE(@indice_grupo_legado, '`', '``'), '`'),
  'SELECT ''Nenhum índice UNIQUE legado de grupos precisa ser removido'' AS info'
);
PREPARE stmt FROM @sql; EXECUTE stmt; DEALLOCATE PREPARE stmt;

-- ---------------------------------------------------------
-- APARELHOS: nome único entre registros ativos da academia
-- ---------------------------------------------------------
SET @sql = IF(
  EXISTS(
    SELECT 1 FROM information_schema.COLUMNS
    WHERE TABLE_SCHEMA = @schema_name AND TABLE_NAME = 'aparelhos' AND COLUMN_NAME = 'nome_ativo'
  ),
  'SELECT ''aparelhos.nome_ativo já existe'' AS info',
  'ALTER TABLE aparelhos ADD COLUMN nome_ativo VARCHAR(100) GENERATED ALWAYS AS (CASE WHEN ativo = 1 THEN LOWER(TRIM(nome)) ELSE NULL END) STORED'
);
PREPARE stmt FROM @sql; EXECUTE stmt; DEALLOCATE PREPARE stmt;

SET @tem_dup = (
  SELECT COUNT(*) FROM (
    SELECT academia_id, LOWER(TRIM(nome)) nome_normalizado
    FROM aparelhos WHERE ativo = 1
    GROUP BY academia_id, LOWER(TRIM(nome)) HAVING COUNT(*) > 1
  ) d
);
SET @indice_existe = (
  SELECT COUNT(*) FROM information_schema.STATISTICS
  WHERE TABLE_SCHEMA = @schema_name AND TABLE_NAME = 'aparelhos' AND INDEX_NAME = 'uq_aparelhos_nome_ativo'
);
SET @sql = IF(@indice_existe > 0,
  'SELECT ''uq_aparelhos_nome_ativo já existe'' AS info',
  IF(@tem_dup = 0,
    'CREATE UNIQUE INDEX uq_aparelhos_nome_ativo ON aparelhos (academia_id, nome_ativo)',
    'SELECT ''ATENÇÃO: existem aparelhos ativos duplicados; índice não criado.'' AS aviso'
  )
);
PREPARE stmt FROM @sql; EXECUTE stmt; DEALLOCATE PREPARE stmt;

-- ---------------------------------------------------------
-- EXERCÍCIOS: nome único entre registros ativos da academia
-- ---------------------------------------------------------
SET @sql = IF(
  EXISTS(
    SELECT 1 FROM information_schema.COLUMNS
    WHERE TABLE_SCHEMA = @schema_name AND TABLE_NAME = 'exercicios' AND COLUMN_NAME = 'nome_ativo'
  ),
  'SELECT ''exercicios.nome_ativo já existe'' AS info',
  'ALTER TABLE exercicios ADD COLUMN nome_ativo VARCHAR(100) GENERATED ALWAYS AS (CASE WHEN ativo = 1 THEN LOWER(TRIM(nome)) ELSE NULL END) STORED'
);
PREPARE stmt FROM @sql; EXECUTE stmt; DEALLOCATE PREPARE stmt;

SET @tem_dup = (
  SELECT COUNT(*) FROM (
    SELECT academia_id, LOWER(TRIM(nome)) nome_normalizado
    FROM exercicios WHERE ativo = 1
    GROUP BY academia_id, LOWER(TRIM(nome)) HAVING COUNT(*) > 1
  ) d
);
SET @indice_existe = (
  SELECT COUNT(*) FROM information_schema.STATISTICS
  WHERE TABLE_SCHEMA = @schema_name AND TABLE_NAME = 'exercicios' AND INDEX_NAME = 'uq_exercicios_nome_ativo'
);
SET @sql = IF(@indice_existe > 0,
  'SELECT ''uq_exercicios_nome_ativo já existe'' AS info',
  IF(@tem_dup = 0,
    'CREATE UNIQUE INDEX uq_exercicios_nome_ativo ON exercicios (academia_id, nome_ativo)',
    'SELECT ''ATENÇÃO: existem exercícios ativos duplicados; índice não criado.'' AS aviso'
  )
);
PREPARE stmt FROM @sql; EXECUTE stmt; DEALLOCATE PREPARE stmt;

-- ---------------------------------------------------------
-- PLANOS: mesmo aluno não deve ter dois treinos ativos com o mesmo nome
-- ---------------------------------------------------------
SET @sql = IF(
  EXISTS(
    SELECT 1 FROM information_schema.COLUMNS
    WHERE TABLE_SCHEMA = @schema_name AND TABLE_NAME = 'planos_treino' AND COLUMN_NAME = 'nome_ativo'
  ),
  'SELECT ''planos_treino.nome_ativo já existe'' AS info',
  'ALTER TABLE planos_treino ADD COLUMN nome_ativo VARCHAR(100) GENERATED ALWAYS AS (CASE WHEN ativo = 1 THEN LOWER(TRIM(nome)) ELSE NULL END) STORED'
);
PREPARE stmt FROM @sql; EXECUTE stmt; DEALLOCATE PREPARE stmt;

SET @tem_dup = (
  SELECT COUNT(*) FROM (
    SELECT academia_id, aluno_id, LOWER(TRIM(nome)) nome_normalizado
    FROM planos_treino WHERE ativo = 1
    GROUP BY academia_id, aluno_id, LOWER(TRIM(nome)) HAVING COUNT(*) > 1
  ) d
);
SET @indice_existe = (
  SELECT COUNT(*) FROM information_schema.STATISTICS
  WHERE TABLE_SCHEMA = @schema_name AND TABLE_NAME = 'planos_treino' AND INDEX_NAME = 'uq_planos_nome_ativo'
);
SET @sql = IF(@indice_existe > 0,
  'SELECT ''uq_planos_nome_ativo já existe'' AS info',
  IF(@tem_dup = 0,
    'CREATE UNIQUE INDEX uq_planos_nome_ativo ON planos_treino (academia_id, aluno_id, nome_ativo)',
    'SELECT ''ATENÇÃO: existem treinos ativos duplicados para o mesmo aluno; índice não criado.'' AS aviso'
  )
);
PREPARE stmt FROM @sql; EXECUTE stmt; DEALLOCATE PREPARE stmt;

-- ---------------------------------------------------------
-- ITENS DO TREINO: um exercício aparece no máximo uma vez em cada plano
-- ---------------------------------------------------------
SET @tem_dup = (
  SELECT COUNT(*) FROM (
    SELECT plano_id, exercicio_id
    FROM plano_exercicios
    GROUP BY plano_id, exercicio_id HAVING COUNT(*) > 1
  ) d
);
SET @indice_existe = (
  SELECT COUNT(*) FROM information_schema.STATISTICS
  WHERE TABLE_SCHEMA = @schema_name AND TABLE_NAME = 'plano_exercicios' AND INDEX_NAME = 'uq_plano_exercicio_unico'
);
SET @sql = IF(@indice_existe > 0,
  'SELECT ''uq_plano_exercicio_unico já existe'' AS info',
  IF(@tem_dup = 0,
    'CREATE UNIQUE INDEX uq_plano_exercicio_unico ON plano_exercicios (plano_id, exercicio_id)',
    'SELECT ''ATENÇÃO: há exercício repetido dentro de pelo menos um treino; índice não criado.'' AS aviso'
  )
);
PREPARE stmt FROM @sql; EXECUTE stmt; DEALLOCATE PREPARE stmt;

-- ---------------------------------------------------------
-- RELATÓRIO FINAL DE POSSÍVEIS DUPLICIDADES PENDENTES
-- ---------------------------------------------------------
SELECT 'grupos_equipamento' AS entidade, academia_id, LOWER(TRIM(nome)) AS chave, COUNT(*) AS total
FROM grupos_equipamento WHERE ativo = 1
GROUP BY academia_id, LOWER(TRIM(nome)) HAVING COUNT(*) > 1;

SELECT 'aparelhos' AS entidade, academia_id, LOWER(TRIM(nome)) AS chave, COUNT(*) AS total
FROM aparelhos WHERE ativo = 1
GROUP BY academia_id, LOWER(TRIM(nome)) HAVING COUNT(*) > 1;

SELECT 'exercicios' AS entidade, academia_id, LOWER(TRIM(nome)) AS chave, COUNT(*) AS total
FROM exercicios WHERE ativo = 1
GROUP BY academia_id, LOWER(TRIM(nome)) HAVING COUNT(*) > 1;

SELECT 'planos_treino' AS entidade, academia_id, CONCAT(aluno_id, ':', LOWER(TRIM(nome))) AS chave, COUNT(*) AS total
FROM planos_treino WHERE ativo = 1
GROUP BY academia_id, aluno_id, LOWER(TRIM(nome)) HAVING COUNT(*) > 1;

SELECT 'plano_exercicios' AS entidade, academia_id, CONCAT(plano_id, ':', exercicio_id) AS chave, COUNT(*) AS total
FROM plano_exercicios
GROUP BY academia_id, plano_id, exercicio_id HAVING COUNT(*) > 1;

