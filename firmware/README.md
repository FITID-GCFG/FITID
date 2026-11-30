# Firmware do FITID

Firmware embarcado do protótipo físico do FITID.

## Hardware validado até 28/10/2026

- ESP32-S3 N16R8 (16 MB Flash + 8 MB PSRAM)
- RC522 RFID
- Display Hosyond 3,5" 320x480, controlador ST7796U por SPI
- Wi-Fi -> backend Node.js -> MySQL validado fisicamente
- Touch FT6336U pendente do conversor lógico bidirecional 3,3 V <-> 5 V

## Pinagem validada

### SPI compartilhado
- MOSI: GPIO11
- SCK: GPIO12
- MISO: GPIO13

### Hosyond ST7796U
- LCD_CS: GPIO10
- LCD_RST: GPIO8
- LCD_RS/DC: GPIO9
- SDI(MOSI): GPIO11
- SCK: GPIO12
- SDO(MISO): GPIO13
- VCC: fonte externa 5 V
- GND: GND comum com ESP32 e fonte

### RC522
- SDA/SS: GPIO4
- RST: GPIO5
- MOSI: GPIO11
- SCK: GPIO12
- MISO: GPIO13
- 3.3V: 3V3
- GND: GND comum

### Touch FT6336U reservado
- CTP_SDA: GPIO6
- CTP_SCL: GPIO7
- CTP_RST: GPIO15
- CTP_INT: GPIO16

**Não ligar SDA/SCL do touch diretamente ao ESP32.** Foram medidos 5 V nessas linhas com a Hosyond alimentada. Usar conversor lógico bidirecional I2C.

## TFT_eSPI — configuração crítica

- `ST7796_DRIVER`
- MOSI 11 / SCLK 12 / MISO 13 / CS 10 / DC 9 / RST 8
- SPI atual validado: 5 MHz
- no ESP32-S3, `TFT_eSPI_ESP32_S3.h`: `SPI_PORT 2`

Não desfazer a correção `SPI_PORT 2`. O problema histórico de chuvisco também foi causado por perda de GND comum; sempre conferir GND antes de culpar SPI/software.

## Versões

### `checkpoints/fitid_firmware_v2_local_validado/`
Fallback offline validado historicamente. Na distribuição pública, os dois UIDs locais foram substituídos por valores fictícios; ajuste para as suas tags antes de testar. A cópia privada original permanece intacta.

### `checkpoints/fitid_firmware_v3_api_validado/`
Checkpoint da **V3 fisicamente validada em 28/10/2026**. Fechou o ciclo RFID -> API -> MySQL -> séries -> heartbeat -> finalização -> histórico -> aparelho livre.

### `fitid_firmware_v3_api/`
Fonte V3 integrada. Requer `config.h` local criado a partir de `config.example.h`.

Dependências:
- MFRC522 1.4.12;
- TFT_eSPI;
- ArduinoJson 7.x.

### `diagnostics/wifi_api_smoke_test/`
Teste mínimo ESP32 -> Wi-Fi -> `/diagnostico`.

### `diagnostics/gif_http_tft_test/`
**Primeiro teste da nova função de GIF.** Baixa um GIF do backend local, grava em LittleFS e reproduz na Hosyond sem criar sessão RFID.

### `fitid_firmware_v4_gif/`
**Versão V4 fisicamente validada em 28/10/2026, preservada como referência da feira.** Acrescenta:
- endpoint de GIF retornado pela API;
- cache local LittleFS por exercício;
- AnimatedGIF;
- redução proporcional para a área da Hosyond;
- playback não bloqueante, um frame por passagem do `loop()`;
- fallback automático para a interface textual V3.

Dependência adicional:
- AnimatedGIF 2.x (API atual verificada com 2.2.3).

**A V4 já foi compilada, enviada e validada fisicamente na integração completa, segundo os registros da equipe.** O diretório `checkpoints/fitid_firmware_v4_gif_validado_2026-10-28/` preserva a cópia validada. Repetir testes somente se hardware, firmware, configuração local ou API mudarem. Não há alteração da V4 nesta entrega de PW3/PAM2.

## Configuração local

Para V3/V4:

1. copie `config.example.h` para `config.h`;
2. preencha SSID, senha e IPv4 do backend;
3. não publique `config.h`.

Consulte `docs/GIF_HOSYOND.md` e `docs/CHECKPOINT_CANONICO_2026-10-28.md`.
