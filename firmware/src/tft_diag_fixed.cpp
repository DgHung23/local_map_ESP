#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

static constexpr uint8_t TFT_MOSI = 23;
static constexpr uint8_t TFT_SCLK = 18;
static constexpr uint8_t TFT_CS = 5;
static constexpr uint8_t TFT_DC = 21;
static constexpr uint8_t TFT_RST = 22;
static constexpr uint8_t LED_PIN = LED_BUILTIN;
static constexpr int16_t SCREEN_W = 240;
static constexpr int16_t SCREEN_H = 320;

Adafruit_ST7789 tft(TFT_CS, TFT_DC, TFT_RST);

static void pulseLed(uint8_t count) {
  for (uint8_t i = 0; i < count; ++i) {
    digitalWrite(LED_PIN, LOW);
    delay(80);
    digitalWrite(LED_PIN, HIGH);
    delay(120);
  }
}

static void drawPage(const char *title, const char *line, uint16_t color) {
  tft.fillScreen(color);
  tft.fillRect(0, 0, SCREEN_W, 44, ST77XX_BLACK);
  tft.setTextWrap(false);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.print(title);
  tft.setTextSize(1);
  tft.setCursor(10, 60);
  tft.print(line);
  tft.setCursor(10, 80);
  tft.print("CS 5  DC 21  RST 22");
  tft.drawRect(4, 4, SCREEN_W - 8, SCREEN_H - 8, ST77XX_WHITE);
}

static void runFixedProbe(uint8_t spiMode, uint32_t spiSpeed, bool invert) {
  Serial.printf("\nFIXED probe: mode=%u speed=%lu invert=%s pins CS=5 DC=21 RST=22\n",
                spiMode, static_cast<unsigned long>(spiSpeed),
                invert ? "yes" : "no");

  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);
  tft.init(SCREEN_W, SCREEN_H, spiMode);
  tft.setSPISpeed(spiSpeed);
  tft.setRotation(0);
  tft.invertDisplay(invert);

  char line[40];
  snprintf(line, sizeof(line), "mode %u  %lu MHz", spiMode,
           static_cast<unsigned long>(spiSpeed / 1000000UL));
  drawPage("TFT PROBE", line, ST77XX_RED);
  delay(900);
  drawPage("TFT PROBE", line, ST77XX_GREEN);
  delay(900);
  drawPage("TFT PROBE", line, ST77XX_BLUE);
  delay(900);
  drawPage("TFT PROBE", line, ST77XX_WHITE);
  delay(900);
  drawPage("TFT PROBE", line, ST77XX_BLACK);
  delay(500);
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  Serial.begin(115200);
  delay(300);
  Serial.println();
  Serial.println("=== ESP32 ST7789 fixed-pin diagnostic ===");
  Serial.println("Expected wiring: SCK=18 MOSI=23 CS=5 DC=21 RST=22 VCC=3V3 GND=GND");
  Serial.println("If the TFT works, it should flash red/green/blue/white repeatedly.");
  pulseLed(3);
}

void loop() {
  static const uint32_t speeds[] = {4000000UL, 8000000UL, 16000000UL, 27000000UL, 32000000UL};
  static const uint8_t modes[] = {SPI_MODE0, SPI_MODE3};

  for (uint8_t modeIndex = 0; modeIndex < sizeof(modes); ++modeIndex) {
    for (uint8_t speedIndex = 0; speedIndex < sizeof(speeds) / sizeof(speeds[0]); ++speedIndex) {
      runFixedProbe(modes[modeIndex], speeds[speedIndex], false);
      runFixedProbe(modes[modeIndex], speeds[speedIndex], true);
      pulseLed(1);
      yield();
    }
  }
}
