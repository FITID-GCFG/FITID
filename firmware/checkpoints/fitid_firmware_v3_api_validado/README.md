> Distribuição pública: os UIDs físicos foram substituídos por exemplos fictícios.

# FITID Firmware V3 API — checkpoint físico validado

Este diretório preserva **sem alterações funcionais** o firmware V3 que passou pelo teste físico completo em 28/10/2026:

- RC522 leu a tag `AA:00:00:02`;
- ESP32-S3 conectou ao Wi-Fi e ao backend Node.js;
- API retornou Bruce / Supino 01 / Supino reto / 4x10;
- heartbeat respondeu HTTP 200;
- quatro séries foram concluídas;
- `POST /sessoes/:token/finalizar` respondeu HTTP 200;
- histórico foi gravado;
- Supino 01 voltou para `livre`.

Também contém a correção validada da reconexão Wi-Fi (`WiFi.disconnect(...)` antes de nova tentativa).

**Não usar este checkpoint para experimentar GIF/touch.** Novas funções ficam em versões candidatas separadas.


Para recompilar este checkpoint, copie `config.example.h` para `config.h` e preencha somente os dados locais. O `config.h` real não deve ser versionado.
