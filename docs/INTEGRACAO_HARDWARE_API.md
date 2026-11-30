> Cópia de distribuição: identificadores RFID físicos foram substituídos por valores fictícios.

# Integração Hardware <-> API do FITID

Este é o procedimento oficial para validar a V3.

## 1. Banco existente

Se você já usa o banco FITID atual, execute somente:

`database/migrations/2026-10-26_hardware_integracao.sql`

A migração:

- adiciona `descanso_segundos` quando necessário;
- troca apenas o RFID fictício `123456` do Bruce pela tag física `AA:00:00:02`;
- não sobrescreve um RFID que já tenha sido personalizado.

Se criar o banco do zero, basta importar o `database/fitid.sql` atualizado.

## 2. Backend na rede local

No `backend/.env`, mantenha:

```env
HOST=0.0.0.0
PORT=3000
```

Inicie o backend normalmente.

O console passa a mostrar, além de localhost, algo como:

```text
[FITID] Rede local (Wi-Fi): http://192.168.0.25:3000
```

Esse é o endereço que a ESP32 deve usar.

Também existe:

`scripts/windows/MOSTRAR_IP_LAN.bat`

para listar os IPv4 do computador.

## 3. Firewall do Windows

Se a ESP32 conecta ao Wi-Fi mas não alcança o backend, confira se o Windows Firewall permitiu o Node.js em redes privadas. Não desative o firewall inteiro; permita o aplicativo/porta apenas na rede privada usada pelo protótipo.

## 4. Smoke test

Abra:

`firmware/diagnostics/wifi_api_smoke_test/wifi_api_smoke_test.ino`

Preencha:

- SSID;
- senha;
- `API_BASE_URL_TESTE` com o IPv4 LAN do computador.

Resultado esperado no Serial:

```text
Wi-Fi OK. IP da ESP32: ...
HTTP: 200
Resposta:
{"sucesso":true,...}
```

Não avance para a V3 enquanto esse teste não responder HTTP 200.

## 5. Firmware V3

Abra:

`firmware/fitid_firmware_v3_api/`

Copie/edite `config.h` a partir de `config.example.h`.

Seed atual:

- academia: `fitcenter`;
- aparelho: `1` (`Supino 01`);
- tag Bruce: `AA:00:00:02`;
- exercício compatível: `Supino reto`;
- plano: `Treino A - Peito e Costas`.

Instale `ArduinoJson 7.x` pelo Library Manager além das bibliotecas já usadas no protótipo.

## 6. Fluxo esperado

```text
Aproxime sua pulseira
        |
        v
AA:00:00:02
        |
        v
GET /dispositivo/fitcenter/1/33%3A77%3AB3%3A2C
        |
        v
sessão criada / Supino 01 ocupado
        |
        v
Bruce + Supino reto + 4x10
        |
        v
séries + descanso
        |
        v
POST /sessoes/:token/finalizar
        |
        +--> histórico registrado
        +--> Supino 01 livre
        +--> próximo exercício exibido (Remada baixa no seed atual)
```

## 7. Reset inesperado

A V3 grava o `sessao_token` em `Preferences` (NVS). Se a ESP32 reiniciar durante uma sessão, no próximo boot tenta cancelar a sessão pendente no backend antes de liberar o aparelho para nova leitura.

## 8. Modo demonstração

Em `config.h`:

```cpp
#define MODO_DEMONSTRACAO true
#define DESCANSO_DEMO_SEGUNDOS 10
```

Isso reduz somente o timer exibido no hardware. O cadastro real continua armazenando, por exemplo, 45 segundos.

Para comportamento real:

```cpp
#define MODO_DEMONSTRACAO false
```

## 9. Resultado físico — 28/10/2026

O procedimento acima foi executado com sucesso no hardware real. A V3 fechou o ciclo completo, incluindo heartbeat, finalização, histórico e retorno do Supino 01 a `livre`.

O checkpoint validado foi preservado em:

`firmware/checkpoints/fitid_firmware_v3_api_validado/`

## 10. Extensão GIF — V4 candidata

O endpoint `/dispositivo/...` agora pode retornar também:

```json
{
  "exercicio_id": 1,
  "gif_disponivel": true,
  "gif_endpoint": "/midia/exercicios/1/gif",
  "gif_cache_key": "..."
}
```

A ESP32 usa `gif_endpoint` no mesmo backend LAN. O backend resolve a URL externa do cadastro, valida o GIF e mantém cache. Consulte `docs/GIF_HOSYOND.md`.

A ordem de validação é obrigatoriamente:

1. V3 checkpoint continua intacta;
2. `diagnostics/gif_http_tft_test`;
3. V4 GIF;
4. sessão física completa novamente;
5. touch somente depois.
