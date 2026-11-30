# GIF animado no protótipo FITID

## Arquitetura escolhida

O banco continua armazenando a URL do GIF no cadastro do exercício. A ESP32 **não acessa diretamente HTTPS de terceiros**.

Fluxo:

```text
MySQL (URL do GIF)
  -> backend Node.js
  -> cache local backend/cache/gifs
  -> GET /midia/exercicios/:id/gif pela LAN
  -> ESP32-S3 / LittleFS
  -> AnimatedGIF
  -> TFT_eSPI / Hosyond ST7796U
```

### Por que este caminho

- reutiliza a conexão LAN com o backend que já foi validada fisicamente;
- reduz complexidade TLS/certificados na ESP32;
- o backend pode reaproveitar o arquivo em cache mesmo se o site externo ficar temporariamente indisponível;
- a ESP32 também guarda o GIF em LittleFS e só baixa novamente quando `gif_cache_key` muda;
- falha do GIF nunca deve impedir a sessão: a interface textual V3 é o fallback.

## Backend

Nova rota pública de mídia:

`GET /midia/exercicios/:id/gif`

O serviço:

- aceita GIF local em `/media/...` ou URL pública `http/https`;
- arquivos locais podem ser colocados em `backend/public/media/` e cadastrados como `/media/nome.gif`;
- valida assinatura `GIF87a`/`GIF89a`;
- limita o tamanho (3 MB por padrão);
- bloqueia destinos locais/privados;
- usa cache em disco;
- pode servir cache antigo válido se a origem externa estiver indisponível.

Variáveis opcionais no `backend/.env`:

```env
GIF_MAX_BYTES=3145728
GIF_CACHE_TTL_HOURS=168
GIF_FETCH_TIMEOUT_MS=12000
```

Para pré-aquecer o cache dos exercícios cadastrados:

```bash
cd backend
npm run cache:gifs
```


### Teste rápido pela Web

Na Biblioteca de exercícios, registros com mídia agora exibem **Testar GIF**. O botão abre o endpoint local do backend. Use isso para validar URL/cache antes de envolver a ESP32.

## Firmware

### Primeiro teste obrigatório

Antes da V4 completa, usar:

`firmware/diagnostics/gif_http_tft_test/`

1. copiar `config.example.h` para `config.h`;
2. informar Wi-Fi e `API_BASE_URL`;
3. manter backend + MySQL ligados;
4. instalar `AnimatedGIF` no Library Manager;
5. carregar o diagnóstico;
6. confirmar no Serial HTTP 200 e canvas do GIF;
7. confirmar animação na Hosyond.

O teste não cria sessão RFID e não altera histórico/aparelho.

### V4 candidata

`firmware/fitid_firmware_v4_gif/`

Dependências adicionais:

- AnimatedGIF 2.x (testado conceitualmente contra API 2.2.3);
- LittleFS (incluído no core ESP32).

A reprodução é cooperativa por quadro: o firmware decodifica no máximo um frame por passagem do `loop()`. Entre frames, o programa volta a processar heartbeat, leitura RFID e máquina de estados; cada quadro ainda exige tempo síncrono de decodificação/desenho.

O RC522 e a Hosyond continuam compartilhando SPI; o código mantém `RFID_SS` alto durante desenho do GIF e não trava o CS da TFT durante toda a animação.

## Limites recomendados

- manter GIFs curtos e leves;
- preferir animações de demonstração do movimento, sem alta resolução desnecessária;
- limite lógico padrão: 3 MB, mas o arquivo também precisa caber no espaço livre real do LittleFS;
- o diagnóstico e a V4 imprimem no Serial os bytes livres/total do LittleFS antes do download;
- se não couber, prefira um GIF menor ou escolha conscientemente em `Tools > Partition Scheme` uma partição com filesystem suficiente; não altere o esquema às cegas;
- a V4 reduz proporcionalmente o GIF para a área reservada da tela;
- se a animação ficar lenta em SPI 5 MHz, otimizar o arquivo antes de aumentar a frequência do barramento já validado.

## Conteúdo de mídia

Para a entrega final, prefira GIFs próprios, licenciados ou produzidos pela equipe. O projeto guarda apenas a referência/caminho da mídia; não é necessário redistribuir arquivos de terceiros dentro do repositório. Para máxima confiabilidade na apresentação, uma mídia autorizada pode ser colocada em `backend/public/media/` e cadastrada como `/media/nome.gif`.

## Regra de segurança

Não substituir a V3 validada pela V4 até passar por:

1. diagnóstico isolado GIF;
2. V4 compilando no Arduino IDE;
3. GIF + RC522 no mesmo SPI;
4. sessão real completa com heartbeat;
5. finalização/histórico/aparelho livre novamente.
