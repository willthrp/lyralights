#pragma once
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

// Hardware & LED configuration
constexpr uint8_t LED_PIN = 10;
constexpr uint16_t NUM_LEDS = 12;
constexpr unsigned long stepInterval = 4; // 255 * 4 ms ≈ 1.0 s total
constexpr float fadeSpeed = 0.08f;

// Wi-Fi Access Point & Web Server configuration
constexpr const char* LYRA_AP_SSID = "LyraLights";
constexpr const char* LYRA_AP_PASSWORD = "coolcatz";
constexpr uint16_t LYRA_SERVER_PORT = 80;

// LyraLED Color Declarations
namespace LyraPresets {
    //Takes 4 integers and converts them to HEX values for AdaFruit_NeoPixel.fill to work.
    constexpr uint32_t makeRGBW(uint8_t r, uint8_t g, uint8_t b, uint8_t w) {
        return (uint32_t(w) << 24) | (uint32_t(r) << 16) | (uint32_t(g) << 8) | b;
    }

    constexpr uint32_t DEEP_AMBER = makeRGBW(255, 15, 0, 20);
    constexpr uint32_t AMBER = makeRGBW(255, 20, 0, 40);
    constexpr uint32_t WARM_WHITE = makeRGBW(255, 30, 0, 100);
    constexpr uint32_t NATIVE_WHITE = makeRGBW(0, 0, 0, 255); // White chip only, ~3000K
}