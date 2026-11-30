> Cópia de distribuição: identificadores RFID físicos foram substituídos por valores fictícios.

# FITID — Alterações da baseline de integração de hardware (26/10/2026)

Esta baseline parte do projeto oficial anterior e incorpora o estado físico realmente validado do protótipo, além de preparar a integração do ESP32-S3 com o backend FITID.

## Estado físico preservado

- ESP32-S3 N16R8 validada.
- Hosyond 3,5" ST7796U validada via TFT_eSPI.
- RC522 validado e funcionando simultaneamente com o LCD no SPI compartilhado.
- SPI: MOSI GPIO11, SCK GPIO12, MISO GPIO13.
- LCD: CS GPIO10, DC GPIO9, RST GPIO8.
- RC522: SS GPIO4, RST GPIO5, alimentação 3,3 V.
- GND comum obrigatório e revalidado após a causa raiz do problema de tela.
- `SPI_PORT 2` mantido para ESP32-S3.
- Touch FT6336U continua pendente do conversor lógico bidirecional 3,3 V ↔ 5 V; SDA/SCL não devem ser ligados diretamente enquanto o lado externo da Hosyond estiver em 5 V.

## Firmware

### Checkpoint V2 local validado

`firmware/checkpoints/fitid_firmware_v2_local_validado/`

Preserva o firmware que já foi testado fisicamente com RFID, LCD, séries, descanso e progressão local de exercícios. É o rollback seguro.

### V3 API — preparada para o próximo teste

`firmware/fitid_firmware_v3_api/`

A V3 passa a:

- conectar ao Wi-Fi;
- ler o UID físico do RC522;
- consultar `GET /dispositivo/:codigo/:aparelhoId/:rfid`;
- exibir no LCD os dados vindos do backend;
- manter `sessao_token` em NVS;
- enviar heartbeat;
- controlar séries e descanso;
- finalizar via `POST /sessoes/:token/finalizar`;
- recuperar/cancelar uma sessão pendente após reinício;
- mostrar o próximo exercício/grupo retornado pela API.

`config.h` contém somente placeholders locais e é ignorado pelo Git. O modelo versionável é `config.example.h`.

## Backend

- servidor preparado para escutar em `0.0.0.0` por padrão (`HOST` configurável);
- exibição dos IPv4 LAN no startup;
- normalização de RFID físico em formato hexadecimal com `:`;
- descanso por exercício (`descanso_segundos`);
- sessão de uso armazena o descanso;
- rota do dispositivo retorna descanso e próximo exercício/grupo;
- rota da sessão retorna os mesmos dados;
- fluxo oficial continua baseado em sessão/token, heartbeat e finalização.

## Banco de dados

- `plano_exercicios.descanso_segundos`;
- `sessoes_uso.descanso_segundos`;
- seed do Bruce usa `AA:00:00:02`;
- migração incremental criada em `database/migrations/2026-10-26_hardware_integracao.sql` para bancos já existentes.

## Web

- tela de treinos permite configurar descanso em segundos;
- tipos/schema atualizados;
- tela do aparelho usa o descanso retornado pela sessão;
- próximo exercício/grupo pode ser apresentado.

## Documentação

Foram atualizados/criados:

- `docs/CHECKPOINT_CANONICO_2026-10-26.md`
- `docs/INTEGRACAO_HARDWARE_API.md`
- `docs/HARDWARE.md`
- `docs/ROADMAP.md`
- `docs/ARQUITETURA.md`
- `docs/DECISOES.md`
- `docs/VALIDACAO_BASELINE.md`

## Validações executadas nesta baseline

- `node --check backend/server.js`: OK.
- Transpilação/sintaxe dos TS/TSX alterados: OK.
- Estrutura do sketch V3 revisada: OK.
- Não foi possível realizar compilação Arduino real dentro do ambiente desta revisão porque as bibliotecas/board package locais do Arduino IDE do projeto não estão instaladas neste ambiente. A V3 deve ser considerada **pronta para teste físico**, não ainda fisicamente validada.
- Build completo Web/Mobile não foi executado nesta revisão porque o ZIP não contém `node_modules`; use os scripts de preparação/verificação no Windows após extrair.

## Próxima validação obrigatória

1. Aplicar a migração no MySQL existente.
2. Iniciar backend e confirmar o IP LAN exibido.
3. Editar `firmware/diagnostics/wifi_api_smoke_test/wifi_api_smoke_test.ino` com SSID/senha/IP e obter HTTP 200 de `/diagnostico`.
4. Somente após o smoke test, configurar `firmware/fitid_firmware_v3_api/config.h` e testar a V3 no hardware.
5. Confirmar que a tag `AA:00:00:02` abre uma sessão real para o aparelho `Supino 01` (ID 1), mostra Bruce/Supino reto e libera/gera histórico ao concluir.
