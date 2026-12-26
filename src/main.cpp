#include <Arduino.h>
#include "LyraLED.h"
#include "LyraWebUI.h"

void setup() {
  Serial.begin(115200);
  LyraLED::begin();
  LyraWebUI::begin();

}

void loop() {
  LyraWebUI::loop();
  LyraLED::loop();
}