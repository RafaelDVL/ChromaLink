#include "wifi/WifiSetup.h"

#include <Arduino.h>
#include <WiFi.h>

#include "wifi/Secrets.h"

void startWifiAccessPoint() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(kWifiSsid, kWifiPassword);

  Serial.printf("Access Point \"%s\" started\n", kWifiSsid);
  Serial.print("Connect your phone to this WiFi network, then open: http://");
  Serial.println(WiFi.softAPIP());
}
