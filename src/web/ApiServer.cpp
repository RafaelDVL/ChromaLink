#include "web/ApiServer.h"

#include "state/Persistence.h"
#include "state/RuntimeState.h"
#include "web/JsonHelpers.h"

ApiServer g_apiServer;

void ApiServer::begin() {
  setupRoutes();
  server_.begin();
  Serial.println("HTTP API listening on port 80");
}

void ApiServer::handleClient() { server_.handleClient(); }

void ApiServer::sendJson(JsonDocument& doc, int code) {
  String body;
  serializeJson(doc, body);
  server_.sendHeader("Access-Control-Allow-Origin", "*");
  server_.send(code, "application/json", body);
}

void ApiServer::sendError(const char* message, int code) {
  JsonDocument doc;
  doc["error"] = message;
  sendJson(doc, code);
}

void ApiServer::handleOptions() {
  server_.sendHeader("Access-Control-Allow-Origin", "*");
  server_.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  server_.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  server_.send(204);
}

void ApiServer::setupRoutes() {
  server_.on("/api/effects", HTTP_GET, [this]() { handleGetEffects(); });

  server_.on("/api/effect", HTTP_GET, [this]() { handleGetEffect(); });
  server_.on("/api/effect", HTTP_POST, [this]() { handlePostEffect(); });
  server_.on("/api/effect", HTTP_OPTIONS, [this]() { handleOptions(); });

  server_.on("/api/color", HTTP_GET, [this]() { handleGetColor(); });
  server_.on("/api/color", HTTP_POST, [this]() { handlePostColor(); });
  server_.on("/api/color", HTTP_OPTIONS, [this]() { handleOptions(); });

  server_.on("/api/brightness", HTTP_GET, [this]() { handleGetBrightness(); });
  server_.on("/api/brightness", HTTP_POST, [this]() { handlePostBrightness(); });
  server_.on("/api/brightness", HTTP_OPTIONS, [this]() { handleOptions(); });

  server_.on("/api/speed", HTTP_GET, [this]() { handleGetSpeed(); });
  server_.on("/api/speed", HTTP_POST, [this]() { handlePostSpeed(); });
  server_.on("/api/speed", HTTP_OPTIONS, [this]() { handleOptions(); });

  server_.on("/api/direction", HTTP_GET, [this]() { handleGetDirection(); });
  server_.on("/api/direction", HTTP_POST, [this]() { handlePostDirection(); });
  server_.on("/api/direction", HTTP_OPTIONS, [this]() { handleOptions(); });

  server_.on("/api/state", HTTP_GET, [this]() { handleGetState(); });

  server_.on("/api/health", HTTP_GET, [this]() { handleGetHealth(); });

  server_.onNotFound([this]() { sendError("not found", 404); });
}

void ApiServer::handleGetEffects() {
  JsonDocument doc;
  json_helpers::writeEffects(doc);
  sendJson(doc);
}

void ApiServer::handleGetEffect() {
  JsonDocument doc;
  json_helpers::writeEffect(doc, g_state.effectIndex);
  sendJson(doc);
}

void ApiServer::handlePostEffect() {
  JsonDocument body;
  if (deserializeJson(body, server_.arg("plain"))) {
    sendError("invalid json");
    return;
  }

  uint8_t index;
  if (!json_helpers::parseEffectSelector(body, index)) {
    sendError("invalid effect");
    return;
  }

  if (g_state.effectIndex != index) {
    g_state.effectIndex = index;
    g_persistence.markDirty();
  }

  JsonDocument doc;
  json_helpers::writeEffect(doc, index);
  sendJson(doc);
}

void ApiServer::handleGetColor() {
  JsonDocument doc;
  json_helpers::writeColor(doc, g_state.color);
  sendJson(doc);
}

void ApiServer::handlePostColor() {
  JsonDocument body;
  if (deserializeJson(body, server_.arg("plain"))) {
    sendError("invalid json");
    return;
  }

  CRGB color;
  if (!json_helpers::parseColor(body, color)) {
    sendError("invalid color");
    return;
  }

  if (g_state.color != color) {
    g_state.color = color;
    g_persistence.markDirty();
  }

  JsonDocument doc;
  json_helpers::writeColor(doc, g_state.color);
  sendJson(doc);
}

void ApiServer::handleGetBrightness() {
  JsonDocument doc;
  doc["brightness"] = g_state.brightness;
  sendJson(doc);
}

void ApiServer::handlePostBrightness() {
  JsonDocument body;
  if (deserializeJson(body, server_.arg("plain"))) {
    sendError("invalid json");
    return;
  }

  uint8_t value;
  if (!json_helpers::parseByteField(body, "brightness", value)) {
    sendError("invalid brightness");
    return;
  }

  if (g_state.brightness != value) {
    g_state.brightness = value;
    g_persistence.markDirty();
  }

  JsonDocument doc;
  doc["brightness"] = value;
  sendJson(doc);
}

void ApiServer::handleGetSpeed() {
  JsonDocument doc;
  doc["speed"] = g_state.speed;
  sendJson(doc);
}

void ApiServer::handlePostSpeed() {
  JsonDocument body;
  if (deserializeJson(body, server_.arg("plain"))) {
    sendError("invalid json");
    return;
  }

  uint8_t value;
  if (!json_helpers::parseByteField(body, "speed", value)) {
    sendError("invalid speed");
    return;
  }

  if (g_state.speed != value) {
    g_state.speed = value;
    g_persistence.markDirty();
  }

  JsonDocument doc;
  doc["speed"] = value;
  sendJson(doc);
}

void ApiServer::handleGetDirection() {
  JsonDocument doc;
  doc["reversed"] = g_state.reversed;
  sendJson(doc);
}

void ApiServer::handlePostDirection() {
  JsonDocument body;
  if (deserializeJson(body, server_.arg("plain"))) {
    sendError("invalid json");
    return;
  }

  bool value;
  if (!json_helpers::parseBoolField(body, "reversed", value)) {
    sendError("invalid reversed");
    return;
  }

  if (g_state.reversed != value) {
    g_state.reversed = value;
    g_persistence.markDirty();
  }

  JsonDocument doc;
  doc["reversed"] = value;
  sendJson(doc);
}

void ApiServer::handleGetState() {
  JsonDocument doc;
  json_helpers::writeState(doc, g_state);
  sendJson(doc);
}

void ApiServer::handleGetHealth() {
  JsonDocument doc;
  doc["status"] = "ok";
  sendJson(doc);
}
