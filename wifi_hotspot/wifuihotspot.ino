#include "WiFi.h"

void setup() {
  Serial.begin(115200);

  WiFi.softAP("ESP32-Fun", "12345678");

  Serial.println("Hotspot started!");
  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());
}

void loop() {}