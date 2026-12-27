#pragma once
#include <Arduino.h>

namespace LyraLED {
    struct State {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t w;
    uint8_t targetBrightness;
    };

    void begin();
    void setTargetColor(uint8_t r, uint8_t g, uint8_t b, uint8_t w);
    void setTargetColor(uint32_t);
    void setTargetBrightness(uint8_t level);
    State getState();
    void loop();
}