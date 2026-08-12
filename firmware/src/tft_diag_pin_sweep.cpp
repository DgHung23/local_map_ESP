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

static const PinChoice csPins[] = {
    {"5", 5}, {"15", 15}, {"2", 2}, {"4", 4}, {"13", 13}};
static const PinChoice dcPins[] = {
    {"21", 21}, {"16", 16}, {"17", 17}, {"4", 4}, {"2", 2}};
static const PinChoice rstPins[] = {
    {"22", 22}, {"NONE", -1}, {"16", 16}, {"17", 17}, {"4", 4}, {"2", 2}};

static uint16_t colorFor(uint16_t index) {
  static const uint16_t colors[] = {
      ST77XX_RED, ST77XX_GREEN, ST77XX_BLUE, ST77XX_CYAN,
      ST77XX_MAGENTA, ST77XX_YELLOW, ST77XX_WHITE};
  return colors[index % (sizeof(colors) / sizeof(colors[0]))];
}

static void pulseLed(uint8_t count) {
  for (uint8_t i = 0; i < count; ++i) {
    digitalWrite(LED_PIN, LOW);
    delay(60);
    digitalWrite(LED_PIN, HIGH);
    delay(90);
  }
}

static void drawCandidate(Adafruit_ST7789 &tft, const char *phase,
                          const PinChoice &cs, const PinChoice &dc,
                          const PinChoice &rst, uint16_t index) {
  const uint16_t bg = colorFor(index);
  tft.fillScreen(bg);
  tft.fillRect(0, 0, SCREEN_W, 54, ST77XX_BLACK);
  tft.setTextWrap(false);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(8, 8);
  tft.print(phase);
  tft.setTextSize(1);
  tft.setCursor(8, 62);
  tft.printf("#%u", index);
  tft.setCursor(8, 82);
  tft.printf("CS=%s DC=%s RST=%s", cs.name, dc.name, rst.name);
  tft.setCursor(8, 102);
  tft.print("SCK=18 MOSI=23");
  tft.drawRect(3, 3, SCREEN_W - 6, SCREEN_H - 6, ST77XX_WHITE);
}

static void tryCandidate(const char *phase, const PinChoice &cs,
                         const PinChoice &dc, const PinChoice &rst,
                         uint16_t index, uint16_t holdMs) {
  if (cs.pin == dc.pin || cs.pin == rst.pin || dc.pin == rst.pin) return;
  Serial.printf("%s #%u: CS=%s DC=%s RST=%s mode=3 speed=8MHz\n",
                phase, index, cs.name, dc.name, rst.name);

  SPI.begin(TFT_SCLK, -1, TFT_MOSI, cs.pin);
  Adafruit_ST7789 tft(cs.pin, dc.pin, rst.pin);
  tft.init(SCREEN_W, SCREEN_H, SPI_MODE3);
  tft.setSPISpeed(8000000UL);
  tft.setRotation(0);
  tft.invertDisplay(false);
  drawCandidate(tft, phase, cs, dc, rst, index);
  delay(holdMs);
  tft.invertDisplay(true);
  drawCandidate(tft, phase, cs, dc, rst, index);
  delay(holdMs);
  pulseLed(1);
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  Serial.begin(115200);
  delay(300);
  Serial.println();
  Serial.println("=== ESP32 ST7789 focused pin sweep ===");
  Serial.println("Watch the TFT. If it lights with graphics, note the Serial line currently printed.");
  Serial.println("Sweep order: CS around 5, then DC around 21, then RST around 22.");
  pulseLed(4);
}

void loop() {
  uint16_t index = 1;
  const PinChoice expectedCs = {"5", 5};
  const PinChoice expectedDc = {"21", 21};
  const PinChoice expectedRst = {"22", 22};

  for (const auto &cs : csPins) {
    tryCandidate("CS SWEEP", cs, expectedDc, expectedRst, index++, 1200);
    yield();
  }
  for (const auto &dc : dcPins) {
    tryCandidate("DC SWEEP", expectedCs, dc, expectedRst, index++, 1200);
    yield();
  }
  for (const auto &rst : rstPins) {
    tryCandidate("RST SWEEP", expectedCs, expectedDc, rst, index++, 1200);
    yield();
  }

  Serial.println("Focused sweep complete. Restarting in 5 seconds.");
  delay(5000);
}
