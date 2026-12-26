==> src/LyraLED.cpp <==
#include <LyraLED.h>
#include <Adafruit_NeoPixel.h>
#include <LyraConfig.h>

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
        ring.setBrightness(255);
        ring.show();
    }

    void setTargetColor(uint8_t r, uint8_t g, uint8_t b, uint8_t w) {
        colorR = r;
        colorG = g;
        colorB = b;
        colorW = w;
        colorDirty = true;
    }

    void setTargetBrightness(uint8_t level) {
        targetBrightness = level;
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
==> src/LyraWebUI.cpp <==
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
==> src/main.cpp <==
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
==> include/LyraConfig.h <==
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
==> include/LyraLED.h <==
#pragma once
#include <Arduino.h>

namespace LyraLED {
    void begin();
    void setTargetColor(uint8_t r, uint8_t g, uint8_t b, uint8_t w);
    void setTargetBrightness(uint8_t level);
    void loop();
}
==> include/LyraWebUI.h <==
#pragma once
#include <Arduino.h>

namespace LyraWebUI {
    void begin();
    void loop();
}

==> data/index.html <==
<!DOCTYPE html>
<html lang="en">

<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Lyra Hub</title>
   <link rel="stylesheet" href="style.css">
</head>
<body>
  <div class="broad_column" id="left_broad_column">

  </div>

  <div class="broad_column" id="center_broad_column"> 
    <div class="control-container">
      <button class="starter interactive_user_element" id="func_1">Func 1</button>
      <button class="starter interactive_user_element" id="func_2">Func 2</button>
      <button class="starter interactive_user_element" id="func_3">Func 3</button>
    </div>
    <div class="slider_block">
      <div class="color_slider_container">
        <input class="color_slider interactive_user_element" type="range" id="id_red_slider" min="0" max="255" value="0">
        <label for="id_red_slider">Red Channel</label>
      </div>
      <div class="color_slider_container">
        <input class="color_slider interactive_user_element" type="range" id="id_green_slider" min="0" max="255" value="0">
        <label for="id_green_slider">Green Channel</label>
      </div>
      <div class="color_slider_container">
        <input class="color_slider interactive_user_element" type="range" id="id_blue_slider" min="0" max="255" value="0">
        <label for="id_blue_slider">Blue Channel</label>
      </div>
      <div class="color_slider_container ">
        <input class="color_slider interactive_user_element" type="range" id="id_white_slider" min="0" max="255" value="0">
        <label for="id_white_slider">White Channel</label>
      </div>
    </div>
    <div class="target_color_container">
      <svg class="target_color_svg" viewBox="0 0 170 170">
        <circle class="target_color_circle" cx="85" cy="85" r="70" fill="transparent" stroke="#27ae60" stroke-width="30" />
      </svg>
    </div>
  </div>

  <div class="broad_column" id="right_broad_column">

  </div>
  
  <!-- 
  
  -->
  
  <script src="script.js"></script>
</body>
</html>
==> data/script.js <==
let isStarted = false;

const sliders = {
  r: document.getElementById('id_red_slider'),
  g: document.getElementById('id_green_slider'), // match your HTML id
  b: document.getElementById('id_blue_slider'),  // match your HTML id
  w: document.getElementById('id_white_slider'), // match your HTML id
};

document.querySelectorAll('.color_slider_container').forEach((container) => {
    const slider = container.querySelector('.color_slider');
    const label = container.querySelector('label');

    label.textContent = slider.value;
    slider.addEventListener('input', () => {
        label.textContent = slider.value;
        console.log(slider.id, " Value:", slider.value);
        sendColor();
        updateColorViewer()
    });

});

function updateColorViewer() {
    const colorViewer = document.querySelector('.target_color_circle');
    colorViewer.setAttribute('stroke', `rgb(${sliders.r.value}, ${sliders.green.value}, ${sliders.b.value})`);
    console.log(colorViewer);
}

function sendColor() {
  const r = sliders.r.value;
  const g = sliders.g.value;
  const b = sliders.b.value;
  const w = sliders.w.value;

  fetch(`/color?r=${r}&g=${g}&b=${b}&w=${w}`, { method: 'POST' });
}

document.getElementById('func_1').addEventListener('click', () => {
    if (!isStarted) {
        isStarted = true;
        fetch('/on', { method: 'POST' });
        console.log('isStarted is now ', isStarted);
    } else {
        console.log('isStarted is already ', isStarted);
        isStartedTrueCount += 1;
    }
});

document.getElementById('func_2').addEventListener('click', () => {
    if (isStarted) {
        isStarted = false;
        fetch('/off', { method: 'POST' });
        console.log('isStarted is now ', isStarted);
        } else {
            console.log('isStarted is already ', isStarted);
            isStartedFalseCount += 1;
    }
});




==> data/style.css <==
body {
    display: flex;
    margin: 0;
    justify-content: center;  
    width: 100%;
    background-color: rgb(199, 230, 201);
}

.interactive_user_element {
    box-shadow: 1px 2px 2px rgba(0, 0, 0, .50);
    cursor: pointer;
}

.broad_column {
    display: flex;
    flex-direction: column;
    /*border: 1px solid red;*/
    min-height: 100vh;
    flex: 1;
    justify-items: center;
    align-content: center;
}

.starter {
    padding: 15px 25px;
    border: none;
    border-radius: 5px;
    color:white;
    background-color: rgb(219, 135, 19);
}

.starter:hover {
    opacity: 0.9;
    scale: 1.03;
}

.starter:active {
    scale: 1; 
    box-shadow: inset 1px 2px 2px rgba(0, 0, 0, 0.25);
}

.control-container {
    display: flex;
    height: auto;
    width: 100%;
    box-sizing: border-box;
    max-width: 500px;
    border: 1px solid rgba(0, 0, 0, 0.5);
    justify-content: space-around;
    align-items: center;
}

.slider_block {
    display: flex;
    width: 100%;
    height: auto;
    box-sizing: border-box;
    flex-direction: column;
    align-content: center;
    /*border: 1px solid green;*/
    align-self: flex-start;
    padding: 15px 15px;
    gap: 10px;
}

.color_slider_container {
    width: 100%;
    display: flex;
    justify-content: center;
    align-items: center;
    box-sizing: border-box;
    gap: 6px;
}

.color_slider_container label {
    font-size: 12px;
    line-height: 1;
    margin: 0;
    width: 3ch;                         /* reserves exact space for 3 digits ("255") */
    flex-shrink: 0;                     /* stops Flexbox from compressing it */
    text-align: center;
    font-variant-numeric: tabular-nums; /* keeps digits 0–9 the same width */
}

input.color_slider[type="range"] {
    -webkit-appearance: none;
    appearance: none;
    height: 24px;
    width: 300px;
    border: 2px solid black;
    border-radius: 25px;
    accent-color: black;
    cursor: pointer;
    margin: 0;
}

input[id="id_red_slider"] {
    background-color: red;
}

input[id="id_blue_slider"] {
    background-color: blue;
}

input[id="id_green_slider"] {
    background-color: green;
}

input[id="id_white_slider"] {
    background-color: whitesmoke;
}

.target_color_container{
    width: 100%;
    display: flex;
    justify-content: center;
    align-items: center;
}

.target_color_svg {
  width: 100%;
  max-width: 175px; /* optional cap so it doesn't blow up on wide screens */
  height: auto;
  display: block;   /* removes the tiny phantom gap under inline SVGs */
}