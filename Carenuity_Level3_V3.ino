
#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_NeoPixel.h>
#include <Wire.h>
#include <U8g2lib.h>

// =============================================
// Carenuity Level 3 - RGB Color Controller
// Version 3.0
// Board: Carenuity C3 Mini V2.2.1
// =============================================

// RGB LED
#define LED_PIN 7
#define NUM_LEDS 1

// OLED Display
#define SDA_PIN 8
#define SCL_PIN 10

// WLAN
const char* ssid = "C3_Mini_WiFi";
const char* password = "Passwort123";

// RGB LED
Adafruit_NeoPixel led(
  NUM_LEDS,
  LED_PIN,
  NEO_GRB + NEO_KHZ800
);

// OLED Display
U8G2_SSD1306_64X48_ER_F_HW_I2C display(
  U8G2_R0,
  U8X8_PIN_NONE
);

// Webserver
WebServer server(80);

// Aktuelle RGB-Werte
uint8_t redValue = 0;
uint8_t greenValue = 0;
uint8_t blueValue = 0;

String ipAddress = "192.168.4.1";

// =============================================
// Hexcode erzeugen
// =============================================

String getHexCode() {
  char hex[8];

  sprintf(
    hex,
    "#%02X%02X%02X",
    redValue,
    greenValue,
    blueValue
  );

  return String(hex);
}

// =============================================
// OLED aktualisieren
// =============================================

void updateDisplay() {

  display.clearBuffer();

  display.setFont(u8g2_font_5x7_tf);

  display.drawStr(2, 8, "CARENUITY");
  display.drawHLine(2, 11, 60);

  display.drawStr(2, 20, ipAddress.c_str());

  display.drawHLine(2, 23, 60);

  display.drawStr(2, 34, getHexCode().c_str());

  display.drawStr(2, 45, "RGB CODE");

  display.sendBuffer();
}

// =============================================
// RGB-Farbe setzen
// =============================================

void setColor(uint8_t r, uint8_t g, uint8_t b) {

  redValue = r;
  greenValue = g;
  blueValue = b;

  led.setPixelColor(
    0,
    led.Color(redValue, greenValue, blueValue)
  );

  led.show();

  Serial.print("Neue Farbe: ");
  Serial.println(getHexCode());

  updateDisplay();
}

// =============================================
// Webseite
// =============================================

void handleRoot() {

  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="de">

<head>
  <meta charset="UTF-8">

  <meta name="viewport"
        content="width=device-width, initial-scale=1">

  <title>Carenuity RGB Controller</title>

  <style>

    * {
      box-sizing: border-box;
    }

    body {
      font-family: Arial, sans-serif;
      text-align: center;
      background: #17243a;
      color: white;
      padding: 20px;
    }

    .container {
      max-width: 430px;
      margin: auto;
      padding: 24px;
      background: #263750;
      border-radius: 20px;
    }

    h1 {
      color: #55c8e8;
    }

    .slider-container {
      text-align: left;
      margin: 25px 0;
    }

    .slider-title {
      display: flex;
      justify-content: space-between;
      font-weight: bold;
      margin-bottom: 10px;
    }

    input[type=range] {
      width: 100%;
      height: 12px;
      cursor: pointer;
      appearance: none;
      border-radius: 10px;
    }

    input[type=range]::-webkit-slider-thumb {
      appearance: none;
      width: 22px;
      height: 22px;
      border-radius: 50%;
      background: white;
      border: 2px solid #17243a;
    }

    input[type=range]::-moz-range-thumb {
      width: 22px;
      height: 22px;
      border-radius: 50%;
      background: white;
      border: 2px solid #17243a;
    }

    #red {
      background: linear-gradient(to right, #000, #ff0000);
    }

    #green {
      background: linear-gradient(to right, #000, #00ff00);
    }

    #blue {
      background: linear-gradient(to right, #000, #0000ff);
    }

    .color-preview {
      width: 100%;
      height: 85px;
      border-radius: 14px;
      margin-top: 25px;
      border: 2px solid rgba(255,255,255,0.2);
      background: #000000;
    }

    .hex {
      font-size: 30px;
      font-weight: bold;
      margin: 15px 0;
      letter-spacing: 2px;
    }

    .rgb-values {
      color: #aab8ca;
      font-size: 14px;
    }

    .off {
      width: 100%;
      padding: 14px;
      margin-top: 20px;
      border: none;
      border-radius: 12px;
      background: #64748b;
      color: white;
      font-size: 17px;
      font-weight: bold;
      cursor: pointer;
    }

    .version {
      color: #aab8ca;
      font-size: 12px;
      margin-top: 25px;
    }

  </style>
</head>

<body>

<div class="container">

  <h1>Carenuity C3 Mini</h1>
  <h2>RGB Color Controller</h2>

  <div class="slider-container">
    <div class="slider-title">
      <span>ROT</span>
      <span id="redValue">0</span>
    </div>

    <input type="range"
           id="red"
           min="0"
           max="255"
           value="0"
           oninput="updateColor()">
  </div>

  <div class="slider-container">
    <div class="slider-title">
      <span>GRÜN</span>
      <span id="greenValue">0</span>
    </div>

    <input type="range"
           id="green"
           min="0"
           max="255"
           value="0"
           oninput="updateColor()">
  </div>

  <div class="slider-container">
    <div class="slider-title">
      <span>BLAU</span>
      <span id="blueValue">0</span>
    </div>

    <input type="range"
           id="blue"
           min="0"
           max="255"
           value="0"
           oninput="updateColor()">
  </div>

  <div class="color-preview" id="preview"></div>

  <div class="hex" id="hex">#000000</div>

  <div class="rgb-values" id="rgb">
    RGB (0, 0, 0)
  </div>

  <button class="off" onclick="turnOff()">
    AUSSCHALTEN
  </button>

  <p class="version">
    Carenuity Level 3 | Version 3.0
  </p>

</div>

<script>

  let updateTimeout;

  function updateColor() {

    const r = Number(document.getElementById('red').value);
    const g = Number(document.getElementById('green').value);
    const b = Number(document.getElementById('blue').value);

    document.getElementById('redValue').innerText = r;
    document.getElementById('greenValue').innerText = g;
    document.getElementById('blueValue').innerText = b;

    const hex = '#' +
      r.toString(16).padStart(2, '0') +
      g.toString(16).padStart(2, '0') +
      b.toString(16).padStart(2, '0');

    const upperHex = hex.toUpperCase();

    document.getElementById('hex').innerText = upperHex;
    document.getElementById('rgb').innerText =
      `RGB (${r}, ${g}, ${b})`;

    document.getElementById('preview').style.background =
      upperHex;

    clearTimeout(updateTimeout);

    updateTimeout = setTimeout(() => {

      fetch(`/set?r=${r}&g=${g}&b=${b}`)
        .catch(() => {});

    }, 60);
  }

  function turnOff() {

    document.getElementById('red').value = 0;
    document.getElementById('green').value = 0;
    document.getElementById('blue').value = 0;

    updateColor();
  }

  // Aktuelle Werte beim Laden abfragen
  fetch('/status')
    .then(response => response.json())
    .then(data => {

      document.getElementById('red').value = data.r;
      document.getElementById('green').value = data.g;
      document.getElementById('blue').value = data.b;

      updateColor();

    })
    .catch(() => {});

</script>

</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}

// =============================================
// Farbe über Webserver empfangen
// =============================================

void handleSetColor() {

  if (server.hasArg("r") &&
      server.hasArg("g") &&
      server.hasArg("b")) {

    int r = constrain(server.arg("r").toInt(), 0, 255);
    int g = constrain(server.arg("g").toInt(), 0, 255);
    int b = constrain(server.arg("b").toInt(), 0, 255);

    setColor(r, g, b);
  }

  server.send(200, "text/plain", getHexCode());
}

// =============================================
// Status als JSON zurückgeben
// =============================================

void handleStatus() {

  String json = "{";
  json += "\"r\":" + String(redValue) + ",";
  json += "\"g\":" + String(greenValue) + ",";
  json += "\"b\":" + String(blueValue) + ",";
  json += "\"hex\":\"" + getHexCode() + "\"";
  json += "}";

  server.send(200, "application/json", json);
}

// =============================================
// Setup
// =============================================

void setup() {

  Serial.begin(115200);

  // RGB LED starten
  led.begin();
  led.setBrightness(40);
  led.clear();
  led.show();

  // OLED starten
  Wire.begin(SDA_PIN, SCL_PIN);

  display.setI2CAddress(0x3C * 2);
  display.begin();

  display.clearBuffer();
  display.setFont(u8g2_font_5x7_tf);
  display.drawStr(2, 20, "STARTING...");
  display.sendBuffer();

  Serial.println();
  Serial.println("Carenuity Level 3");
  Serial.println("Version 3.0");

  // WLAN starten
  WiFi.softAP(ssid, password);

  ipAddress = WiFi.softAPIP().toString();

  Serial.print("IP-Adresse: ");
  Serial.println(ipAddress);

  // Webserver-Routen
  server.on("/", handleRoot);
  server.on("/set", handleSetColor);
  server.on("/status", handleStatus);

  server.begin();

  Serial.println("Webserver gestartet!");

  updateDisplay();
}

// =============================================
// Loop
// =============================================

void loop() {

  server.handleClient();

}
