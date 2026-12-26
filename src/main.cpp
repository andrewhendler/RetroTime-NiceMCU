#include <Arduino.h>
#include <WiFi.h>
#include <Wire.h>
#include <time.h>
#include <TFT_eSPI.h>
#include <Preferences.h>

// NiceMCU-32S DEV2.0 wiring, from the manufacturer's board documentation.
static constexpr int TOUCH_SDA = 33, TOUCH_SCL = 32, TOUCH_INT = 36;
static constexpr int BACKLIGHT = 25;
static constexpr uint8_t CST816_ADDR = 0x15;

TFT_eSPI tft;
Preferences prefs;
String wifiSsid, wifiPass;
int brightness = 85;
bool setupScreen = false;
uint32_t lastDraw = 0;

void drawClock();
void drawSetup();

bool readTouch(uint16_t &x, uint16_t &y) {
  Wire.beginTransmission(CST816_ADDR);
  Wire.write(0x02); // touch/finger status register
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(CST816_ADDR, (uint8_t)6) != 6) return false;
  uint8_t gesture = Wire.read();
  uint8_t fingers = Wire.read();
  uint8_t xh = Wire.read(), xl = Wire.read();
  uint8_t yh = Wire.read(), yl = Wire.read();
  (void)gesture;
  if ((fingers & 0x0F) == 0) return false;
  x = ((xh & 0x0F) << 8) | xl;
  y = ((yh & 0x0F) << 8) | yl;
  return true;
}

void applyBrightness() {
  ledcAttach(BACKLIGHT, 400, 8);
  ledcWrite(BACKLIGHT, map(brightness, 0, 100, 0, 255));
}

void startTime() {
  configTzTime("CST6CDT,M3.2.0/2,M11.1.0/2", "pool.ntp.org", "time.nist.gov");
}

void drawClock() {
  struct tm ti;
  bool valid = getLocalTime(&ti, 30);
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(TFT_RED, TFT_BLACK);
  tft.drawString("RETROTIME", 120, 28, 2);
  if (valid) {
    char timeBuf[16];
    int hour12 = ti.tm_hour % 12; if (!hour12) hour12 = 12;
    snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d", hour12, ti.tm_min);
    tft.setTextColor(0xF800, TFT_BLACK);
    tft.drawString(timeBuf, 120, 125, 7);
    tft.setTextColor(0xF800, TFT_BLACK);
    tft.drawString(ti.tm_hour >= 12 ? "PM" : "AM", 120, 190, 4);
    char dateBuf[32];
    strftime(dateBuf, sizeof(dateBuf), "%A, %B %d", &ti);
    tft.setTextColor(0xF800, TFT_BLACK);
    tft.drawString(dateBuf, 120, 250, 2);
  } else {
    tft.drawString("--:--", 120, 125, 7);
    tft.drawString("CONNECTING TO WI-FI", 120, 190, 2);
  }
  tft.setTextColor(0x7800, TFT_BLACK);
  tft.drawString("TAP LOWER RIGHT: SETTINGS", 120, 300, 1);
}

void drawSetup() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(TFT_RED, TFT_BLACK);
  tft.drawString("RETROTIME SETUP", 120, 30, 2);
  tft.drawString("Wi-Fi: " + String(WiFi.isConnected() ? "CONNECTED" : "NOT CONNECTED"), 120, 85, 2);
  tft.drawString("Brightness", 120, 145, 2);
  tft.drawString(String(brightness) + "%", 120, 180, 4);
  tft.drawString("Tap left to dim / right to brighten", 120, 240, 1);
  tft.drawString("Tap center to return", 120, 285, 2);
}

void connectSavedWiFi() {
  prefs.begin("retrotime", true);
  wifiSsid = prefs.getString("ssid", "");
  wifiPass = prefs.getString("pass", "");
  brightness = prefs.getInt("bright", 85);
  prefs.end();
  if (wifiSsid.length()) {
    WiFi.mode(WIFI_STA);
    WiFi.begin(wifiSsid.c_str(), wifiPass.c_str());
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(TOUCH_SDA, TOUCH_SCL);
  pinMode(TOUCH_INT, INPUT);
  tft.init();
  tft.setRotation(0);
  applyBrightness();
  connectSavedWiFi();
  startTime();
  drawClock();
}

void loop() {
  uint16_t x, y;
  if (readTouch(x, y)) {
    if (!setupScreen && y > 205 && x > 150) {
      setupScreen = true; drawSetup(); delay(220);
    } else if (setupScreen) {
      if (y > 200 && x > 130) setupScreen = false;
      else if (x < 120) brightness = max(10, brightness - 10);
      else brightness = min(100, brightness + 10);
      prefs.begin("retrotime", false); prefs.putInt("bright", brightness); prefs.end();
      applyBrightness();
      if (setupScreen) drawSetup(); else drawClock();
      delay(220);
    }
  }
  if (!setupScreen && millis() - lastDraw > 1000) {
    lastDraw = millis();
    drawClock();
  }
}
