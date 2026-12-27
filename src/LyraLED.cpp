#include "LyraLED.h"
#include <Adafruit_NeoPixel.h>
#include "LyraConfig.h"

namespace {
  // Truly private to LyraLED.cpp — accessible inside LyraLED:: below,
  // but completely hidden from main.cpp, WebUI.cpp, etc.
  Adafruit_NeoPixel ring(NUM_LEDS, LED_PIN, NEO_GRBW + NEO_KHZ800);

    float currentBrightness = 0;
    float targetBrightness = 0;
    unsigned long lastFadeStep = 0;

  bool colorDirty = false;

  float currentColorR = 0;
  float currentColorG = 0;
  float currentColorB = 0;
  float currentColorW = 0;

  float targetColorR = 0;
  float targetColorG = 0;
  float targetColorB = 0;
  float targetColorW = 0;


  // Internal helper: nothing outside this file needs to call updateColor directly
  void updateColor() {
        uint8_t r = (uint8_t)roundf(currentColorR * currentBrightness / 255.0f);
        uint8_t g = (uint8_t)roundf(currentColorG * currentBrightness / 255.0f);
        uint8_t b = (uint8_t)roundf(currentColorB * currentBrightness / 255.0f);
        uint8_t w = (uint8_t)roundf(currentColorW * currentBrightness / 255.0f);
        ring.fill(ring.Color(r, g, b, w));
        ring.show();
    }

  void updateFade() {
    if (colorDirty) {
        unsigned long now = millis();
        if (now-lastFadeStep > stepInterval) {
            currentColorR     += (targetColorR     - currentColorR)     * fadeSpeed;
            currentColorG     += (targetColorG     - currentColorG)     * fadeSpeed;
            currentColorB     += (targetColorB     - currentColorB)     * fadeSpeed;
            currentColorW     += (targetColorW     - currentColorW)     * fadeSpeed;
            currentBrightness += (targetBrightness - currentBrightness) * fadeSpeed;

            //Snaps color
            if (fabsf(targetColorR     - currentColorR)     < 0.5f) currentColorR     = targetColorR;
            if (fabsf(targetColorG     - currentColorG)     < 0.5f) currentColorG     = targetColorG;
            if (fabsf(targetColorB     - currentColorB)     < 0.5f) currentColorB     = targetColorB;
            if (fabsf(targetColorW     - currentColorW)     < 0.5f) currentColorW     = targetColorW;
            if (fabsf(targetBrightness - currentBrightness) < 0.5f) currentBrightness = targetBrightness;

            //turns off dirty flag when target color has been reached
            if (currentColorR == targetColorR     &&
            currentColorG     == targetColorG     &&
            currentColorB     == targetColorB     &&
            currentColorW     == targetColorW     &&
            currentBrightness == targetBrightness) {
            colorDirty = false;
            }

            lastFadeStep = now;
            updateColor();
        }
    }
  }
}

namespace LyraLED {

    void begin() {
        ring.begin();
        ring.setBrightness(255);
        ring.show();
    }

    void setTargetColor(uint8_t r, uint8_t g, uint8_t b, uint8_t w) {
        targetColorR = r;
        targetColorG = g;
        targetColorB = b;
        targetColorW = w;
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
        colorDirty = true;
    }

    State getState() {
        return { uint8_t(currentColorR), uint8_t(currentColorG), uint8_t(currentColorB), uint8_t(currentColorW), uint8_t(targetBrightness) };
    }

    void loop() {
        updateFade();
    }
}