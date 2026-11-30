#include <SPI.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <Preferences.h>
#include <ArduinoJson.h>
#include <LittleFS.h>
#include <TFT_eSPI.h>
#include <MFRC522.h>
#include <AnimatedGIF.h>

#include "config.h"

using fs::File;

// ======================================================
// FITID - FIRMWARE V4 GIF (CANDIDATO)
// ESP32-S3 + Hosyond ST7796U + RC522 + Wi-Fi + Backend + GIF
// ======================================================

// -------------------------
// PINOS
// -------------------------

#define RFID_SS   4
#define RFID_RST  5

#define LCD_CS   10

#define SPI_MOSI 11
#define SPI_SCK  12
#define SPI_MISO 13

// -------------------------
// OBJETOS
// -------------------------

TFT_eSPI tft = TFT_eSPI();
MFRC522 rfid(RFID_SS, RFID_RST);
Preferences preferences;
AnimatedGIF gif;
File gifArquivo;

// -------------------------
// ESTADOS
// -------------------------

enum EstadoSistema {
  SEM_REDE,
  AGUARDANDO_RFID,
  ALUNO_IDENTIFICADO,
  EXECUTANDO_EXERCICIO,
  EM_DESCANSO,
  EXERCICIO_FINALIZADO,
  ERRO_TEMPORARIO,
  ERRO_FINALIZACAO
};

EstadoSistema estado = SEM_REDE;

// -------------------------
// SESSAO RECEBIDA DA API
// -------------------------

struct SessaoApi {
  bool ativa = false;
  String token;
  String rfid;
  String nome;
  String academiaNome;
  String aparelhoNome;
  String grupoNome;
  String planoNome;
  String exercicio;
  int exercicioId = 0;
  String gifEndpoint;
  String gifCacheKey;
  String repeticoes;
  String proximoExercicio;
  String proximoGrupo;
  int series = 0;
  int descansoSegundos = 45;
};

SessaoApi sessao;

uint8_t serieAtual = 1;
unsigned long inicioEstado = 0;
unsigned long inicioDescanso = 0;
unsigned long ultimoHeartbeat = 0;
unsigned long ultimaTentativaWifi = 0;
int ultimoSegundoMostrado = -1;
String mensagemErroAtual;

// -------------------------
// GIF / LITTLEFS
// -------------------------

bool littleFsOk = false;
bool gifAberto = false;
bool gifDisponivelSessao = false;
String gifArquivoLocal;
unsigned long proximoFrameGif = 0;
int gifCanvasW = 0;
int gifCanvasH = 0;
int gifDestinoX = 0;
int gifDestinoY = 0;
int gifDestinoW = 0;
int gifDestinoH = 0;

#ifndef GIF_AREA_X
#define GIF_AREA_X 18
#endif
#ifndef GIF_AREA_Y
#define GIF_AREA_Y 105
#endif
#ifndef GIF_AREA_W
#define GIF_AREA_W 270
#endif
#ifndef GIF_AREA_H
#define GIF_AREA_H 175
#endif
#ifndef GIF_MAX_BYTES
#define GIF_MAX_BYTES 3145728UL
#endif
#ifndef GIF_DOWNLOAD_TIMEOUT_MS
#define GIF_DOWNLOAD_TIMEOUT_MS 12000UL
#endif
#ifndef GIF_FRAME_MIN_DELAY_MS
#define GIF_FRAME_MIN_DELAY_MS 35UL
#endif
#ifndef GIF_ANIMADO_ATIVO
#define GIF_ANIMADO_ATIVO true
#endif

uint16_t linhaGif[GIF_AREA_W];

// ======================================================
// UTILITARIOS
// ======================================================

void mudarEstado(EstadoSistema novoEstado) {
  estado = novoEstado;
  inicioEstado = millis();
}

String urlEncode(const String& valor) {
  const char hex[] = "0123456789ABCDEF";
  String saida;
  for (size_t i = 0; i < valor.length(); i++) {
    unsigned char c = static_cast<unsigned char>(valor[i]);
    if ((c >= 'a' && c <= 'z') ||
        (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') ||
        c == '-' || c == '_' || c == '.' || c == '~') {
      saida += static_cast<char>(c);
    } else {
      saida += '%';
      saida += hex[(c >> 4) & 0x0F];
      saida += hex[c & 0x0F];
    }
  }
  return saida;
}

String valorRepeticoes(JsonVariantConst valor) {
  if (valor.is<const char*>()) {
    return String(valor.as<const char*>());
  }
  if (valor.is<int>()) {
    return String(valor.as<int>());
  }
  if (valor.is<long>()) {
    return String(valor.as<long>());
  }
  return "-";
}

String mensagemJson(const String& payload, const String& fallback) {
  JsonDocument doc;
  DeserializationError erro = deserializeJson(doc, payload);
  if (!erro && doc["mensagem"].is<const char*>()) {
    return String(doc["mensagem"].as<const char*>());
  }
  return fallback;
}

uint16_t descansoAtual() {
  if (MODO_DEMONSTRACAO) {
    return DESCANSO_DEMO_SEGUNDOS;
  }
  return sessao.descansoSegundos >= 0 ? sessao.descansoSegundos : 45;
}

// ======================================================
// GIF - ARQUIVO / DOWNLOAD / DESENHO NA HOSYOND
// ======================================================

String chavePreferenciaGif(int exercicioId) {
  // Preferences/NVS limita chaves a 15 caracteres.
  return String("gk") + String(exercicioId);
}

String caminhoGifLocal(int exercicioId) {
  return String("/ex_") + String(exercicioId) + ".gif";
}

bool arquivoEhGif(const String& caminho) {
  File f = LittleFS.open(caminho, "r");
  if (!f || f.size() < 6) {
    if (f) f.close();
    return false;
  }
  char cabecalho[7] = {0};
  f.readBytes(cabecalho, 6);
  f.close();
  return strcmp(cabecalho, "GIF87a") == 0 || strcmp(cabecalho, "GIF89a") == 0;
}

bool baixarGifParaLittleFS(const String& endpoint, const String& destino) {
  if (!littleFsOk || endpoint.length() == 0 || WiFi.status() != WL_CONNECTED) return false;

  String url = endpoint.startsWith("http://") || endpoint.startsWith("https://")
    ? endpoint
    : String(API_BASE_URL) + endpoint;

  Serial.print("Baixando GIF: ");
  Serial.println(url);

  WiFiClient client;
  HTTPClient http;
  http.setTimeout(GIF_DOWNLOAD_TIMEOUT_MS);
  if (!http.begin(client, url)) {
    Serial.println("Falha ao iniciar download do GIF.");
    return false;
  }

  int codigo = http.GET();
  if (codigo != HTTP_CODE_OK) {
    Serial.print("GIF HTTP: ");
    Serial.println(codigo);
    http.end();
    return false;
  }

  int tamanhoInformado = http.getSize();
  if (tamanhoInformado > 0 && (unsigned long)tamanhoInformado > GIF_MAX_BYTES) {
    Serial.println("GIF excede o limite configurado.");
    http.end();
    return false;
  }

  const size_t totalFs = LittleFS.totalBytes();
  const size_t usadoFs = LittleFS.usedBytes();
  const size_t livreFs = totalFs > usadoFs ? totalFs - usadoFs : 0;
  Serial.printf("LittleFS: %u livres de %u bytes\n", (unsigned)livreFs, (unsigned)totalFs);
  if (tamanhoInformado > 0 && (size_t)tamanhoInformado > livreFs) {
    Serial.println("GIF nao cabe no espaco livre do LittleFS/Partition Scheme atual.");
    http.end();
    return false;
  }

  const String temporario = destino + ".tmp";
  LittleFS.remove(temporario);
  File out = LittleFS.open(temporario, "w");
  if (!out) {
    http.end();
    return false;
  }

  WiFiClient* stream = http.getStreamPtr();
  uint8_t buffer[1024];
  size_t total = 0;
  unsigned long ultimoDado = millis();
  int restante = tamanhoInformado;
  bool falhou = false;

  while (http.connected() && (restante > 0 || restante == -1)) {
    size_t disponivel = stream->available();
    if (disponivel > 0) {
      size_t pedido = min(disponivel, sizeof(buffer));
      int lidos = stream->readBytes(buffer, pedido);
      if (lidos <= 0) {
        falhou = true;
        break;
      }
      total += (size_t)lidos;
      if (total > GIF_MAX_BYTES || total > livreFs || out.write(buffer, lidos) != (size_t)lidos) {
        falhou = true;
        break;
      }
      if (restante > 0) restante -= lidos;
      ultimoDado = millis();
    } else {
      if (restante == 0) break;
      if (millis() - ultimoDado > GIF_DOWNLOAD_TIMEOUT_MS) {
        falhou = true;
        break;
      }
      delay(1);
      yield();
    }
  }

  out.close();
  http.end();

  if (falhou || total < 6 || (tamanhoInformado > 0 && total != (size_t)tamanhoInformado)) {
    LittleFS.remove(temporario);
    Serial.println("Download do GIF incompleto.");
    return false;
  }

  if (!arquivoEhGif(temporario)) {
    LittleFS.remove(temporario);
    Serial.println("Arquivo recebido nao possui cabecalho GIF valido.");
    return false;
  }

  LittleFS.remove(destino);
  if (!LittleFS.rename(temporario, destino)) {
    LittleFS.remove(temporario);
    return false;
  }

  Serial.print("GIF armazenado em LittleFS: ");
  Serial.print(destino);
  Serial.print(" (");
  Serial.print(total);
  Serial.println(" bytes)");
  return true;
}

void* gifOpenFile(const char* nome, int32_t* tamanho) {
  gifArquivo = LittleFS.open(nome, "r");
  if (!gifArquivo) return nullptr;
  *tamanho = (int32_t)gifArquivo.size();
  return (void*)&gifArquivo;
}

void gifCloseFile(void* handle) {
  File* f = static_cast<File*>(handle);
  if (f && *f) f->close();
}

int32_t gifReadFile(GIFFILE* pFile, uint8_t* buffer, int32_t len) {
  File* f = static_cast<File*>(pFile->fHandle);
  if (!f || !(*f) || len <= 0) return 0;
  int32_t restante = pFile->iSize - pFile->iPos;
  if (len > restante) len = restante;
  int32_t lidos = (int32_t)f->read(buffer, len);
  pFile->iPos += lidos;
  return lidos;
}

int32_t gifSeekFile(GIFFILE* pFile, int32_t posicao) {
  File* f = static_cast<File*>(pFile->fHandle);
  if (!f || !(*f)) return 0;
  if (!f->seek((uint32_t)posicao)) return 0;
  pFile->iPos = posicao;
  return posicao;
}

void gifDraw(GIFDRAW* pDraw) {
  if (gifCanvasW <= 0 || gifCanvasH <= 0 || gifDestinoW <= 0 || gifDestinoH <= 0) return;

  const int srcY = pDraw->iY + pDraw->y;
  int dy0 = gifDestinoY + (srcY * gifDestinoH) / gifCanvasH;
  int dy1 = gifDestinoY + ((srcY + 1) * gifDestinoH) / gifCanvasH;
  if (dy1 <= dy0 || dy0 >= GIF_AREA_Y + GIF_AREA_H || dy1 <= GIF_AREA_Y) return;

  int dx0 = gifDestinoX + (pDraw->iX * gifDestinoW) / gifCanvasW;
  int dx1 = gifDestinoX + ((pDraw->iX + pDraw->iWidth) * gifDestinoW) / gifCanvasW;
  dx0 = max(dx0, gifDestinoX);
  dx1 = min(dx1, gifDestinoX + gifDestinoW);
  if (dx1 <= dx0) return;

  const bool restaurarFundo = pDraw->ucDisposalMethod == 2;
  const bool temTransparencia = pDraw->ucHasTransparency && !restaurarFundo;
  const uint8_t transparente = pDraw->ucTransparent;

  for (int dy = max(dy0, GIF_AREA_Y); dy < min(dy1, GIF_AREA_Y + GIF_AREA_H); dy++) {
    int runInicio = -1;
    int runTamanho = 0;

    for (int dx = dx0; dx < dx1; dx++) {
      int srcXAbs = ((dx - gifDestinoX) * gifCanvasW) / gifDestinoW;
      int srcX = srcXAbs - pDraw->iX;
      srcX = constrain(srcX, 0, pDraw->iWidth - 1);
      uint8_t indice = pDraw->pPixels[srcX];

      bool transparenteAqui = temTransparencia && indice == transparente;
      if (restaurarFundo && indice == transparente) indice = pDraw->ucBackground;

      if (transparenteAqui) {
        if (runTamanho > 0) {
          digitalWrite(RFID_SS, HIGH);
          tft.startWrite();
          tft.pushImage(runInicio, dy, runTamanho, 1, linhaGif);
          tft.endWrite();
          runInicio = -1;
          runTamanho = 0;
        }
        continue;
      }

      if (runInicio < 0) runInicio = dx;
      if (runTamanho < GIF_AREA_W) linhaGif[runTamanho++] = pDraw->pPalette[indice];
    }

    if (runTamanho > 0) {
      digitalWrite(RFID_SS, HIGH);
      tft.startWrite();
      tft.pushImage(runInicio, dy, runTamanho, 1, linhaGif);
      tft.endWrite();
    }
  }
}

void fecharGif() {
  if (gifAberto) {
    gif.close();
    gifAberto = false;
  }
  if (gifArquivo) gifArquivo.close();
  proximoFrameGif = 0;
}

bool prepararArquivoGifSessao() {
  fecharGif();
  gifDisponivelSessao = false;
  gifArquivoLocal = "";

  if (!GIF_ANIMADO_ATIVO || !littleFsOk || sessao.exercicioId <= 0 || sessao.gifEndpoint.length() == 0) return false;

  String destino = caminhoGifLocal(sessao.exercicioId);
  String chave = chavePreferenciaGif(sessao.exercicioId);
  String chaveSalva = preferences.getString(chave.c_str(), "");
  bool cacheValido = LittleFS.exists(destino) && arquivoEhGif(destino) &&
                     sessao.gifCacheKey.length() > 0 && chaveSalva == sessao.gifCacheKey;

  if (!cacheValido) {
    if (!baixarGifParaLittleFS(sessao.gifEndpoint, destino)) {
      Serial.println("GIF indisponivel; sessao continuara com interface textual.");
      return false;
    }
    if (sessao.gifCacheKey.length() > 0) preferences.putString(chave.c_str(), sessao.gifCacheKey);
  } else {
    Serial.println("GIF reutilizado do cache LittleFS.");
  }

  gifArquivoLocal = destino;
  gifDisponivelSessao = true;
  return true;
}

bool abrirGifSessao() {
  fecharGif();
  if (!gifDisponivelSessao || gifArquivoLocal.length() == 0) return false;

  if (!gif.open(gifArquivoLocal.c_str(), gifOpenFile, gifCloseFile, gifReadFile, gifSeekFile, gifDraw)) {
    Serial.print("AnimatedGIF nao abriu o arquivo. Erro: ");
    Serial.println(gif.getLastError());
    return false;
  }

  gifCanvasW = gif.getCanvasWidth();
  gifCanvasH = gif.getCanvasHeight();
  if (gifCanvasW <= 0 || gifCanvasH <= 0) {
    gif.close();
    return false;
  }

  // Ajuste proporcional dentro da area reservada. Nao aumenta GIF pequeno.
  gifDestinoW = min(gifCanvasW, (int)GIF_AREA_W);
  gifDestinoH = (gifCanvasH * gifDestinoW) / gifCanvasW;
  if (gifDestinoH > GIF_AREA_H) {
    gifDestinoH = GIF_AREA_H;
    gifDestinoW = (gifCanvasW * gifDestinoH) / gifCanvasH;
  }
  gifDestinoW = max(1, gifDestinoW);
  gifDestinoH = max(1, gifDestinoH);
  gifDestinoX = GIF_AREA_X + (GIF_AREA_W - gifDestinoW) / 2;
  gifDestinoY = GIF_AREA_Y + (GIF_AREA_H - gifDestinoH) / 2;

  gifAberto = true;
  proximoFrameGif = millis();
  Serial.printf("GIF aberto: %dx%d -> %dx%d\n", gifCanvasW, gifCanvasH, gifDestinoW, gifDestinoH);
  return true;
}

void atualizarGifNaoBloqueante(unsigned long agora) {
  if (!gifAberto || agora < proximoFrameGif) return;

  int atraso = 0;
  int resultado = gif.playFrame(false, &atraso);
  if (resultado > 0) {
    unsigned long atrasoSeguro = max((unsigned long)max(atraso, 0), (unsigned long)GIF_FRAME_MIN_DELAY_MS);
    proximoFrameGif = millis() + atrasoSeguro;
    return;
  }

  // Fim da animacao: reinicia sem bloquear o loop principal.
  gif.reset();
  proximoFrameGif = millis() + GIF_FRAME_MIN_DELAY_MS;
}

// ======================================================
// TELAS
// ======================================================

void telaCabecalho() {
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(15, 10);
  tft.print("FITID");
}

void telaConectandoWifi() {
  digitalWrite(RFID_SS, HIGH);
  tft.fillScreen(TFT_BLACK);
  telaCabecalho();
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(95, 120);
  tft.println("Conectando ao Wi-Fi...");
  tft.setTextColor(TFT_DARKGREY, TFT_BLACK);
  tft.setCursor(75, 165);
  tft.println("Backend FITID sera consultado");
}

void telaSemRede() {
  digitalWrite(RFID_SS, HIGH);
  tft.fillScreen(TFT_BLACK);
  telaCabecalho();
  tft.setTextColor(TFT_RED, TFT_BLACK);
  tft.setTextSize(3);
  tft.setCursor(125, 85);
  tft.println("SEM CONEXAO");
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(90, 150);
  tft.println("Verifique Wi-Fi e backend");
  tft.setTextColor(TFT_DARKGREY, TFT_BLACK);
  tft.setCursor(115, 205);
  tft.println("Nova tentativa automatica");
}

void telaAguardando() {
  digitalWrite(RFID_SS, HIGH);
  tft.fillScreen(TFT_BLACK);

  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setTextSize(4);
  tft.setCursor(165, 35);
  tft.println("FITID");

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(105, 130);
  tft.println("Aproxime sua pulseira");

  tft.setTextColor(TFT_DARKGREY, TFT_BLACK);
  tft.setCursor(145, 190);
  tft.println("Estacao livre");

  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setTextSize(1);
  tft.setCursor(15, 300);
  tft.print("Wi-Fi OK | ");
  tft.print(ACADEMIA_CODIGO);
  tft.print(" | aparelho ");
  tft.print(APARELHO_ID);
}

void telaConsultando() {
  digitalWrite(RFID_SS, HIGH);
  tft.fillScreen(TFT_BLACK);
  telaCabecalho();
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(3);
  tft.setCursor(105, 105);
  tft.println("Identificando...");
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(95, 165);
  tft.println("Consultando treino na API");
}

void telaAlunoIdentificado() {
  digitalWrite(RFID_SS, HIGH);
  tft.fillScreen(TFT_BLACK);
  telaCabecalho();

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(145, 85);
  tft.println("Aluno identificado");

  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextSize(4);
  tft.setCursor(30, 130);
  tft.println(sessao.nome);

  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(30, 205);
  tft.println(sessao.planoNome);

  tft.setTextColor(TFT_DARKGREY, TFT_BLACK);
  tft.setCursor(30, 250);
  tft.println(sessao.aparelhoNome);
}

void telaExercicio() {
  fecharGif();
  digitalWrite(RFID_SS, HIGH);
  tft.fillScreen(TFT_BLACK);
  telaCabecalho();

  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(350, 10);
  tft.println(sessao.nome);

  tft.setTextColor(TFT_DARKGREY, TFT_BLACK);
  tft.setTextSize(1);
  tft.setCursor(15, 42);
  tft.print(sessao.aparelhoNome);
  tft.print(" | ");
  tft.println(sessao.grupoNome);

  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(18, 70);
  tft.println(sessao.exercicio);

  if (gifDisponivelSessao) {
    tft.drawRect(GIF_AREA_X - 2, GIF_AREA_Y - 2, GIF_AREA_W + 4, GIF_AREA_H + 4, TFT_DARKGREY);

    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextSize(2);
    tft.setCursor(315, 115);
    tft.print("Serie ");
    tft.print(serieAtual);
    tft.print("/");
    tft.println(sessao.series);

    tft.setCursor(315, 165);
    tft.print("Reps ");
    tft.println(sessao.repeticoes);

    tft.setTextColor(TFT_CYAN, TFT_BLACK);
    tft.setTextSize(1);
    tft.setCursor(310, 220);
    tft.println("Terminou?");
    tft.setCursor(310, 238);
    tft.println("Aproxime a");
    tft.setCursor(310, 254);
    tft.println("pulseira");

    tft.setTextColor(TFT_RED, TFT_BLACK);
    tft.setCursor(310, 292);
    tft.println("OCUPADO");

    if (!abrirGifSessao()) {
      gifDisponivelSessao = false;
      tft.fillRect(GIF_AREA_X - 2, GIF_AREA_Y - 2, GIF_AREA_W + 4, GIF_AREA_H + 4, TFT_BLACK);
      telaExercicio();
      return;
    }
  } else {
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextSize(2);
    tft.setCursor(20, 140);
    tft.print("Serie: ");
    tft.print(serieAtual);
    tft.print(" / ");
    tft.println(sessao.series);

    tft.setCursor(275, 140);
    tft.print("Reps: ");
    tft.println(sessao.repeticoes);

    tft.setTextColor(TFT_CYAN, TFT_BLACK);
    tft.setCursor(55, 205);
    tft.println("Terminou a serie?");
    tft.setCursor(45, 235);
    tft.println("Aproxime sua pulseira");

    tft.setTextColor(TFT_RED, TFT_BLACK);
    tft.setCursor(145, 285);
    tft.println("Estacao ocupada");
  }
}

void telaDescansoBase() {
  digitalWrite(RFID_SS, HIGH);
  tft.fillScreen(TFT_BLACK);
  telaCabecalho();

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(3);
  tft.setCursor(155, 55);
  tft.println("DESCANSO");

  tft.setTextSize(2);
  tft.setCursor(125, 230);
  tft.println("Proxima serie:");
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setCursor(185, 260);
  tft.print(serieAtual + 1);
  tft.print(" / ");
  tft.println(sessao.series);
}

void atualizarTimer(int segundos) {
  tft.fillRect(105, 110, 300, 90, TFT_BLACK);
  char tempo[10];
  snprintf(tempo, sizeof(tempo), "00:%02d", segundos);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setTextSize(6);
  tft.setCursor(125, 125);
  tft.print(tempo);
}

void telaFinalizado() {
  digitalWrite(RFID_SS, HIGH);
  tft.fillScreen(TFT_BLACK);
  telaCabecalho();

  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setTextSize(3);
  tft.setCursor(75, 70);
  tft.println("Exercicio concluido!");

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(30, 135);
  tft.println(sessao.exercicio);

  if (sessao.proximoExercicio.length() > 0) {
    tft.setTextColor(TFT_CYAN, TFT_BLACK);
    tft.setCursor(30, 190);
    tft.println("Proximo exercicio:");
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setCursor(30, 220);
    tft.println(sessao.proximoExercicio);
    if (sessao.proximoGrupo.length() > 0) {
      tft.setTextColor(TFT_DARKGREY, TFT_BLACK);
      tft.setCursor(30, 250);
      tft.print("Procure: ");
      tft.println(sessao.proximoGrupo);
    }
  } else {
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.setCursor(80, 205);
    tft.println("Treino concluido neste plano!");
  }
}

void telaErro(const String& titulo, const String& mensagem) {
  digitalWrite(RFID_SS, HIGH);
  tft.fillScreen(TFT_BLACK);
  telaCabecalho();
  tft.setTextColor(TFT_RED, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(30, 75);
  tft.println(titulo);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(30, 125);

  // Quebra simples em duas linhas para mensagens comuns da API.
  if (mensagem.length() <= 42) {
    tft.println(mensagem);
  } else {
    tft.println(mensagem.substring(0, 42));
    tft.setCursor(30, 155);
    tft.println(mensagem.substring(42, min((int)mensagem.length(), 84)));
  }

  tft.setTextColor(TFT_DARKGREY, TFT_BLACK);
  tft.setCursor(90, 245);
  tft.println("Voltando para a espera...");
}

// ======================================================
// WIFI / HTTP
// ======================================================

bool conectarWiFi(uint32_t timeoutMs = 15000UL) {
  if (WiFi.status() == WL_CONNECTED) {
    return true;
  }

  telaConectandoWifi();

  Serial.println();
  Serial.println("Preparando Wi-Fi...");

  // Cancela completamente qualquer tentativa anterior.
  // Isso evita:
  // "wifi:sta is connecting, cannot set config"
  WiFi.disconnect(true, false);
  delay(300);

  WiFi.mode(WIFI_STA);
  delay(200);

  WiFi.persistent(false);
  WiFi.setAutoReconnect(true);

  Serial.print("Conectando ao Wi-Fi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long inicio = millis();

  while (
    WiFi.status() != WL_CONNECTED &&
    millis() - inicio < timeoutMs
  ) {
    delay(350);
    Serial.print(".");
  }

  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.print("Wi-Fi indisponivel. Status: ");
    Serial.println((int)WiFi.status());

    // Encerra a tentativa antes da proxima.
    WiFi.disconnect(true, false);
    delay(200);

    return false;
  }

  Serial.print("Wi-Fi conectado. IP ESP32: ");
  Serial.println(WiFi.localIP());

  return true;
}

bool httpPostJson(const String& caminho, const String& corpo, int& codigoHttp, String& resposta) {
  if (!conectarWiFi()) {
    codigoHttp = -1;
    resposta = "Wi-Fi indisponivel.";
    return false;
  }

  WiFiClient client;
  HTTPClient http;
  String url = String(API_BASE_URL) + caminho;
  http.setTimeout(6000);

  if (!http.begin(client, url)) {
    codigoHttp = -2;
    resposta = "Falha ao iniciar requisicao HTTP.";
    return false;
  }

  http.addHeader("Content-Type", "application/json");
  codigoHttp = http.POST(corpo);
  resposta = codigoHttp > 0 ? http.getString() : String(http.errorToString(codigoHttp));
  http.end();
  return codigoHttp >= 200 && codigoHttp < 300;
}

bool consultarBackend(const String& uid) {
  if (!conectarWiFi()) {
    mensagemErroAtual = "Wi-Fi indisponivel.";
    return false;
  }

  String caminho = "/dispositivo/" + String(ACADEMIA_CODIGO)
    + "/" + String(APARELHO_ID)
    + "/" + urlEncode(uid);
  String url = String(API_BASE_URL) + caminho;

  Serial.print("GET ");
  Serial.println(url);

  WiFiClient client;
  HTTPClient http;
  http.setTimeout(7000);

  if (!http.begin(client, url)) {
    mensagemErroAtual = "Falha ao iniciar HTTPClient.";
    return false;
  }

  int codigo = http.GET();
  String payload = codigo > 0 ? http.getString() : String(http.errorToString(codigo));
  http.end();

  Serial.print("HTTP dispositivo: ");
  Serial.println(codigo);
  Serial.println(payload);

  if (codigo < 200 || codigo >= 300) {
    mensagemErroAtual = mensagemJson(payload, "Backend recusou a leitura RFID.");
    return false;
  }

  JsonDocument doc;
  DeserializationError erro = deserializeJson(doc, payload);
  if (erro) {
    mensagemErroAtual = "JSON invalido recebido da API.";
    return false;
  }

  sessao.ativa = true;
  sessao.token = String(doc["sessao_token"] | "");
  sessao.rfid = uid;
  sessao.nome = String(doc["nome"] | "Aluno");
  sessao.academiaNome = String(doc["academia_nome"] | "");
  sessao.aparelhoNome = String(doc["aparelho_nome"] | "Aparelho");
  sessao.grupoNome = String(doc["grupo_nome"] | "");
  sessao.planoNome = String(doc["plano_nome"] | "Treino");
  sessao.exercicio = String(doc["exercicio"] | "Exercicio");
  sessao.exercicioId = doc["exercicio_id"] | 0;
  sessao.gifEndpoint = String(doc["gif_endpoint"] | "");
  sessao.gifCacheKey = String(doc["gif_cache_key"] | "");
  sessao.repeticoes = valorRepeticoes(doc["repeticoes"]);
  sessao.series = doc["series"] | 1;
  sessao.descansoSegundos = doc["descanso_segundos"] | 45;
  sessao.proximoExercicio = String(doc["proximo_exercicio"] | "");
  sessao.proximoGrupo = String(doc["proximo_grupo_nome"] | "");

  if (sessao.token.length() == 0) {
    mensagemErroAtual = "API nao retornou sessao_token.";
    sessao.ativa = false;
    return false;
  }

  preferences.putString("token", sessao.token);
  serieAtual = 1;
  ultimoHeartbeat = millis();

  Serial.print("Sessao criada: ");
  Serial.println(sessao.token);
  Serial.print("Aluno: ");
  Serial.println(sessao.nome);
  Serial.print("Exercicio: ");
  Serial.println(sessao.exercicio);
  return true;
}

bool enviarHeartbeat() {
  if (!sessao.ativa || sessao.token.length() == 0) {
    return false;
  }

  int codigo;
  String resposta;
  bool ok = httpPostJson(
    "/sessoes/" + urlEncode(sessao.token) + "/heartbeat",
    "{}",
    codigo,
    resposta
  );

  Serial.print("Heartbeat HTTP: ");
  Serial.println(codigo);
  return ok;
}

bool finalizarSessaoApi(const char* statusFinal) {
  if (!sessao.ativa || sessao.token.length() == 0) {
    return false;
  }

  int codigo;
  String resposta;
  String corpo = String("{\"status\":\"") + statusFinal + "\"}";

  bool ok = httpPostJson(
    "/sessoes/" + urlEncode(sessao.token) + "/finalizar",
    corpo,
    codigo,
    resposta
  );

  Serial.print("Finalizar HTTP: ");
  Serial.println(codigo);
  Serial.println(resposta);

  if (ok || codigo == 404 || codigo == 409) {
    preferences.remove("token");
  }

  return ok;
}

void liberarSessaoPendenteAposReset() {
  String tokenPendente = preferences.getString("token", "");
  if (tokenPendente.length() == 0) {
    return;
  }

  Serial.print("Sessao pendente encontrada apos reset: ");
  Serial.println(tokenPendente);

  int codigo;
  String resposta;
  bool ok = httpPostJson(
    "/sessoes/" + urlEncode(tokenPendente) + "/finalizar",
    "{\"status\":\"cancelado\"}",
    codigo,
    resposta
  );

  Serial.print("Liberacao de sessao pendente HTTP: ");
  Serial.println(codigo);

  if (ok || codigo == 404 || codigo == 409) {
    preferences.remove("token");
  }
}

// ======================================================
// RFID
// ======================================================

String lerUidRfid() {
  digitalWrite(LCD_CS, HIGH);

  if (!rfid.PICC_IsNewCardPresent()) {
    return "";
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return "";
  }

  String uid;
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (i > 0) uid += ':';
    if (rfid.uid.uidByte[i] < 0x10) uid += '0';
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  digitalWrite(RFID_SS, HIGH);

  Serial.print("UID detectado: ");
  Serial.println(uid);
  return uid;
}

// ======================================================
// FLUXO DO EXERCICIO
// ======================================================

void iniciarDescanso() {
  fecharGif();
  Serial.print("Serie ");
  Serial.print(serieAtual);
  Serial.println(" concluida.");

  telaDescansoBase();
  inicioDescanso = millis();
  ultimoSegundoMostrado = -1;
  mudarEstado(EM_DESCANSO);
}

void concluirSerie() {
  if (serieAtual < sessao.series) {
    iniciarDescanso();
    return;
  }

  fecharGif();
  Serial.println("Ultima serie concluida. Finalizando sessao no backend...");
  bool finalizada = finalizarSessaoApi("concluido");

  if (!finalizada) {
    mensagemErroAtual = "Nao foi possivel finalizar a sessao.";
    telaErro("ERRO AO FINALIZAR", mensagemErroAtual);
    mudarEstado(ERRO_FINALIZACAO);
    return;
  }

  sessao.ativa = false;
  telaFinalizado();
  mudarEstado(EXERCICIO_FINALIZADO);
}

void limparSessaoLocal() {
  fecharGif();
  sessao = SessaoApi();
  serieAtual = 1;
  ultimoSegundoMostrado = -1;
}

// ======================================================
// SETUP
// ======================================================

void setup() {
  Serial.begin(115200);
  delay(1200);

  Serial.println();
  Serial.println("====================================");
  Serial.println(" FITID - FIRMWARE V4 GIF");
  Serial.println(" RFID + LCD + WIFI + BACKEND + GIF");
  Serial.println("====================================");

  pinMode(LCD_CS, OUTPUT);
  pinMode(RFID_SS, OUTPUT);
  digitalWrite(LCD_CS, HIGH);
  digitalWrite(RFID_SS, HIGH);

  SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI, RFID_SS);

  Serial.println("Inicializando LCD...");
  tft.init();
  tft.setRotation(1);

  Serial.println("Inicializando RC522...");
  digitalWrite(LCD_CS, HIGH);
  rfid.PCD_Init();
  delay(100);
  byte versao = rfid.PCD_ReadRegister(MFRC522::VersionReg);
  Serial.print("Firmware RC522: 0x");
  Serial.println(versao, HEX);

  preferences.begin("fitid", false);

  Serial.println("Inicializando LittleFS / AnimatedGIF...");
  littleFsOk = LittleFS.begin(true);
  if (!littleFsOk) {
    Serial.println("LittleFS indisponivel: GIF sera desativado, fluxo textual continua.");
  }
  gif.begin(BIG_ENDIAN_PIXELS);

  if (!conectarWiFi()) {
    telaSemRede();
    mudarEstado(SEM_REDE);
    return;
  }

  liberarSessaoPendenteAposReset();
  telaAguardando();
  mudarEstado(AGUARDANDO_RFID);

  Serial.println("Sistema pronto para consultar a API.");
}

// ======================================================
// LOOP
// ======================================================

void loop() {
  unsigned long agora = millis();

  // Reconexao automatica antes de qualquer sessao.
  if (estado == SEM_REDE) {
    if (agora - ultimaTentativaWifi >= 5000UL) {
      ultimaTentativaWifi = agora;
      if (conectarWiFi(7000UL)) {
        liberarSessaoPendenteAposReset();
        telaAguardando();
        mudarEstado(AGUARDANDO_RFID);
      } else {
        telaSemRede();
      }
    }
    return;
  }

  // Heartbeat enquanto o aparelho esta ocupado.
  if (sessao.ativa && agora - ultimoHeartbeat >= HEARTBEAT_INTERVALO_MS) {
    ultimoHeartbeat = agora;
    enviarHeartbeat();
  }

  if (estado == AGUARDANDO_RFID) {
    String uid = lerUidRfid();
    if (uid.length() == 0) return;

    telaConsultando();
    if (consultarBackend(uid)) {
      telaAlunoIdentificado();
      mudarEstado(ALUNO_IDENTIFICADO);
    } else {
      telaErro("RFID / API", mensagemErroAtual);
      mudarEstado(ERRO_TEMPORARIO);
    }
  }

  else if (estado == ALUNO_IDENTIFICADO) {
    if (agora - inicioEstado >= 2000UL) {
      prepararArquivoGifSessao();
      telaExercicio();
      mudarEstado(EXECUTANDO_EXERCICIO);
    }
  }

  else if (estado == EXECUTANDO_EXERCICIO) {
    atualizarGifNaoBloqueante(agora);
    String uid = lerUidRfid();
    if (uid.length() == 0) return;

    if (uid == sessao.rfid) {
      concluirSerie();
    } else {
      Serial.println("Outro RFID foi ignorado durante a sessao ativa.");
    }
  }

  else if (estado == EM_DESCANSO) {
    unsigned long decorrido = agora - inicioDescanso;
    uint16_t duracao = descansoAtual();

    if (decorrido >= (unsigned long)duracao * 1000UL) {
      serieAtual++;
      Serial.print("Iniciando serie ");
      Serial.print(serieAtual);
      Serial.print("/");
      Serial.println(sessao.series);
      telaExercicio();
      mudarEstado(EXECUTANDO_EXERCICIO);
    } else {
      int restante = duracao - (decorrido / 1000UL);
      if (restante != ultimoSegundoMostrado) {
        ultimoSegundoMostrado = restante;
        atualizarTimer(restante);
      }
    }
  }

  else if (estado == EXERCICIO_FINALIZADO) {
    if (agora - inicioEstado >= 6500UL) {
      limparSessaoLocal();
      telaAguardando();
      mudarEstado(AGUARDANDO_RFID);
    }
  }

  else if (estado == ERRO_TEMPORARIO) {
    if (agora - inicioEstado >= 4500UL) {
      limparSessaoLocal();
      telaAguardando();
      mudarEstado(AGUARDANDO_RFID);
    }
  }

  else if (estado == ERRO_FINALIZACAO) {
    if (agora - inicioEstado >= 5000UL) {
      Serial.println("Tentando finalizar a sessao novamente...");
      if (finalizarSessaoApi("concluido")) {
        sessao.ativa = false;
        telaFinalizado();
        mudarEstado(EXERCICIO_FINALIZADO);
      } else {
        telaErro("ERRO AO FINALIZAR", "Nova tentativa em 5 segundos.");
        inicioEstado = agora;
      }
    }
  }
}
