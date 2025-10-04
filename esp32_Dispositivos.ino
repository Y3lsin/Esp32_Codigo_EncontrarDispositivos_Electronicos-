// ESP32 — Escáner SOLO SERIAL (Wi-Fi + BLE clásico)
// Compatible con cores donde BLEScan::getResults() devuelve puntero.

#include <WiFi.h>
#include <BLEDevice.h>

BLEScan* bleScan;

void scanWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true, true);
  delay(120);

  int n = WiFi.scanNetworks(false, true);
  Serial.printf("\n[WiFi] Redes: %d\n", n);
  for (int i = 0; i < n; i++) {
    Serial.printf("%2d) SSID:%s  RSSI:%d dBm  CH:%d  ENC:%d  BSSID:%s\n",
                  i + 1,
                  WiFi.SSID(i).c_str(),
                  WiFi.RSSI(i),
                  WiFi.channel(i),
                  WiFi.encryptionType(i),
                  WiFi.BSSIDstr(i).c_str());
  }
  WiFi.scanDelete();
}

void scanBLE(uint32_t seconds = 6) {
  bleScan->setActiveScan(true);
  bleScan->setInterval(45);
  bleScan->setWindow(30);

  bleScan->start(seconds, false);                 // inicia escaneo (bloqueante)
  BLEScanResults* results = bleScan->getResults(); // <-- puntero
  int n = results->getCount();

  Serial.printf("\n[BLE] Dispositivos: %d\n", n);
  for (int i = 0; i < n; i++) {
    BLEAdvertisedDevice d = results->getDevice(i);
    Serial.printf("%2d) NAME:%s  MAC:%s  RSSI:%d  ADV:%d\n",
                  i + 1,
                  d.getName().c_str(),
                  d.getAddress().toString().c_str(),
                  d.getRSSI(),
                  (int)d.getAdvType());
  }

  bleScan->clearResults(); // libera memoria interna
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\n=== ESP32 Escáner (Serial) Wi-Fi + BLE ===");

  // Inicializa BLE
  BLEDevice::init("");
  bleScan = BLEDevice::getScan();

  // Primer barrido
  scanWiFi();
  scanBLE(6);
}

void loop() {
  // Repite cada 15 s
  static unsigned long t0 = 0;
  if (millis() - t0 > 15000) {
    t0 = millis();
    scanWiFi();
    scanBLE(6);
  }
}
