#include <SPI.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <LittleFS.h>
#include <AnimatedGIF.h>
#include <TFT_eSPI.h>

#include "config.h"

// FITID - diagnóstico isolado GIF HTTP -> LittleFS -> AnimatedGIF -> Hosyond
// Não cria sessão RFID e não altera histórico/aparelho no backend.

#define RFID_SS 4
#define LCD_CS 10
#define SPI_MOSI 11
#define SPI_SCK 12
#define SPI_MISO 13

#define AREA_X 35
#define AREA_Y 55
#define AREA_W 410
#define AREA_H 235

TFT_eSPI tft = TFT_eSPI();
AnimatedGIF gif;
File gifFile;
uint16_t linha[AREA_W];

int canvasW = 0;
int canvasH = 0;
int destX = 0;
int destY = 0;
int destW = 0;
int destH = 0;

const char* CAMINHO_LOCAL = "/teste.gif";

void* openFile(const char* nome, int32_t* tamanho) {
  gifFile = LittleFS.open(nome, "r");
  if (!gifFile) return nullptr;
  *tamanho = (int32_t)gifFile.size();
  return (void*)&gifFile;
}

void closeFile(void* handle) {
  File* f = static_cast<File*>(handle);
  if (f && *f) f->close();
}

int32_t readFile(GIFFILE* pFile, uint8_t* buffer, int32_t len) {
  File* f = static_cast<File*>(pFile->fHandle);
  if (!f || !(*f) || len <= 0) return 0;
  int32_t restante = pFile->iSize - pFile->iPos;
  if (len > restante) len = restante;
  int32_t lidos = (int32_t)f->read(buffer, len);
  pFile->iPos += lidos;
  return lidos;
}

int32_t seekFile(GIFFILE* pFile, int32_t posicao) {
  File* f = static_cast<File*>(pFile->fHandle);
  if (!f || !(*f) || !f->seek((uint32_t)posicao)) return 0;
  pFile->iPos = posicao;
  return posicao;
}

void drawGif(GIFDRAW* pDraw) {
  if (canvasW <= 0 || canvasH <= 0) return;

  const int srcY = pDraw->iY + pDraw->y;
  int y0 = destY + (srcY * destH) / canvasH;
  int y1 = destY + ((srcY + 1) * destH) / canvasH;
  if (y1 <= y0) return;

  int x0 = destX + (pDraw->iX * destW) / canvasW;
  int x1 = destX + ((pDraw->iX + pDraw->iWidth) * destW) / canvasW;
  if (x1 <= x0) return;

  const bool restaurarFundo = pDraw->ucDisposalMethod == 2;
  const bool temTransparencia = pDraw->ucHasTransparency && !restaurarFundo;

  for (int dy = y0; dy < y1; dy++) {
    int runX = -1;
    int runLen = 0;
    for (int dx = x0; dx < x1; dx++) {
      int srcAbs = ((dx - destX) * canvasW) / destW;
      int sx = constrain(srcAbs - pDraw->iX, 0, pDraw->iWidth - 1);
      uint8_t idx = pDraw->pPixels[sx];
      bool transparente = temTransparencia && idx == pDraw->ucTransparent;
      if (restaurarFundo && idx == pDraw->ucTransparent) idx = pDraw->ucBackground;

      if (transparente) {
        if (runLen > 0) {
          digitalWrite(RFID_SS, HIGH);
          tft.pushImage(runX, dy, runLen, 1, linha);
          runX = -1;
          runLen = 0;
        }
        continue;
      }
      if (runX < 0) runX = dx;
      if (runLen < AREA_W) linha[runLen++] = pDraw->pPalette[idx];
    }
    if (runLen > 0) {
      digitalWrite(RFID_SS, HIGH);
      tft.pushImage(runX, dy, runLen, 1, linha);
    }
  }
}

bool conectaWifi() {
  WiFi.disconnect(true, false);
  delay(250);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Conectando ao Wi-Fi");
  unsigned long inicio = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - inicio < 15000UL) {
    delay(300);
    Serial.print('.');
  }
  Serial.println();
  if (WiFi.status() != WL_CONNECTED) return false;
  Serial.print("Wi-Fi OK: ");
  Serial.println(WiFi.localIP());
  return true;
}

bool cabecalhoGifValido(const char* caminho) {
  File f = LittleFS.open(caminho, "r");
  if (!f || f.size() < 6) return false;
  char h[7] = {0};
  f.readBytes(h, 6);
  f.close();
  return strcmp(h, "GIF87a") == 0 || strcmp(h, "GIF89a") == 0;
}

bool baixaGif() {
  String url = String(API_BASE_URL) + "/midia/exercicios/" + String(EXERCICIO_ID_TESTE) + "/gif";
  Serial.print("GET ");
  Serial.println(url);

  WiFiClient client;
  HTTPClient http;
  http.setTimeout(GIF_DOWNLOAD_TIMEOUT_MS);
  if (!http.begin(client, url)) return false;
  int codigo = http.GET();
  Serial.printf("HTTP GIF: %d\n", codigo);
  if (codigo != HTTP_CODE_OK) {
    Serial.println(http.getString());
    http.end();
    return false;
  }

  int esperado = http.getSize();
  if (esperado > 0 && (unsigned long)esperado > GIF_MAX_BYTES) {
    Serial.println("GIF maior que o limite configurado.");
    http.end();
    return false;
  }

  const size_t totalFs = LittleFS.totalBytes();
  const size_t usadoFs = LittleFS.usedBytes();
  const size_t livreFs = totalFs > usadoFs ? totalFs - usadoFs : 0;
  Serial.printf("LittleFS: %u livres de %u bytes\n", (unsigned)livreFs, (unsigned)totalFs);
  if (esperado > 0 && (size_t)esperado > livreFs) {
    Serial.println("GIF nao cabe no LittleFS. Revise Tools > Partition Scheme ou use um GIF menor.");
    http.end();
    return false;
  }

  LittleFS.remove(CAMINHO_LOCAL);
  File out = LittleFS.open(CAMINHO_LOCAL, "w");
  if (!out) { http.end(); return false; }

  WiFiClient* stream = http.getStreamPtr();
  uint8_t buffer[1024];
  size_t total = 0;
  int restante = esperado;
  unsigned long ultimo = millis();
  bool erro = false;

  while (http.connected() && (restante > 0 || restante == -1)) {
    size_t disponivel = stream->available();
    if (disponivel) {
      size_t pedido = min(disponivel, sizeof(buffer));
      int n = stream->readBytes(buffer, pedido);
      if (n <= 0) { erro = true; break; }
      total += n;
      if (total > GIF_MAX_BYTES || total > livreFs || out.write(buffer, n) != (size_t)n) { erro = true; break; }
      if (restante > 0) restante -= n;
      ultimo = millis();
    } else {
      if (restante == 0) break;
      if (millis() - ultimo > GIF_DOWNLOAD_TIMEOUT_MS) { erro = true; break; }
      delay(1);
    }
  }
  out.close();
  http.end();

  Serial.printf("Recebidos: %u bytes\n", (unsigned)total);
  return !erro && total >= 6 && cabecalhoGifValido(CAMINHO_LOCAL);
}

void mostraErro(const char* texto) {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_RED, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(30, 100);
  tft.println(texto);
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("FITID - TESTE ISOLADO GIF");

  pinMode(RFID_SS, OUTPUT);
  pinMode(LCD_CS, OUTPUT);
  digitalWrite(RFID_SS, HIGH);
  digitalWrite(LCD_CS, HIGH);
  SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI, RFID_SS);

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(20, 15);
  tft.println("FITID - GIF HTTP/LittleFS");

  if (!LittleFS.begin(true)) { mostraErro("LittleFS falhou"); return; }
  if (!conectaWifi()) { mostraErro("Wi-Fi falhou"); return; }
  if (!baixaGif()) { mostraErro("Download/validacao GIF falhou"); return; }

  gif.begin(BIG_ENDIAN_PIXELS);
  if (!gif.open(CAMINHO_LOCAL, openFile, closeFile, readFile, seekFile, drawGif)) {
    mostraErro("AnimatedGIF nao abriu arquivo");
    Serial.printf("Erro AnimatedGIF: %d\n", gif.getLastError());
    return;
  }

  canvasW = gif.getCanvasWidth();
  canvasH = gif.getCanvasHeight();
  destW = min(canvasW, AREA_W);
  destH = (canvasH * destW) / canvasW;
  if (destH > AREA_H) {
    destH = AREA_H;
    destW = (canvasW * destH) / canvasH;
  }
  destX = AREA_X + (AREA_W - destW) / 2;
  destY = AREA_Y + (AREA_H - destH) / 2;
  Serial.printf("Canvas %dx%d -> %dx%d\n", canvasW, canvasH, destW, destH);
  tft.drawRect(AREA_X - 2, AREA_Y - 2, AREA_W + 4, AREA_H + 4, TFT_DARKGREY);
}

void loop() {
  static unsigned long proximo = 0;
  if (millis() < proximo) return;

  int atraso = 0;
  if (gif.playFrame(false, &atraso) > 0) {
    proximo = millis() + max(35, atraso);
  } else {
    gif.reset();
    proximo = millis() + 35;
  }
}
