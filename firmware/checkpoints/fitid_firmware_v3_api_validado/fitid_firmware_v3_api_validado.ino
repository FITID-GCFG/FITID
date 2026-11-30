#include <SPI.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <Preferences.h>
#include <ArduinoJson.h>
#include <TFT_eSPI.h>
#include <MFRC522.h>

#include "config.h"

// ======================================================
// FITID - FIRMWARE V3 API
// ESP32-S3 + Hosyond ST7796U + RC522 + Wi-Fi + Backend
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
  tft.setTextSize(3);
  tft.setCursor(20, 75);
  tft.println(sessao.exercicio);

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
  Serial.println(" FITID - FIRMWARE V3 API");
  Serial.println(" RFID + LCD + WIFI + BACKEND");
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
      telaExercicio();
      mudarEstado(EXECUTANDO_EXERCICIO);
    }
  }

  else if (estado == EXECUTANDO_EXERCICIO) {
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
