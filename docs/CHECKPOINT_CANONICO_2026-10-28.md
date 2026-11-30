> Cópia de distribuição: identificadores RFID físicos foram substituídos por valores fictícios.

# FITID — Checkpoint canônico — 28/10/2026

## Marco físico validado

O fluxo físico V3 foi validado integralmente com hardware real:

1. ESP32-S3 conectou ao Wi-Fi;
2. RC522 leu a tag `AA:00:00:02`;
3. `GET /dispositivo/fitcenter/1/...` respondeu HTTP 200;
4. backend identificou Bruce e Supino 01;
5. API retornou Supino reto, 4x10, descanso e próximo exercício;
6. heartbeat respondeu HTTP 200 durante a sessão;
7. quatro séries foram concluídas no protótipo;
8. finalização respondeu HTTP 200;
9. histórico foi persistido no MySQL;
10. Supino 01 retornou ao status `livre`.

A V3 validada está preservada em `firmware/checkpoints/fitid_firmware_v3_api_validado/`.

## Web/backend validados

- React/Vite em `localhost:5173`;
- Firebase Authentication;
- sessão administrativa Node/Express;
- login/logout/rota protegida/refresh;
- CRUDs principais;
- histórico;
- simulador RFID;
- dashboard e estatísticas;
- lotação pública;
- área do aluno.

## Correções pós-auditoria

- unicidade de aparelhos ativos;
- unicidade de exercícios ativos;
- unicidade do nome do treino ativo por aluno;
- exercício único por plano;
- bloqueio da remoção de exercício usado por treino ativo;
- exclusão permanente segura para aluno sem treinos, sessões ou histórico;
- mensagens Web sem JSON técnico por padrão;
- erro explícito para academia inexistente na lotação;
- arquivos de configuração sanitizados;
- auditoria SQL não destrutiva.

## GIF

Nova V4 candidata implementa GIF animado por:

`backend cache -> HTTP LAN -> LittleFS -> AnimatedGIF -> Hosyond`.

Ainda não é baseline físico. Primeiro executar `firmware/diagnostics/gif_http_tft_test/` e depois validar `firmware/fitid_firmware_v4_gif/`.

## Touch

Continua pendente. FT6336U só deve ser ligado após o conversor lógico bidirecional 3,3 V <-> 5 V estar soldado. SDA/SCL da Hosyond mediram 5 V em repouso quando alimentada em 5 V.


## Próxima execução recomendada

Seguir `docs/PROXIMOS_TESTES_2026-10-28.md`: backup -> auditoria/limpeza/migração -> smoke Web/backend -> teste GIF isolado -> somente então V4 completa.
