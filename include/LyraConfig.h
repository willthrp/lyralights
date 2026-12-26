#pragma once
#include <Arduino.h>

// Hardware & LED configuration
constexpr uint8_t LED_PIN = 10;
constexpr uint16_t NUM_LEDS = 12;
constexpr unsigned long stepInterval = 4; // 255 * 4 ms ≈ 1.0 s total

// Wi-Fi Access Point & Web Server configuration
constexpr const char* LYRA_AP_SSID = "LyraLights";
constexpr const char* LYRA_AP_PASSWORD = "coolcatz";
constexpr uint16_t LYRA_SERVER_PORT = 80;