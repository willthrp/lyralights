#include "LyraWebUI.h"
#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>
#include "LyraConfig.h"
#include "LyraLED.h"

namespace {
  WebServer server(LYRA_SERVER_PORT); // port 80
  bool isStarted = false;

  void setupRoutes() {
    server.on("/on", HTTP_POST, []() {
      isStarted = true;
      LyraLED::setTargetBrightness(255);
      Serial.println("ON button pressed -> isStarted = true");
      server.send(200, "text/plain", "OK");
    });

    server.on("/off", HTTP_POST, []() {
      isStarted = false;
      LyraLED::setTargetBrightness(0);
      Serial.println("OFF button pressed -> isStarted = false");
      server.send(200, "text/plain", "OK");
    });

    server.on("/color", HTTP_POST, []() {
      uint8_t r = server.hasArg("r") ? constrain(server.arg("r").toInt(), 0, 255) : 0;
      uint8_t g = server.hasArg("g") ? constrain(server.arg("g").toInt(), 0, 255) : 0;
      uint8_t b = server.hasArg("b") ? constrain(server.arg("b").toInt(), 0, 255) : 0;
      uint8_t w = server.hasArg("w") ? constrain(server.arg("w").toInt(), 0, 255) : 0;

      LyraLED::setTargetColor(r, g, b, w);
      server.send(200, "text/plain", "OK");
    });

    server.on("/state", HTTP_GET, [] () {
      LyraLED::State s = LyraLED::getState();
      String json = "{";
        json += "\"isStarted\":" + String(isStarted ? "true" : "false") + ",";
        json += "\"r\":" + String(s.r) + ",";
        json += "\"g\":" + String(s.g) + ",";
        json += "\"b\":" + String(s.b) + ",";
        json += "\"w\":" + String(s.w) + ",";
        json += "\"brightness\":" + String(s.targetBrightness);
        json += "}";

        server.send(200, "application/json", json);
      });

    server.serveStatic("/style.css", LittleFS, "/style.css");
    server.serveStatic("/script.js", LittleFS, "/script.js");
    server.serveStatic("/", LittleFS, "/index.html");
  }
}

namespace LyraWebUI {
  void begin() {
    if (!LittleFS.begin(true)) {
      Serial.println("LittleFS Mount Failed");
      return;
    }

    WiFi.mode(WIFI_AP);
    if (!WiFi.softAP(LYRA_AP_SSID, LYRA_AP_PASSWORD, 1, 0, 2)) {
      Serial.println("Access Point Initialization Failed.");
      return;
    }

    Serial.println("Access Point Started. IP: " + WiFi.softAPIP().toString());

    setupRoutes();
    server.begin();
  }

  void loop() {
    server.handleClient();
  }
}