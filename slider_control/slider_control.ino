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

    // 🎚 Extract slider value
    int pos1 = request.indexOf("value=");
    if (pos1 != -1) {
      int pos2 = request.indexOf(' ', pos1);
      String value = request.substring(pos1 + 6, pos2);
      Serial.print("Slider Value: ");
      Serial.println(value);
    }

    // 🌐 Send webpage
    client.println("HTTP/1.1 200 OK");
    client.println("Content-type:text/html\n");

    client.println("<html><body>");
    client.println("<h1>ESP32 Slider Control 😎</h1>");

    client.println("<input type='range' min='0' max='100' value='50' "
                   "oninput=\"fetch('/?value=' + this.value)\">");

    client.println("<p>Move slider and check Serial Monitor</p>");

    client.println("</body></html>");

    client.stop();
  }
}