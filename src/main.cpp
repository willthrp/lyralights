#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>
#include <Adafruit_NeoPixel.h>

// LED setup
#define LED_PIN 10
#define NUM_LEDS 12

Adafruit_NeoPixel ring(NUM_LEDS, LED_PIN, NEO_GRBW + NEO_KHZ800);

uint8_t currentBrightness = 0;
uint8_t targetBrightness = 0;
unsigned long lastFadeStep = 0;
const unsigned long stepInterval = 4; // 255 * 4 ms ≈ 1.0 seconds total


// Web Server Setup
const char* ssid = "lathrop_esp32 devboard";
const char* password = "coolcatz";

WebServer server(80); // port 80

bool isStarted = false;
bool colorDirty;

uint8_t colorR = 0;
uint8_t colorG = 0;
uint8_t colorB = 0;
uint8_t colorW = 0;

void changeLEDState(bool state) {
  if (state) {
    ring.fill(ring.Color(255, 40, 0, 40));
    ring.show();
  } else {
    ring.fill(ring.Color(0, 0, 0, 0));
    ring.show();
  }
}

void updateLEDColor(uint8_t level) {
  uint8_t r = (colorR * level)/255;
  uint8_t g = (colorG * level)/255;
  uint8_t b = (colorB * level)/255;
  uint8_t w = (colorW * level)/255;
  ring.fill(ring.Color(r, g, b, w));
  ring.show();
}

void setup() {

  ring.begin();
  ring.setBrightness(255);
  ring.show();

  Serial.begin(115200);

  if (!LittleFS.begin(true)) {
    Serial.println("LittleFS Mount Failed");
    return;
  }

  WiFi.mode(WIFI_AP);
  bool ok = WiFi.softAP(ssid, password, 1, 0, 2);
  
  if (!ok) {
    Serial.println("Access Point Initialization Failed.");
    return;
  }

  Serial.println("Access Point Started. IP: " + WiFi.softAPIP().toString());

  server.on("/on", HTTP_POST, []() {
    isStarted = true;
    Serial.println("ON button pressed -> isStarted = true");
    server.send(200, "text/plain", "OK");
    targetBrightness = 255;
  });

  server.on("/off", HTTP_POST, []() {
    isStarted = false;
    Serial.println("OFF button pressed -> isStarted = false");
    server.send(200, "text/plain", "OK");
    targetBrightness = 0;
  }); 

  server.on("/color", HTTP_POST, []() {
    if (server.hasArg("r")) colorR = constrain(server.arg("r").toInt(), 0, 255);
    if (server.hasArg("g")) colorG = constrain(server.arg("g").toInt(), 0, 255);
    if (server.hasArg("b")) colorB = constrain(server.arg("b").toInt(), 0, 255);
    if (server.hasArg("w")) colorW = constrain(server.arg("w").toInt(), 0, 255);

    colorDirty = true;
    server.send(200, "text/plain", "OK");
  }); 


  // Explicitly serve index.html at the root "/"
  server.serveStatic("/style.css", LittleFS, "/style.css");
  server.serveStatic("/script.js", LittleFS, "/script.js");
  server.serveStatic("/", LittleFS, "/index.html");

  server.begin();

}

void loop() {
  server.handleClient();

  if (currentBrightness != targetBrightness && millis() - lastFadeStep >= stepInterval) {
    lastFadeStep = millis();

    if (currentBrightness < targetBrightness) {
      currentBrightness++;
    } else {
      currentBrightness--;
    }

    colorDirty = true;
  }

  if (colorDirty) {
    colorDirty = false;
    updateLEDColor(currentBrightness);
  }
}