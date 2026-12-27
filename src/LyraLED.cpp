#include "LyraLED.h"
#include <Adafruit_NeoPixel.h>
#include "LyraConfig.h"

namespace {
  // Truly private to LyraLED.cpp — accessible inside LyraLED:: below,
  // but completely hidden from main.cpp, WebUI.cpp, etc.
  Adafruit_NeoPixel ring(NUM_LEDS, LED_PIN, NEO_GRBW + NEO_KHZ800);

  uint8_t currentBrightness = 0;
  uint8_t targetBrightness = 0;
  unsigned long lastFadeStep = 0;

  bool colorDirty = false;
  uint8_t colorR = 0;
  uint8_t colorG = 0;
  uint8_t colorB = 0;
  uint8_t colorW = 0;

  // Internal helper: nothing outside this file needs to call updateColor directly
  void updateColor(uint8_t level) {
    uint8_t r = (colorR * level + 127) / 255;
    uint8_t g = (colorG * level + 127) / 255;
    uint8_t b = (colorB * level + 127) / 255;
    uint8_t w = (colorW * level + 127) / 255;
    ring.fill(ring.Color(r, g, b, w));
    ring.show();
  }
}

namespace LyraLED {

    void begin() {
        ring.begin();
        ring.setBrightness(80);
        ring.show();
    }

    void setTargetColor(uint8_t r, uint8_t g, uint8_t b, uint8_t w) {
        colorR = r;
        colorG = g;
        colorB = b;
        colorW = w;
        colorDirty = true;
    }

    void setTargetColor(uint32_t hex) {
        /*Function Overloading which accepts the 32 bit hex value stored in LyraPresets,
        converts them to rgbw, and sends their respective values to the other
        setTargetColor function. */
        uint8_t w = (hex >> 24) & 0xFF;
        uint8_t r = (hex >> 16) & 0xFF;
        uint8_t g = (hex >> 8)  & 0xFF;
        uint8_t b =  hex        & 0xFF;

        setTargetColor(r, g, b, w);
    }

    void setTargetBrightness(uint8_t level) {
        targetBrightness = level;
    }

    State getState() {
        return { colorR, colorG, colorB, colorW, targetBrightness };
    }

    void loop() {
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
            updateColor(currentBrightness);
        }
    }
}