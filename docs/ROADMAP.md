# Roadmap do FITID

## Validado

1. ESP32-S3 N16R8: Flash, PSRAM, Wi-Fi e USB.
2. RC522 com cartão/tag reais.
3. Hosyond ST7796U com TFT_eSPI.
4. SPI compartilhado LCD + RC522.
5. V2 offline com RFID, séries, descanso e progressão.
6. V3 real: RFID -> Wi-Fi -> API -> MySQL -> heartbeat -> finalização -> histórico -> aparelho livre.
7. Web/Firebase/backend auditados funcionalmente.
8. Dashboard, estatísticas, lotação pública, área do aluno e simulador RFID auditados.

## Agora — consolidação e GIF

1. executar a auditoria SQL do banco atual;
2. corrigir resíduos/duplicidades encontrados manualmente;
3. executar `2026-10-28_consolidacao_auditoria.sql`;
4. validar novamente CRUDs com as novas regras de unicidade;
5. testar `diagnostics/gif_http_tft_test`;
6. compilar e testar a V4 GIF;
7. repetir uma sessão física completa com GIF ativo;
8. somente após isso promover a V4 como baseline.

## Depois

- integrar touch FT6336U usando level shifter bidirecional;
- substituir a confirmação de série por toque;
- fallback QR Code;
- autenticação do dispositivo físico;
- múltiplas estações reais;
- acabamento físico/visual final;
- limpeza dos warnings de migração futura do React Router quando conveniente.

## Arquitetura mantida

- Web: React/Vite/TypeScript;
- Mobile: React Native/Expo/TypeScript;
- Auth: Firebase Authentication;
- Backend: Node.js/Express/Socket.IO;
- Banco: MySQL;
- hardware consulta o backend; MySQL continua fonte oficial de dados.
