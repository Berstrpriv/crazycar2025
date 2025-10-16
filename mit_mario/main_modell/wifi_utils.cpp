#include "wifi_utils.h"

void ConnectToWiFi() {
  WiFi.useStaticBuffers(true);
  WiFi.setMinSecurity(WIFI_AUTH_WEP);
  WiFi.mode(WIFI_STA);
  esp_wifi_set_max_tx_power(40); 
  WiFi.begin(SSID, WiFiPassword);

  uint8_t i = 0;
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(5);
    if ((++i % 16) == 0)
    {
      Serial.println(F(" still trying to connect"));
    }
  }

  Serial.print(F("Connected. My IP address is: "));
  Serial.println(WiFi.localIP());
}

void sendUDPMessage(const String &message) {
  udp.beginPacket(udpAddress, udpPort);
  udp.print(message);
  udp.endPacket();
}
