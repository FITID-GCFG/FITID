// Cópia de distribuição: UIDs fictícios; configure seus cartões antes de testar.
#include <SPI.h>
#include <TFT_eSPI.h>
#include <MFRC522.h>

// ======================================================
// FITID - FIRMWARE V2 LOCAL (CHECKPOINT VALIDADO)
// Validado fisicamente em 26/10/2026.
// RFID + LCD + treino local completo + series + descanso.
// ======================================================

const bool MODO_DEMONSTRACAO = true;
const uint16_t DESCANSO_DEMO = 10;

#define RFID_SS   4
#define RFID_RST  5
#define LCD_CS   10
#define SPI_MOSI 11
#define SPI_SCK  12
#define SPI_MISO 13

TFT_eSPI tft = TFT_eSPI();
MFRC522 rfid(RFID_SS, RFID_RST);

byte uidCartaoBruce[] = {0xAA, 0x00, 0x00, 0x01};
byte uidTagBruce[]    = {0xAA, 0x00, 0x00, 0x02};

struct Exercicio {
  const char* nome;
  uint8_t series;
  uint8_t repeticoes;
  uint16_t descansoReal;
};

Exercicio treinoA[] = {
  {"Supino reto",     4, 10, 45},
  {"Puxada frontal",  3, 12, 45},
  {"Rosca direta",    3, 12, 45}
};

const uint8_t TOTAL_EXERCICIOS = sizeof(treinoA) / sizeof(treinoA[0]);

enum EstadoSistema {
  AGUARDANDO_RFID,
  ALUNO_IDENTIFICADO,
  EXECUTANDO_EXERCICIO,
  EM_DESCANSO,
  TRANSICAO_EXERCICIO,
  RFID_DESCONHECIDO,
  TREINO_FINALIZADO
};

EstadoSistema estado = AGUARDANDO_RFID;
uint8_t indiceExercicio = 0;
uint8_t serieAtual = 1;
unsigned long inicioEstado = 0;
unsigned long inicioDescanso = 0;
int ultimoSegundoMostrado = -1;

Exercicio& exercicioAtual() { return treinoA[indiceExercicio]; }
uint16_t tempoDescansoAtual() { return MODO_DEMONSTRACAO ? DESCANSO_DEMO : exercicioAtual().descansoReal; }
void mudarEstado(EstadoSistema novoEstado) { estado = novoEstado; inicioEstado = millis(); }

bool compararUID(byte* conhecido, byte tamanho) {
  if (rfid.uid.size != tamanho) return false;
  for (byte i = 0; i < tamanho; i++) if (rfid.uid.uidByte[i] != conhecido[i]) return false;
  return true;
}

void imprimirUID() {
  Serial.print("UID detectado: ");
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) Serial.print("0");
    Serial.print(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) Serial.print(":");
  }
  Serial.println();
}

int lerRFID() {
  digitalWrite(LCD_CS, HIGH);
  if (!rfid.PICC_IsNewCardPresent()) return 0;
  if (!rfid.PICC_ReadCardSerial()) return 0;
  imprimirUID();
  bool bruce = compararUID(uidCartaoBruce, 4) || compararUID(uidTagBruce, 4);
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  digitalWrite(RFID_SS, HIGH);
  return bruce ? 1 : -1;
}

void telaAguardando() {
  digitalWrite(RFID_SS, HIGH);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_GREEN, TFT_BLACK); tft.setTextSize(4); tft.setCursor(165, 35); tft.println("FITID");
  tft.setTextColor(TFT_WHITE, TFT_BLACK); tft.setTextSize(2); tft.setCursor(105, 130); tft.println("Aproxime sua pulseira");
  tft.setTextColor(TFT_DARKGREY, TFT_BLACK); tft.setCursor(145, 190); tft.println("Estacao livre");
}

void telaAlunoIdentificado() {
  digitalWrite(RFID_SS, HIGH);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_GREEN, TFT_BLACK); tft.setTextSize(3); tft.setCursor(180, 35); tft.println("FITID");
  tft.setTextColor(TFT_WHITE, TFT_BLACK); tft.setTextSize(2); tft.setCursor(145, 105); tft.println("Aluno identificado");
  tft.setTextColor(TFT_CYAN, TFT_BLACK); tft.setTextSize(4); tft.setCursor(175, 150); tft.println("Bruce");
  tft.setTextColor(TFT_YELLOW, TFT_BLACK); tft.setTextSize(3); tft.setCursor(165, 215); tft.println("TREINO A");
}

void telaExercicio() {
  digitalWrite(RFID_SS, HIGH);
  Exercicio& ex = exercicioAtual();
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(2); tft.setTextColor(TFT_GREEN, TFT_BLACK); tft.setCursor(15, 12); tft.println("FITID");
  tft.setTextColor(TFT_CYAN, TFT_BLACK); tft.setCursor(375, 12); tft.println("Bruce");
  tft.setTextColor(TFT_WHITE, TFT_BLACK); tft.setCursor(15, 50); tft.print("TREINO A   Exercicio "); tft.print(indiceExercicio + 1); tft.print("/"); tft.println(TOTAL_EXERCICIOS);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK); tft.setTextSize(3); tft.setCursor(20, 90); tft.println(ex.nome);
  tft.setTextColor(TFT_WHITE, TFT_BLACK); tft.setTextSize(2); tft.setCursor(20, 155); tft.print("Serie: "); tft.print(serieAtual); tft.print(" / "); tft.println(ex.series);
  tft.setCursor(270, 155); tft.print("Reps: "); tft.println(ex.repeticoes);
  tft.setTextColor(TFT_CYAN, TFT_BLACK); tft.setCursor(55, 215); tft.println("Terminou a serie?"); tft.setCursor(45, 245); tft.println("Aproxime sua pulseira");
  tft.setTextColor(TFT_RED, TFT_BLACK); tft.setCursor(145, 295); tft.println("Estacao ocupada");
}

void telaDescansoBase() {
  digitalWrite(RFID_SS, HIGH);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_GREEN, TFT_BLACK); tft.setTextSize(2); tft.setCursor(15, 12); tft.println("FITID");
  tft.setTextColor(TFT_WHITE, TFT_BLACK); tft.setTextSize(3); tft.setCursor(155, 55); tft.println("DESCANSO");
  tft.setTextSize(2); tft.setCursor(125, 230); tft.println("Proxima serie:");
  tft.setTextColor(TFT_CYAN, TFT_BLACK); tft.setCursor(185, 260); tft.print(serieAtual + 1); tft.print(" / "); tft.println(exercicioAtual().series);
}

void atualizarTimer(int segundos) {
  tft.fillRect(105, 110, 300, 90, TFT_BLACK);
  char tempo[10]; snprintf(tempo, sizeof(tempo), "00:%02d", segundos);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK); tft.setTextSize(6); tft.setCursor(125, 125); tft.print(tempo);
}

void telaTransicaoExercicio() {
  digitalWrite(RFID_SS, HIGH);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_GREEN, TFT_BLACK); tft.setTextSize(3); tft.setCursor(175, 30); tft.println("FITID");
  tft.setTextColor(TFT_YELLOW, TFT_BLACK); tft.setCursor(75, 90); tft.println("Exercicio concluido!");
  tft.setTextColor(TFT_WHITE, TFT_BLACK); tft.setTextSize(2); tft.setCursor(135, 155); tft.println("Proximo exercicio:");
  tft.setTextColor(TFT_CYAN, TFT_BLACK); tft.setTextSize(3); tft.setCursor(95, 200); tft.println(treinoA[indiceExercicio + 1].nome);
}

void telaTreinoFinalizado() {
  digitalWrite(RFID_SS, HIGH);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_GREEN, TFT_BLACK); tft.setTextSize(4); tft.setCursor(165, 30); tft.println("FITID");
  tft.setTextColor(TFT_YELLOW, TFT_BLACK); tft.setTextSize(3); tft.setCursor(90, 100); tft.println("TREINO CONCLUIDO!");
  tft.setTextColor(TFT_WHITE, TFT_BLACK); tft.setTextSize(2); tft.setCursor(140, 175); tft.println("Treino A completo");
  tft.setTextColor(TFT_GREEN, TFT_BLACK); tft.setTextSize(3); tft.setCursor(130, 240); tft.println("Parabens, Bruce!");
}

void telaRFIDDesconhecido() {
  digitalWrite(RFID_SS, HIGH);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_RED, TFT_BLACK); tft.setTextSize(3); tft.setCursor(80, 100); tft.println("RFID nao cadastrado");
  tft.setTextColor(TFT_WHITE, TFT_BLACK); tft.setTextSize(2); tft.setCursor(120, 175); tft.println("Tente novamente");
}

void iniciarTreino() {
  indiceExercicio = 0; serieAtual = 1;
  Serial.println(); Serial.println("=============================="); Serial.println("ALUNO: Bruce"); Serial.println("TREINO: A"); Serial.println("==============================");
  telaAlunoIdentificado(); mudarEstado(ALUNO_IDENTIFICADO);
}

void iniciarDescanso() {
  Serial.print("Serie "); Serial.print(serieAtual); Serial.print(" concluida de "); Serial.println(exercicioAtual().nome);
  Serial.print("Descanso: "); Serial.print(tempoDescansoAtual()); Serial.println(" segundos");
  telaDescansoBase(); inicioDescanso = millis(); ultimoSegundoMostrado = -1; mudarEstado(EM_DESCANSO);
}

void concluirSerie() {
  Exercicio& ex = exercicioAtual();
  Serial.print("Fim da serie "); Serial.print(serieAtual); Serial.print("/"); Serial.println(ex.series);
  if (serieAtual < ex.series) { iniciarDescanso(); return; }
  Serial.println("Exercicio concluido.");
  if (indiceExercicio + 1 < TOTAL_EXERCICIOS) { telaTransicaoExercicio(); mudarEstado(TRANSICAO_EXERCICIO); return; }
  telaTreinoFinalizado(); mudarEstado(TREINO_FINALIZADO);
}

void setup() {
  Serial.begin(115200); delay(1500);
  Serial.println(); Serial.println("===================================="); Serial.println(" FITID - FIRMWARE V2"); Serial.println(" TREINO COMPLETO"); Serial.println("====================================");
  Serial.print("Modo demonstracao: "); Serial.println(MODO_DEMONSTRACAO ? "ATIVADO" : "DESATIVADO");
  pinMode(LCD_CS, OUTPUT); pinMode(RFID_SS, OUTPUT); digitalWrite(LCD_CS, HIGH); digitalWrite(RFID_SS, HIGH);
  SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI, RFID_SS);
  Serial.println("Inicializando LCD..."); tft.init(); tft.setRotation(1);
  Serial.print("LCD: "); Serial.print(tft.width()); Serial.print(" x "); Serial.println(tft.height());
  digitalWrite(LCD_CS, HIGH); Serial.println("Inicializando RC522..."); rfid.PCD_Init(); delay(100);
  byte versao = rfid.PCD_ReadRegister(MFRC522::VersionReg); Serial.print("Firmware RC522: 0x"); Serial.println(versao, HEX);
  telaAguardando(); mudarEstado(AGUARDANDO_RFID); Serial.println(); Serial.println("Sistema pronto."); Serial.println("Aproxime a pulseira.");
}

void loop() {
  unsigned long agora = millis();

  if (estado == AGUARDANDO_RFID) {
    int leitura = lerRFID();
    if (leitura == 1) iniciarTreino();
    else if (leitura == -1) { Serial.println("RFID desconhecido."); telaRFIDDesconhecido(); mudarEstado(RFID_DESCONHECIDO); }
  }
  else if (estado == ALUNO_IDENTIFICADO) {
    if (agora - inicioEstado >= 2000) { Serial.println(); Serial.print("Exercicio 1: "); Serial.println(exercicioAtual().nome); telaExercicio(); mudarEstado(EXECUTANDO_EXERCICIO); }
  }
  else if (estado == EXECUTANDO_EXERCICIO) {
    int leitura = lerRFID();
    if (leitura == 1) concluirSerie();
    else if (leitura == -1) Serial.println("RFID diferente detectado durante a sessao.");
  }
  else if (estado == EM_DESCANSO) {
    unsigned long decorrido = agora - inicioDescanso;
    uint16_t duracao = tempoDescansoAtual();
    if (decorrido >= ((unsigned long)duracao * 1000UL)) {
      serieAtual++; Serial.println("Descanso concluido."); telaExercicio(); mudarEstado(EXECUTANDO_EXERCICIO);
    } else {
      int restante = duracao - (decorrido / 1000UL);
      if (restante != ultimoSegundoMostrado) { ultimoSegundoMostrado = restante; atualizarTimer(restante); Serial.print("Descanso: "); Serial.print(restante); Serial.println("s"); }
    }
  }
  else if (estado == TRANSICAO_EXERCICIO) {
    if (agora - inicioEstado >= 3000) { indiceExercicio++; serieAtual = 1; Serial.println(); Serial.print("Proximo exercicio: "); Serial.println(exercicioAtual().nome); telaExercicio(); mudarEstado(EXECUTANDO_EXERCICIO); }
  }
  else if (estado == RFID_DESCONHECIDO) {
    if (agora - inicioEstado >= 2000) { telaAguardando(); mudarEstado(AGUARDANDO_RFID); }
  }
  else if (estado == TREINO_FINALIZADO) {
    if (agora - inicioEstado >= 6000) { indiceExercicio = 0; serieAtual = 1; telaAguardando(); mudarEstado(AGUARDANDO_RFID); Serial.println(); Serial.println("Treino encerrado."); Serial.println("Estacao liberada."); }
  }
}
