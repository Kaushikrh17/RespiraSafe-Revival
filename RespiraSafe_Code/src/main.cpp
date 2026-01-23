#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

/* ================= USER CONFIG ================= */
#define WIFI_SSID     "Chandrahaas's WIFI"
#define WIFI_PASSWORD "abcd1234"

/* ================= PIN CONFIG ================= */
#define MQ_PIN   34
#define DHT_PIN  32          // ✅ CHANGED from 32 → 4 (DHT11-safe)
#define DHT_TYPE DHT11

/* ================= MQ135 CONFIG ================= */
#define WARMUP_TIME_MS  30000
#define MQ_SAMPLES      50
#define SMOOTH_ALPHA    0.3

/* ================= REGRESSION COEFFS ================= */
#define PM25_A  0.10155608838013096
#define PM25_B -13.789273154419966

/* ================= OBJECTS ================= */
WebServer server(80);
DHT dht(DHT_PIN, DHT_TYPE);

/* ================= GLOBAL STATE ================= */
float g_temp = 0.0;
float g_hum  = 0.0;
float g_pm25 = 0.0;
int   g_risk = 0;

float mq_baseline = 0.0;
float mq_filtered = 0.0;
bool  mq_ready = false;

/* ================= HTML DASHBOARD ================= */
const char htmlPage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<title>Resiprasafe Dashboard</title>

<style>
body {
  margin: 0;
  font-family: "Segoe UI", Arial, sans-serif;
  background: radial-gradient(circle at top, #1a1a1a, #0b0b0b);
  color: #eaeaea;
}

.container {
  max-width: 420px;
  margin: 40px auto;
  padding: 20px;
}

h1 {
  text-align: center;
  margin-bottom: 25px;
  font-weight: 600;
}

.card {
  background: rgba(30,30,30,0.95);
  border-radius: 14px;
  padding: 22px;
  box-shadow: 0 10px 25px rgba(0,0,0,0.6);
}

.row {
  display: flex;
  justify-content: space-between;
  margin: 12px 0;
  font-size: 16px;
}

.label {
  opacity: 0.85;
}

.value {
  font-weight: 600;
}

.badge {
  padding: 6px 14px;
  border-radius: 20px;
  font-size: 14px;
  font-weight: 600;
}

.low { background: #1f7a1f; }
.mod { background: #b36b00; }
.high { background: #8b0000; }

.footer {
  text-align: center;
  margin-top: 20px;
  font-size: 12px;
  opacity: 0.6;
}
</style>
</head>

<body>
<div class="container">
  <h1>Resiprasafe</h1>

  <div class="card" id="data">
    Loading sensor data...
  </div>

  <div class="footer">
    ESP32 Edge Monitoring
  </div>
</div>

<script>
setInterval(() => {
  fetch("/data")
    .then(r => r.json())
    .then(d => {
      let riskText = d.risk == 2 ? "HIGH" : d.risk == 1 ? "MODERATE" : "LOW";
      let riskClass = d.risk == 2 ? "high" : d.risk == 1 ? "mod" : "low";

      document.getElementById("data").innerHTML = `
        <div class="row">
          <span class="label">Temperature</span>
          <span class="value">${d.temp} &deg;C</span>
        </div>
        <div class="row">
          <span class="label">Humidity</span>
          <span class="value">${d.hum} %</span>
        </div>
        <div class="row">
          <span class="label">PM2.5</span>
          <span class="value">${d.pm25}</span>
        </div>
        <div class="row">
          <span class="label">Risk</span>
          <span class="badge ${riskClass}">${riskText}</span>
        </div>
      `;
    });
}, 3000);
</script>
</body>
</html>
)rawliteral";


/* ================= MQ135 CALIBRATION ================= */
void calibrateMQ135() {
  Serial.println("MQ135 warm-up started...");
  unsigned long start = millis();

  while (millis() - start < WARMUP_TIME_MS) {
    analogRead(MQ_PIN);
    delay(100);
  }

  Serial.println("MQ135 baseline calibration...");
  float sum = 0.0;
  for (int i = 0; i < MQ_SAMPLES; i++) {
    sum += analogRead(MQ_PIN);
    delay(100);
  }

  mq_baseline = sum / MQ_SAMPLES;
  mq_filtered = 0.0;
  mq_ready = true;

  Serial.print("MQ baseline = ");
  Serial.println(mq_baseline);
}

/* ================= MQ135 PREPROCESS ================= */
float getProcessedMQ135() {
  if (!mq_ready) return 0.0;

  float raw = analogRead(MQ_PIN);
  float corrected = raw - mq_baseline;
  if (corrected < 0) corrected = 0;

  mq_filtered = SMOOTH_ALPHA * corrected +
               (1.0 - SMOOTH_ALPHA) * mq_filtered;

  return mq_filtered;
}

/* ================= PM2.5 ESTIMATION ================= */
float estimatePM25(float mq) {
  return PM25_A * mq + PM25_B;
}

/* ================= DECISION TREE ================= */
int predictRisk(float temperature, float humidity, float pm25) {
  if (pm25 <= 35.20) {
    if (pm25 <= 12.10) return 0;
    else return (humidity <= 82.50) ? 1 : 2;
  }
  return 2;
}

/* ================= HTTP HANDLERS ================= */
void handleRoot() {
  server.send_P(200, "text/html", htmlPage);
}

void handleData() {
  String json = "{";
  json += "\"temp\":" + String(g_temp,1) + ",";
  json += "\"hum\":"  + String(g_hum,1)  + ",";
  json += "\"pm25\":" + String(g_pm25,1) + ",";
  json += "\"risk\":" + String(g_risk);
  json += "}";
  server.send(200, "application/json", json);
}

/* ================= SETUP ================= */
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Resiprasafe starting...");
  dht.begin();

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  calibrateMQ135();

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();

  Serial.println("Web server started");
}

/* ================= LOOP ================= */
void loop() {
  server.handleClient();

  g_temp = dht.readTemperature();
  g_hum  = dht.readHumidity();

  float mq = getProcessedMQ135();
  g_pm25  = estimatePM25(mq);
  g_risk  = predictRisk(g_temp, g_hum, g_pm25);

  Serial.print("T: "); Serial.print(g_temp);
  Serial.print(" °C | H: "); Serial.print(g_hum);
  Serial.print(" % | MQ: "); Serial.print(mq);
  Serial.print(" | PM2.5: "); Serial.print(g_pm25);
  Serial.print(" | Risk: "); Serial.println(g_risk);

  delay(2000);
}
