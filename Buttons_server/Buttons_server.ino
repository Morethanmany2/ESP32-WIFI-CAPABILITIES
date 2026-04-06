#include <WiFi.h>

const char* ssid = "ESP32-Fun";
const char* password = "12345678";

WiFiServer server(80);

String request;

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
    request = client.readStringUntil('\r');
    Serial.println(request);

    // 🔘 Detect button clicks
    if (request.indexOf("/ON") != -1) {
      Serial.println("Button ON Pressed");
    }
    if (request.indexOf("/OFF") != -1) {
      Serial.println("Button OFF Pressed");
    }

    // 🌐 Send webpage
    client.println("HTTP/1.1 200 OK");
    client.println("Content-type:text/html\n");

    client.println("<html><body>");
    client.println("<h1>ESP32 Control Panel 😎</h1>");

    client.println("<a href=\"/ON\"><button style='font-size:30px'>ON</button></a>");
    client.println("<br><br>");
    client.println("<a href=\"/OFF\"><button style='font-size:30px'>OFF</button></a>");

    client.println("</body></html>");

    client.stop();
  }
}