#include <WiFi.h>
#include <HTTPClient.h>

// LOW-VOLTAGE sensor demonstration only. Confirm sensor output range and scale
// the output so ESP32 GPIO34 never exceeds its permitted input voltage.
const char* WIFI_SSID = "YOUR_2G_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* INFLUX_URL = "http://192.168.1.20:8086";
const char* INFLUX_ORG = "YOUR_ORG";
const char* INFLUX_BUCKET = "energy_lab";
const char* INFLUX_TOKEN = "PUT_TOKEN_IN_LOCAL_CONFIG_NOT_PUBLIC_REPO";

constexpr int ACS_PIN = 34; // ADC1 input on classic ESP32; input-only pin.
constexpr float ADC_REF_V = 3.3f;
constexpr int ADC_MAX = 4095;
float zeroCurrentVoltage = 1.65f; // Calibrate with zero current for your board/sensor.
float sensitivityVPerA = 0.100f;  // Example only: choose correct value for ACS712 range/variant.

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print('.'); }
  Serial.println("\nWiFi connected");
}

void loop() {
  const int samples = 500;
  double sum = 0;
  for (int n = 0; n < samples; n++) { sum += analogRead(ACS_PIN); delayMicroseconds(500); }
  float raw = sum / samples;
  float volts = raw * ADC_REF_V / ADC_MAX;
  float currentEstimate = (volts - zeroCurrentVoltage) / sensitivityVPerA;
  Serial.printf("ADC mean=%.1f, sensor V=%.3f, current estimate=%.3f A\n", raw, volts, currentEstimate);
  // This simple DC/average estimate is not an AC RMS current measurement.
  delay(2000);
}
