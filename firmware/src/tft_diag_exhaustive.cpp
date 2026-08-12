#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

struct PinChoice {
  const char *name;
  int8_t pin;
};

static constexpr int16_t SCREEN_W = 240;
static constexpr int16_t SCREEN_H = 320;
static constexpr uint8_t LED_PIN = LED_BUILTIN;
static constexpr uint8_t TFT_MOSI = 23;
static constexpr uint8_t TFT_SCLK = 18;

// GPIO18 and GPIO23 are intentionally omitted because they are hardware SCK/MOSI.
static const PinChoice pins[] = {
    {"5", 5}, {"21", 21}, {"22", 22}, {"16", 16},
    {"17", 17}, {"4", 4}, {"2", 2}, {"15", 15}};
static const PinChoice rstPins[] = {
    {"22", 22}, {"NONE", -1}, {"21", 21}, {"16", 16},
    {"17", 17}, {"4", 4}, {"2", 2}, {"15", 15}};

static bool conflicts(const PinChoice &cs, const PinChoice &dc, const PinChoice &rst) {
  return cs.pin == dc.pin || cs.pin == rst.pin || dc.pin == rst.pin;
}

static void blinkIndex(uint16_t index) {
  digitalWrite(LED_PIN, (index & 1U) ? LOW : HIGH);
}

static uint16_t colorFor(uint16_t index) {
  static const uint16_t colors[] = {
      ST77XX_RED, ST77XX_GREEN, ST77XX_BLUE, ST77XX_CYAN,
      ST77XX_MAGENTA, ST77XX_YELLOW, ST77XX_WHITE};
  return colors[index % (sizeof(colors) / sizeof(colors[0]))];
}

static void tryCandidate(const PinChoice &cs, const PinChoice &dc,
                         const PinChoice &rst, uint8_t mode, uint16_t index) {
  if (conflicts(cs, dc, rst)) return;
  Serial.printf("EXHAUSTIVE #%u: CS=%s DC=%s RST=%s mode=%u speed=4MHz\n",
                index, cs.name, dc.name, rst.name, mode);

  SPI.begin(TFT_SCLK, -1, TFT_MOSI, cs.pin);
  Adafruit_ST7789 tft(cs.pin, dc.pin, rst.pin);
  tft.init(SCREEN_W, SCREEN_H, mode);
  tft.setSPISpeed(4000000UL);
  tft.setRotation(0);
  tft.invertDisplay(false);
  tft.fillScreen(colorFor(index));
  tft.fillRect(0, 0, SCREEN_W, 48, ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextWrap(false);
  tft.setTextSize(2);
  tft.setCursor(8, 8);
  tft.print("PIN FIND");
  tft.setTextSize(1);
  tft.setCursor(8, 58);
  tft.printf("#%u mode=%u", index, mode);
  tft.setCursor(8, 78);
  tft.printf("CS=%s DC=%s RST=%s", cs.name, dc.name, rst.name);
  tft.drawRect(3, 3, SCREEN_W - 6, SCREEN_H - 6, ST77XX_WHITE);
  blinkIndex(index);
  delay(650);
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  Serial.begin(115200);
  delay(300);
  Serial.println();
  Serial.println("=== ESP32 ST7789 exhaustive pin/mode sweep ===");
  Serial.println("This is slow. If graphics appear, note the current EXHAUSTIVE line.");
}

void loop() {
  uint16_t index = 1;
  static const uint8_t modes[] = {SPI_MODE3, SPI_MODE0};

  for (uint8_t mode : modes) {
    for (const auto &cs : pins) {
      for (const auto &dc : pins) {
        for (const auto &rst : rstPins) {
          tryCandidate(cs, dc, rst, mode, index++);
          yield();
        }
      }
    }
  }
  Serial.println("Exhaustive sweep complete. Restarting in 8 seconds.");
  digitalWrite(LED_PIN, HIGH);
  delay(8000);
}
