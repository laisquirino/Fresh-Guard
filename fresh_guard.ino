/*
  Fresh Guard - Monitoramento de frescor de alimentos proteicos
  PUCPR - Conectividade em Sistemas Ciberfísicos

  Hardware:
    - ESP32 DevKit
    - MQ-137 (sensor de amônia / NH3)      -> GPIO 32 (entrada analógica)
    - DHT22 / AM2302 (temperatura/umidade) -> GPIO 4
    - Display OLED SSD1306 128x64 (I2C)    -> SDA GPIO 21 / SCL GPIO 22
    - LED Verde                            -> GPIO 26
    - LED Amarelo                          -> GPIO 27
    - LED Vermelho                         -> GPIO 14
    - Buzzer ativo 5V                      -> GPIO 25

  Bibliotecas necessárias (Arduino Library Manager):
    - DHT sensor library (Adafruit)
    - Adafruit Unified Sensor
    - Adafruit SSD1306
    - Adafruit GFX Library
    - WebServer (já incluída no core do ESP32)

  ATENÇÃO - CALIBRAÇÃO:
  Os valores de conversão tensão->ppm do MQ-137 abaixo (MQ137_V0, MQ137_SLOPE)
  são placeholders. O MQ-137 PRECISA de queima/aquecimento (burn-in) de pelo
  menos 24-48h antes de qualquer leitura confiável, e a curva real deve ser
  obtida expondo o sensor a concentrações de referência conhecidas.
  Sem essa calibração, os valores de ppm aqui são apenas aproximados.
*/

#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------- Configuração de rede ----------
const char* WIFI_SSID     = "SUA_REDE_AQUI";
const char* WIFI_PASSWORD = "SUA_SENHA_AQUI";

// ---------- Pinos ----------
#define PIN_MQ137     32
#define PIN_DHT22     4
#define PIN_LED_VERDE 26
#define PIN_LED_AMARELO 27
#define PIN_LED_VERMELHO 14
#define PIN_BUZZER    25

#define OLED_WIDTH  128
#define OLED_HEIGHT 64
#define OLED_RESET  -1

// ---------- Limites de classificação (ppm de NH3) ----------
#define LIMITE_FRESCO   10.0   // 0-10 ppm   -> fresco
#define LIMITE_MODERADO 30.0   // 10-30 ppm  -> moderado / sour-aging
                                 // >30 ppm    -> perigo / estragado

// ---------- Calibração (placeholder - ajustar após burn-in) ----------
const float MQ137_V0    = 0.40;  // tensão de referência em ar limpo (V)
const float MQ137_SLOPE = 45.0;  // ppm por volt acima de V0 (ajustar experimentalmente)

DHT dht(PIN_DHT22, DHT22);
Adafruit_SSD1306 display(OLED_WIDTH, OLED_HEIGHT, &Wire, OLED_RESET);
WebServer server(80);

float ultimaTemperatura = 0;
float ultimaUmidade = 0;
float ultimoPPM = 0;
String statusAtual = "Inicializando";

unsigned long ultimaLeitura = 0;
const unsigned long INTERVALO_LEITURA = 2000; // 2s, igual à referência do artigo

// ---------- Leitura e conversão do MQ-137 ----------
float lerAmoniaPPM() {
  int leituraADC = analogRead(PIN_MQ137);       // 0-4095 (ADC 12 bits)
  float tensao = (leituraADC / 4095.0) * 3.3;    // ESP32 ADC referência ~3.3V
  float ppm = (tensao - MQ137_V0) * MQ137_SLOPE;
  if (ppm < 0) ppm = 0;
  return ppm;
}

// ---------- Classificação do estágio do alimento ----------
String classificarStatus(float ppm) {
  if (ppm <= LIMITE_FRESCO) return "Fresco";
  if (ppm <= LIMITE_MODERADO) return "Moderado";
  return "Perigo";
}

void atualizarIndicadores(String status) {
  digitalWrite(PIN_LED_VERDE, LOW);
  digitalWrite(PIN_LED_AMARELO, LOW);
  digitalWrite(PIN_LED_VERMELHO, LOW);
  digitalWrite(PIN_BUZZER, LOW);

  if (status == "Fresco") {
    digitalWrite(PIN_LED_VERDE, HIGH);
  } else if (status == "Moderado") {
    digitalWrite(PIN_LED_AMARELO, HIGH);
  } else { // Perigo
    digitalWrite(PIN_LED_VERMELHO, HIGH);
    digitalWrite(PIN_BUZZER, HIGH);
  }
}

void atualizarDisplay(float ppm, float temp, float umid, String status) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("Fresh Guard");
  display.drawLine(0, 10, OLED_WIDTH, 10, SSD1306_WHITE);

  display.setCursor(0, 16);
  display.printf("NH3: %.1f ppm", ppm);

  display.setCursor(0, 28);
  display.printf("Temp: %.1f C", temp);

  display.setCursor(0, 40);
  display.printf("Umid: %.1f %%", umid);

  display.setTextSize(2);
  display.setCursor(0, 50);
  display.print(status);

  display.display();
}

// ---------- Rotas do servidor web ----------
void handleRoot() {
  String html = R"HTML(
<!DOCTYPE html>
<html lang="pt-br">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Fresh Guard</title>
<style>
  body { font-family: Arial, sans-serif; background:#f4f6f5; margin:0; padding:20px; }
  h1 { color:#2e7d4f; }
  .card { background:white; border-radius:10px; padding:16px; margin-bottom:12px;
          box-shadow:0 1px 4px rgba(0,0,0,0.1); }
  .status { font-size:28px; font-weight:bold; }
  .fresco { color:#2e7d4f; }
  .moderado { color:#c9a200; }
  .perigo { color:#c0392b; }
  .valor { font-size:22px; }
</style>
</head>
<body>
  <h1>Fresh Guard</h1>
  <div class="card">
    <div>Status atual</div>
    <div id="status" class="status">--</div>
  </div>
  <div class="card">
    <div>Amônia (NH3)</div>
    <div id="ppm" class="valor">-- ppm</div>
  </div>
  <div class="card">
    <div>Temperatura</div>
    <div id="temp" class="valor">-- C</div>
  </div>
  <div class="card">
    <div>Umidade</div>
    <div id="umid" class="valor">-- %</div>
  </div>

<script>
function atualizar() {
  fetch('/data').then(r => r.json()).then(d => {
    document.getElementById('ppm').innerText = d.ppm.toFixed(1) + ' ppm';
    document.getElementById('temp').innerText = d.temperatura.toFixed(1) + ' C';
    document.getElementById('umid').innerText = d.umidade.toFixed(1) + ' %';
    var statusEl = document.getElementById('status');
    statusEl.innerText = d.status;
    statusEl.className = 'status ' + (d.status === 'Fresco' ? 'fresco' : d.status === 'Moderado' ? 'moderado' : 'perigo');
  });
}
setInterval(atualizar, 2000);
atualizar();
</script>
</body>
</html>
)HTML";
  server.send(200, "text/html", html);
}

void handleData() {
  String json = "{";
  json += "\"ppm\":" + String(ultimoPPM, 1) + ",";
  json += "\"temperatura\":" + String(ultimaTemperatura, 1) + ",";
  json += "\"umidade\":" + String(ultimaUmidade, 1) + ",";
  json += "\"status\":\"" + statusAtual + "\"";
  json += "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_LED_VERDE, OUTPUT);
  pinMode(PIN_LED_AMARELO, OUTPUT);
  pinMode(PIN_LED_VERMELHO, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  dht.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Falha ao iniciar o display OLED");
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Fresh Guard");
  display.println("Conectando Wi-Fi...");
  display.display();

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Conectando ao Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Conectado! IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();

  Serial.println("Servidor web iniciado.");
}

void loop() {
  server.handleClient();

  unsigned long agora = millis();
  if (agora - ultimaLeitura >= INTERVALO_LEITURA) {
    ultimaLeitura = agora;

    float temp = dht.readTemperature();
    float umid = dht.readHumidity();
    float ppm  = lerAmoniaPPM();

    if (!isnan(temp)) ultimaTemperatura = temp;
    if (!isnan(umid)) ultimaUmidade = umid;
    ultimoPPM = ppm;

    statusAtual = classificarStatus(ppm);
    atualizarIndicadores(statusAtual);
    atualizarDisplay(ppm, ultimaTemperatura, ultimaUmidade, statusAtual);

    Serial.printf("PPM: %.1f | Temp: %.1f C | Umid: %.1f %% | Status: %s\n",
                  ppm, ultimaTemperatura, ultimaUmidade, statusAtual.c_str());
  }
}
