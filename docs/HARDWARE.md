> Cópia de distribuição: identificadores RFID físicos foram substituídos por valores fictícios.

# Hardware do FITID

## Estado validado - 26/10/2026

O protótipo físico principal já funciona com ESP32-S3, display Hosyond ST7796U e RC522 simultaneamente.

### ESP32-S3

Placa: ESP32-S3 N16R8, revisão física YD-ESP32-23 / 2022-V1.3.

Validações realizadas:

- ESP32-S3 detectado corretamente;
- 2 núcleos / 240 MHz;
- 16 MB de Flash;
- 8 MB de PSRAM;
- teste de estresse de aproximadamente 7,81 MB da PSRAM aprovado;
- Wi-Fi validado;
- USB Serial aprovada;
- USB nativa/JTAG aprovada;
- headers soldados;
- montagem atual em duas protoboards para dar acesso físico às duas fileiras de GPIO.

## GND comum - regra crítica

O display apresentou apenas backlight/chuvisco quando o GND da ESP32 deixou de estar realmente comum ao GND da fonte/Hosyond. Na falha foram medidos aproximadamente 1,5 kOhm entre os terras. Após trocar o jumper/ponto de GND, a resistência voltou a aproximadamente 0,05-0,12 ohm e a tela passou a funcionar imediatamente.

Antes de investigar SPI/software em uma futura falha, confirmar novamente:

- ESP32 GND <-> fonte negativa: próximo de 0 ohm;
- ESP32 GND <-> Hosyond GND: próximo de 0 ohm;
- fonte negativa em relação ao ESP32 GND: 0 V;
- fonte positiva: aproximadamente 5,1 V.

## RFID RC522

Biblioteca: `MFRC522 by GithubCommunity` 1.4.12.

Firmware reportado pelo módulo: `0xB2` (a biblioteca pode classificar como desconhecido, mas leitura foi validada repetidamente).

UIDs físicos validados:

- cartão: `AA:00:00:01`;
- tag escolhida como pulseira oficial do Bruce no backend: `AA:00:00:02`.

Pinagem:

- SDA/SS -> GPIO4;
- RST -> GPIO5;
- MOSI -> GPIO11;
- SCK -> GPIO12;
- MISO -> GPIO13;
- 3.3V -> 3V3;
- GND -> GND comum;
- IRQ -> sem ligação.

## Display Hosyond 3,5" ST7796U

Display: 320x480, SPI, touch FT6336U.

Pinagem LCD:

- LCD_CS -> GPIO10;
- LCD_RST -> GPIO8;
- LCD_RS/DC -> GPIO9;
- SDI(MOSI) -> GPIO11;
- SCK -> GPIO12;
- SDO(MISO) -> GPIO13;
- VCC -> fonte externa 5 V;
- GND -> GND comum;
- LED -> vazio.

Configuração TFT_eSPI validada:

- `ST7796_DRIVER`;
- `SPI_PORT 2` no ESP32-S3;
- frequência SPI atual: 5 MHz;
- inicialização ST7796 específica do pacote MSP3525/MSP3526.

O LCD e o RC522 operam simultaneamente no mesmo barramento SPI, com CS independentes.

## Touch FT6336U

Pinos reservados:

- CTP_SDA -> GPIO6;
- CTP_SCL -> GPIO7;
- CTP_RST -> GPIO15;
- CTP_INT -> GPIO16.

O scanner I2C direto não encontrou `0x38` porque SDA/SCL no lado externo da Hosyond mediram 5 V em repouso. Para proteger o ESP32-S3, SDA e SCL devem passar por conversor lógico bidirecional 3,3 V <-> 5 V compatível com I2C (BSS138/equivalente). O módulo já foi comprado e será integrado depois da V3 de API.

## Protótipo funcional já validado

Fluxo offline demonstrado com sucesso:

1. tela `Aproxime sua pulseira`;
2. leitura de cartão/tag no RC522;
3. identificação do Bruce;
4. exibição de exercício, série e repetições;
5. confirmação de fim de série pelo RFID;
6. descanso regressivo;
7. progressão de séries;
8. progressão local entre exercícios;
9. conclusão do treino.

A próxima etapa oficial é substituir os dados locais pela API real do FITID.

## Validação V3 real — 28/10/2026

A integração completa foi validada fisicamente:

- ESP32 IP na rede Wi-Fi;
- backend acessível pela LAN;
- UID `AA:00:00:02` lido pelo RC522;
- Bruce identificado pelo MySQL;
- Supino reto 4x10 retornado pela API;
- heartbeat HTTP 200;
- quatro séries concluídas;
- sessão finalizada HTTP 200;
- histórico persistido;
- Supino 01 liberado novamente.

O checkpoint correspondente fica em `firmware/checkpoints/fitid_firmware_v3_api_validado/`.

## GIF animado — candidato V4

A nova implementação mantém a V3 preservada e usa `LittleFS + AnimatedGIF`. O backend entrega o GIF pela LAN e mantém cache local da URL externa. O primeiro teste deve ser o diagnóstico isolado `gif_http_tft_test`; depois a V4 completa.

O touch continua independente desta etapa e permanece desconectado até o level shifter estar soldado.
