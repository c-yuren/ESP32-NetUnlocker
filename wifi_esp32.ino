#include <WebServer.h>
#include <WiFi.h>
#include <WiFiUDP.h>
#include <esp_netif.h>


const char *sta_ssid = "YOUR_WIFI_SSID";
const char *sta_pass = "YOUR_WIFI_PASSWORD";
const char *ap_ssid = "Bypass_Portal";

IPAddress apIP(192, 168, 4, 1);
WebServer server(80);
WiFiUDP udp;
bool dnsSpoof = true;

String bypassHTML = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>Bypass Active</title>
</head>
<body style="text-align:center; padding: 40px; font-family: sans-serif;">
    <h3 style="color: green;">Connection Successful</h3>
    <p style="font-size: 0.9em; color: gray;">Please wait 2 seconds for network unlock, then click the buttons below</p>
    <a href="https://www.google.com" style="display:block; margin:20px 0; padding:15px; background:#000; color:#fff; text-decoration:none; border-radius:8px;">Google Search</a>
    <a href="https://www.instagram.com" style="display:block; margin:20px 0; padding:15px; background:#E1306C; color:#fff; text-decoration:none; border-radius:8px;">Instagram</a>
    
    <script>
        setTimeout(() => { fetch("/unlock"); }, 2000);
    </script>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);

  WiFi.onEvent(
      [](WiFiEvent_t event, WiFiEventInfo_t info) {
        dnsSpoof = true;
        Serial.println("Device connected. DNS Locked.");
      },
      ARDUINO_EVENT_WIFI_AP_STACONNECTED);

  WiFi.mode(WIFI_AP_STA);
  WiFi.begin(sta_ssid, sta_pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  WiFi.softAP(ap_ssid);
  WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));

  esp_netif_t *ap_netif = esp_netif_get_handle_from_ifkey("WIFI_AP_DEF");
  if (ap_netif) {
    esp_netif_napt_enable(ap_netif);
  }

  udp.begin(53);

  server.on("/unlock", []() {
    dnsSpoof = false;
    server.send(200, "text/plain", "OK");
    Serial.println("DNS Unlocked. External Ready.");
  });

  server.onNotFound([]() {
    server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
    server.send(200, "text/html", bypassHTML);
  });
  server.begin();
}

void loop() {
  int packetSize = udp.parsePacket();
  if (packetSize > 0) {
    byte packet[512];
    udp.read(packet, packetSize);

    if (dnsSpoof) {
      udp.beginPacket(udp.remoteIP(), udp.remotePort());
      packet[2] |= 0x80;
      packet[3] |= 0x80;
      packet[7] = 1;
      udp.write(packet, packetSize);
      byte answer[] = {0xC0, 0x0C, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00,
                       0x00, 0x3C, 0x00, 0x04, 192,  168,  4,    1};
      udp.write(answer, 16);
      udp.endPacket();
    } else {
      WiFiUDP proxy;
      proxy.beginPacket("8.8.8.8", 53);
      proxy.write(packet, packetSize);
      proxy.endPacket();

      unsigned long start = millis();
      while (millis() - start < 500) {
        int resSize = proxy.parsePacket();
        if (resSize > 0) {
          byte res[512];
          proxy.read(res, resSize);
          udp.beginPacket(udp.remoteIP(), udp.remotePort());
          udp.write(res, resSize);
          udp.endPacket();
          break;
        }
        delay(1);
      }
    }
  }
  server.handleClient();
}