#pragma once

// Copie este arquivo para config.h e preencha os dados locais.
// NUNCA publique config.h no GitHub.

#define WIFI_SSID "NOME_DA_REDE_WIFI"
#define WIFI_PASSWORD "SENHA_DA_REDE_WIFI"

// IPv4 do computador que executa o backend FITID na MESMA rede da ESP32.
// Exemplo: http://192.168.1.100:3000
#define API_BASE_URL "http://192.168.1.100:3000"

// Seed/demonstração atual do FITID.
#define ACADEMIA_CODIGO "fitcenter"
#define APARELHO_ID 1

// Para apresentação, o descanso pode ser encurtado sem alterar o banco.
#define MODO_DEMONSTRACAO true
#define DESCANSO_DEMO_SEGUNDOS 10

// Heartbeat mantém a sessão ativa no backend.
#define HEARTBEAT_INTERVALO_MS 20000UL
