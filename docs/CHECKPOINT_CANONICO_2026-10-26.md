> Cópia de distribuição: identificadores RFID físicos foram substituídos por valores fictícios.

# FITID - Checkpoint canônico 2026-10-26

## Estado geral

Este checkpoint substitui, para desenvolvimento futuro, o estado físico descrito em 23/10/2026.

## Hardware validado

- ESP32-S3 N16R8: validada.
- RC522: validado com leituras reais.
- Hosyond 3,5" ST7796U: validada e exibindo interface gráfica.
- fonte externa Hosyond: aproximadamente 5,1 V.
- GND comum: crítico; montagem atual validada em aproximadamente 0,05-0,12 ohm.
- duas protoboards: ESP32 montada entre ambas para acesso às duas fileiras de GPIO.

## SPI final validado

- MOSI GPIO11;
- SCK GPIO12;
- MISO GPIO13;
- LCD CS GPIO10;
- RC522 SS GPIO4;
- RC522 RST GPIO5;
- LCD RST GPIO8;
- LCD DC GPIO9.

LCD e RC522 funcionaram simultaneamente no barramento.

## RFID

- cartão: `AA:00:00:01`;
- tag: `AA:00:00:02`;
- tag escolhida como RFID oficial do Bruce para a integração backend.

## Firmware validado

A V2 offline foi testada integralmente:

- identificação Bruce;
- Treino A local;
- múltiplos exercícios;
- múltiplas séries;
- descanso com `millis()`;
- modo demonstração em 10 s;
- conclusão do treino.

Checkpoint preservado em `firmware/checkpoints/fitid_firmware_v2_local_validado/`.

## Backend atual

O fluxo canônico do dispositivo é:

`GET /dispositivo/:codigo/:aparelhoId/:rfid`

A resposta cria uma sessão e retorna `sessao_token`. A sessão deve receber heartbeat em:

`POST /sessoes/:token/heartbeat`

A conclusão correta é:

`POST /sessoes/:token/finalizar`

O antigo `POST /historico` não deve ser usado pelo firmware.

## Alterações preparadas para V3

- normalização de UID RFID no backend;
- RFID seed do Bruce atualizado para `AA:00:00:02`;
- descanso configurável por exercício (`descanso_segundos`, default 45);
- próximo exercício/grupo retornado pela API;
- endereço LAN do backend exibido no console;
- firmware V3 com Wi-Fi, API, heartbeat e finalização;
- token de sessão persistido para permitir cancelamento após reset inesperado.

## Touch

FT6336U ainda pendente. SDA/SCL externos da Hosyond mediram 5 V; usar conversor lógico bidirecional I2C antes de conectar novamente GPIO6/GPIO7.
