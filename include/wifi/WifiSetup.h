#pragma once

// Starts the ESP32 as its own WiFi Access Point using the SSID/password
// configured in Secrets.h. Phones connect directly to this network (no
// router/internet needed) and reach the controller at a fixed IP. Prints
// the AP IP to Serial.
void startWifiAccessPoint();
