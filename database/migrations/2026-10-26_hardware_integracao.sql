-- Distribuição pública: UID fictício para seed de demonstração. Não substitui uma tag física cadastrada.
USE fitid;

-- FITID - Migração para integração do hardware físico (2026-10-26)
-- O backend também cria as colunas abaixo automaticamente quando ausentes.

SET @schema_name = DATABASE();

SET @sql = IF(
  EXISTS(
    SELECT 1 FROM information_schema.COLUMNS
    WHERE TABLE_SCHEMA = @schema_name
      AND TABLE_NAME = 'plano_exercicios'
      AND COLUMN_NAME = 'descanso_segundos'
  ),
  'SELECT 1',
  'ALTER TABLE plano_exercicios ADD COLUMN descanso_segundos INT NOT NULL DEFAULT 45 AFTER repeticoes'
);
PREPARE stmt FROM @sql; EXECUTE stmt; DEALLOCATE PREPARE stmt;

SET @sql = IF(
  EXISTS(
    SELECT 1 FROM information_schema.COLUMNS
    WHERE TABLE_SCHEMA = @schema_name
      AND TABLE_NAME = 'sessoes_uso'
      AND COLUMN_NAME = 'descanso_segundos'
  ),
  'SELECT 1',
  'ALTER TABLE sessoes_uso ADD COLUMN descanso_segundos INT NOT NULL DEFAULT 45 AFTER repeticoes'
);
PREPARE stmt FROM @sql; EXECUTE stmt; DEALLOCATE PREPARE stmt;

-- A tag AA:00:00:02 foi escolhida como pulseira RFID fictícia do Bruce no seed.
-- Só troca o valor fictício do seed antigo; não sobrescreve um RFID que já tenha sido personalizado.
UPDATE alunos a
JOIN academias ac ON ac.id = a.academia_id
SET a.rfid = 'AA:00:00:02'
WHERE ac.codigo = 'fitcenter'
  AND a.nome = 'Bruce'
  AND a.rfid = '123456';
