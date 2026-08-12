#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <Adafruit_ST7789.h>
#include <Adafruit_ST7796S.h>
#include <Adafruit_ILI9341.h>

static constexpr uint8_t TFT_MOSI = 23;
static constexpr uint8_t TFT_SCLK = 18;
static constexpr uint8_t TFT_CS = 5;
static constexpr uint8_t TFT_DC = 21;
static constexpr uint8_t TFT_RST = 22;
static constexpr uint8_t LED_PIN = LED_BUILTIN;

static void pulseLed(uint8_t count) {
  for (uint8_t i = 0; i < count; ++i) {
    digitalWrite(LED_PIN, LOW);
    delay(70);
    digitalWrite(LED_PIN, HIGH);
    delay(100);
  }
}

static void drawProbe(Adafruit_GFX &tft, const char *driver,
                      int16_t width, int16_t height, uint16_t bg) {
  tft.fillScreen(bg);
  tft.fillRect(0, 0, width, min<int16_t>(height, 54), 0x0000);
  tft.setTextWrap(false);
  tft.setTextColor(0xFFFF);
  tft.setTextSize(2);
  tft.setCursor(8, 8);
  tft.print(driver);
  tft.setTextSize(1);
  tft.setCursor(8, 62);
  tft.print("CS=5 DC=21 RST=22");
  tft.setCursor(8, 82);
  tft.print("SCK=18 MOSI=23");
  tft.drawRect(3, 3, width - 6, height - 6, 0xFFFF);
}

static void holdDriver(const char *driver) {
  Serial.printf("If screen changed, driver candidate is: %s\n", driver);
  pulseLed(2);
  delay(1500);
}

static void probeST7789(uint8_t mode, bool invert) {
  char name[34];
  snprintf(name, sizeof(name), "ST7789 m%u inv%s", mode, invert ? "Y" : "N");
  Serial.printf("\nDRIVER probe: %s 240x320 4MHz\n", name);
  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);
  Adafruit_ST7789 tft(TFT_CS, TFT_DC, TFT_RST);
  tft.init(240, 320, mode);
  tft.setSPISpeed(4000000UL);
  tft.setRotation(0);
  tft.invertDisplay(invert);
  drawProbe(tft, name, 240, 320, ST77XX_RED);
  holdDriver(name);
  drawProbe(tft, name, 240, 320, ST77XX_GREEN);
  holdDriver(name);
  drawProbe(tft, name, 240, 320, ST77XX_BLUE);
  holdDriver(name);
}

static void probeST7735(uint8_t tab, const char *tabName, bool invert) {
  char name[34];
  snprintf(name, sizeof(name), "ST7735 %s inv%s", tabName, invert ? "Y" : "N");
  Serial.printf("\nDRIVER probe: %s 128x160 4MHz\n", name);
  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);
  Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_RST);
  tft.initR(tab);
  tft.setSPISpeed(4000000UL);
  tft.setRotation(0);
  tft.invertDisplay(invert);
  drawProbe(tft, name, 128, 160, ST77XX_RED);
  holdDriver(name);
  drawProbe(tft, name, 128, 160, ST77XX_GREEN);
  holdDriver(name);
  drawProbe(tft, name, 128, 160, ST77XX_BLUE);
  holdDriver(name);
}

static void probeILI9341(bool invert) {
  char name[24];
  snprintf(name, sizeof(name), "ILI9341 inv%s", invert ? "Y" : "N");
  Serial.printf("\nDRIVER probe: %s 240x320 4MHz\n", name);
  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);
  Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);
  tft.begin(4000000UL);
  tft.setRotation(0);
  tft.invertDisplay(invert);
  drawProbe(tft, name, 240, 320, ILI9341_RED);
  holdDriver(name);
  drawProbe(tft, name, 240, 320, ILI9341_GREEN);
  holdDriver(name);
  drawProbe(tft, name, 240, 320, ILI9341_BLUE);
  holdDriver(name);
}

static void probeST7796S(bool invert) {
  char name[24];
  snprintf(name, sizeof(name), "ST7796S inv%s", invert ? "Y" : "N");
  Serial.printf("\nDRIVER probe: %s 320x480 4MHz\n", name);
  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);
  Adafruit_ST7796S tft(TFT_CS, TFT_DC, TFT_RST);
  tft.init(320, 480, 0, 0, ST7796S_RGB);
  tft.setSPISpeed(4000000UL);
  tft.setRotation(0);
  tft.invertDisplay(invert);
  drawProbe(tft, name, 320, 480, 0xF800);
  holdDriver(name);
  drawProbe(tft, name, 320, 480, 0x07E0);
  holdDriver(name);
  drawProbe(tft, name, 320, 480, 0x001F);
  holdDriver(name);
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  Serial.begin(115200);
  delay(300);
  Serial.println();
  Serial.println("=== ESP32 SPI TFT driver sweep ===");
  Serial.println("Watch the TFT. Any graphics/color means note the current DRIVER line.");
  Serial.println("Pins fixed: SCK=18 MOSI=23 CS=5 DC=21 RST=22");
  pulseLed(5);
}

void loop() {
  probeST7789(SPI_MODE3, false);
  probeST7789(SPI_MODE3, true);
  probeST7789(SPI_MODE0, false);
  probeST7789(SPI_MODE0, true);

  probeILI9341(false);
  probeILI9341(true);

  probeST7735(INITR_BLACKTAB, "BLACK", false);
  probeST7735(INITR_BLACKTAB, "BLACK", true);
  probeST7735(INITR_GREENTAB, "GREEN", false);
  probeST7735(INITR_REDTAB, "RED", false);

  probeST7796S(false);
  probeST7796S(true);

  Serial.println("Driver sweep complete. Restarting in 5 seconds.");
  delay(5000);
}
