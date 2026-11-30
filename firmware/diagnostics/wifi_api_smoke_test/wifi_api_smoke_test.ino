#include <WiFi.h>
#include <HTTPClient.h>

// Ajuste apenas estes três valores para o teste.
const char* WIFI_SSID_TESTE = "SEU_WIFI";
const char* WIFI_SENHA_TESTE = "SUA_SENHA";
const char* API_BASE_URL_TESTE = "http://192.168.1.100:3000";

void setup() {
  Serial.begin(115200);
  delay(1200);

  Serial.println();
  Serial.println("====================================");
  Serial.println(" FITID - TESTE WIFI + API");
  Serial.println("====================================");

  WiFi.mode(WIFI_STA);
  WiFi.persistent(false);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID_TESTE, WIFI_SENHA_TESTE);

  Serial.print("Conectando ao Wi-Fi");
  unsigned long inicio = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - inicio < 20000UL) {
    delay(400);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("FALHA: Wi-Fi nao conectou em 20 segundos.");
    return;
  }

  Serial.print("Wi-Fi OK. IP da ESP32: ");
  Serial.println(WiFi.localIP());

  String url = String(API_BASE_URL_TESTE) + "/diagnostico";
  Serial.print("GET ");
  Serial.println(url);

  WiFiClient client;
  HTTPClient http;
  http.setTimeout(5000);

  if (!http.begin(client, url)) {
    Serial.println("FALHA: nao foi possivel iniciar HTTPClient.");
    return;
  }

  int codigo = http.GET();
  Serial.print("HTTP: ");
  Serial.println(codigo);

  if (codigo > 0) {
    Serial.println("Resposta:");
    Serial.println(http.getString());
  } else {
    Serial.print("Erro HTTPClient: ");
    Serial.println(http.errorToString(codigo));
  }

  http.end();
}

void loop() {
}
