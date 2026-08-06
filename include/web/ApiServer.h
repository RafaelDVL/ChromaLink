#pragma once

#include <ArduinoJson.h>
#include <WebServer.h>

// Synchronous HTTP JSON API for controlling the LED strip. Runs in the same
// task/loop() as the effect renderer, so there is no need to guard
// RuntimeState with a mutex.
class ApiServer {
 public:
  void begin();
  void handleClient();

 private:
  WebServer server_{80};

  void setupRoutes();
  void handleOptions();
  void sendJson(JsonDocument& doc, int code = 200);
  void sendError(const char* message, int code = 400);

  void handleGetEffects();
  void handleGetEffect();
  void handlePostEffect();
  void handleGetColor();
  void handlePostColor();
  void handleGetBrightness();
  void handlePostBrightness();
  void handleGetSpeed();
  void handlePostSpeed();
  void handleGetDirection();
  void handlePostDirection();
  void handleGetState();
  void handleGetHealth();
};

extern ApiServer g_apiServer;
