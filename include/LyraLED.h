#pragma once
#include <Arduino.h>

namespace LyraLED {
    void begin();
    void setTargetColor(uint8_t r, uint8_t g, uint8_t b, uint8_t w);
    void setTargetBrightness(uint8_t level);
    void loop();
}