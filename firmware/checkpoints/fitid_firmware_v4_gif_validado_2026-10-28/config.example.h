#pragma once

// Copie para config.h e preencha somente no computador de desenvolvimento.
// config.h deve permanecer fora do Git/GitHub.
#define WIFI_SSID "NOME_DA_REDE_WIFI"
#define WIFI_PASSWORD "SENHA_DA_REDE_WIFI"
#define API_BASE_URL "http://192.168.1.100:3000"
#define ACADEMIA_CODIGO "fitcenter"
#define APARELHO_ID 1

#define MODO_DEMONSTRACAO true
#define DESCANSO_DEMO_SEGUNDOS 10
#define HEARTBEAT_INTERVALO_MS 20000UL

// GIF animado. O backend entrega/cacheia o arquivo pela rede local.
#define GIF_ANIMADO_ATIVO true
#define GIF_MAX_BYTES 3145728UL
#define GIF_DOWNLOAD_TIMEOUT_MS 12000UL
#define GIF_FRAME_MIN_DELAY_MS 35UL

// Área reservada no modo landscape 480x320.
#define GIF_AREA_X 18
#define GIF_AREA_Y 105
#define GIF_AREA_W 270
#define GIF_AREA_H 175
