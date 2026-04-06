#include <WiFi.h>

const char* ssid = "ESP32-Fun";
const char* password = "12345678";

WiFiServer server(80);

void setup() {
  Serial.begin(115200);

  WiFi.softAP(ssid, password);
  server.begin();

  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  WiFiClient client = server.available();

  if (client) {
    client.println("HTTP/1.1 200 OK");
    client.println("Content-type:text/html\n");

    client.println("<h1>Hello from ESP32 😎</h1>");
    client.println("<p>You built a web server!</p>");

    client.stop();
  }
}