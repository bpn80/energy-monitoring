#include <WiFi.h>
#include <HTTPClient.h>
#include <PZEM004Tv30.h>

// PZEM TTL interface only. The AC measurement side must be enclosed and installed
// by a qualified electrician. Never build or probe an exposed mains circuit.
const char* WIFI_SSID = "YOUR_2G_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* INFLUX_URL = "http://192.168.1.20:8086";
const char* INFLUX_ORG = "YOUR_ORG";
const char* INFLUX_BUCKET = "energy_lab";
const char* INFLUX_TOKEN = "PUT_TOKEN_IN_LOCAL_CONFIG_NOT_PUBLIC_REPO";

// Classic ESP32 UART2: RX=16, TX=17. Verify board variant before wiring.
HardwareSerial pzemSerial(2);
PZEM004Tv30 pzem(pzemSerial, 16, 17);

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print('.'); }
  Serial.print("\nWiFi connected: "); Serial.println(WiFi.localIP());
}

bool writeInflux(float voltage, float current, float power, float energy) {
  if (WiFi.status() != WL_CONNECTED) return false;
  HTTPClient http;
  String url = String(INFLUX_URL) + "/api/v2/write?org=" + INFLUX_ORG + "&bucket=" + INFLUX_BUCKET + "&precision=s";
  String line = "energy_lab,source=pzem voltage=" + String(voltage, 2) +
                ",current=" + String(current, 3) + ",power=" + String(power, 2) +
                ",energy_kwh=" + String(energy, 4);
  http.begin(url);
  http.addHeader("Authorization", String("Token ") + INFLUX_TOKEN);
  http.addHeader("Content-Type", "text/plain; charset=utf-8");
  int code = http.POST(line);
  http.end();
  Serial.printf("InfluxDB write: HTTP %d\n", code);
  return code == 204;
}

void setup() {
  Serial.begin(115200);
  pzemSerial.begin(9600, SERIAL_8N1, 16, 17);
  connectWiFi();
  Serial.println("Energy monitor boot - PZEM UART path");
}

void loop() {
  float v = pzem.voltage();
  float i = pzem.current();
  float p = pzem.power();
  float e = pzem.energy();
  if (isnan(v) || isnan(i) || isnan(p) || isnan(e)) {
    Serial.println("PZEM read error; check model, UART wiring and safe module installation");
  } else {
    Serial.printf("V=%.1f V, I=%.3f A, P=%.1f W, E=%.4f kWh\n", v, i, p, e);
    writeInflux(v, i, p, e);
  }
  delay(5000);
}
