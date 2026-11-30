> Cópia de distribuição: identificadores RFID físicos foram substituídos por valores fictícios.

# Validação do baseline oficial

Data da última consolidação: 26/10/2026.

## Origem

Esta versão parte do baseline oficial de 07/10/2026 e incorpora o estado real do protótipo físico validado entre 23/10 e 26/10/2026, além da preparação da integração Wi-Fi/API.

## Validações de software executadas nesta consolidação

- `node --check backend/server.js`: aprovado;
- sintaxe/transpilação dos arquivos TypeScript alterados (`Treinos.tsx`, `AparelhoTela.tsx`, `types/index.ts`, `schemas/index.ts`): aprovada;
- estrutura/braces do firmware V3: conferida;
- `.gitignore` atualizado para impedir commit de `firmware/**/config.h` com SSID/senha/IP local;
- migração MySQL criada para instalações existentes;
- seed MySQL atualizado para a tag real do Bruce;
- backend preparado para escutar explicitamente em `0.0.0.0` e exibir IPv4 LAN no console.

## Validações físicas já realizadas pelo grupo

- ESP32-S3 N16R8: Flash, PSRAM, USB e Wi-Fi validados;
- RC522: cartão `AA:00:00:01` e tag `AA:00:00:02` lidos repetidamente;
- Hosyond ST7796U: cores e interface FITID exibidas corretamente;
- LCD + RC522 simultâneos no SPI compartilhado: aprovados;
- firmware V1: aluno -> exercício -> séries -> descanso aprovado;
- firmware V2 local: múltiplos exercícios, séries, descanso e conclusão do treino aprovado;
- modo demonstração em 10 segundos: aprovado.

## Falha crítica já diagnosticada

A tela apagada/chuvisco RGB foi causada por perda do GND comum entre ESP32 e fonte/Hosyond. A montagem atual voltou a funcionar ao restabelecer resistência próxima de 0 ohm entre os terras. Esse teste deve ser repetido antes de suspeitar de software em falhas futuras.

## V3 API

`firmware/fitid_firmware_v3_api` está **preparado para teste**, não marcado ainda como validado fisicamente.

A ordem correta de validação é:

1. executar a migração do banco existente;
2. iniciar backend;
3. confirmar IPv4 LAN exibido pelo backend;
4. executar `wifi_api_smoke_test` e obter HTTP 200 em `/diagnostico`;
5. configurar `config.h`;
6. carregar V3;
7. aproximar a tag `AA:00:00:02`;
8. validar sessão, heartbeat, finalização, histórico e liberação do aparelho.

## Build completo Web/Mobile

Este ZIP não contém `node_modules`. A auditoria atual validou sintaxe dos arquivos Web modificados, mas o build completo deve ser repetido no Windows do projeto após `scripts/windows/PREPARAR_FITID.bat`, usando `scripts/windows/VERIFICAR_FITID.bat`.
