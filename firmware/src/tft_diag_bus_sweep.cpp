#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <Adafruit_ILI9341.h>

struct BusChoice {
  const char *name;
  int8_t mosi;
  int8_t sclk;
};

static constexpr uint8_t TFT_CS = 5;
static constexpr uint8_t TFT_DC = 21;
static constexpr uint8_t TFT_RST = 22;
static constexpr uint8_t LED_PIN = LED_BUILTIN;

static const BusChoice buses[] = {
    {"MOSI=23 SCLK=18", 23, 18},
    {"MOSI=18 SCLK=23", 18, 23},
    {"MOSI=23 SCLK=5", 23, 5},
    {"MOSI=5 SCLK=18", 5, 18},
};

static void pulseLed(uint8_t count) {
  for (uint8_t i = 0; i < count; ++i) {
    digitalWrite(LED_PIN, LOW);
    delay(80);
    digitalWrite(LED_PIN, HIGH);
    delay(120);
  }
}

static void drawCommon(Adafruit_GFX &tft, const char *driver,
                       const char *bus, int16_t w, int16_t h, uint16_t color) {
  tft.fillScreen(color);
  tft.fillRect(0, 0, w, min<int16_t>(h, 60), 0x0000);
  tft.setTextColor(0xFFFF);
  tft.setTextWrap(false);
  tft.setTextSize(2);
  tft.setCursor(8, 8);
  tft.print(driver);
  tft.setTextSize(1);
  tft.setCursor(8, 66);
  tft.print(bus);
  tft.setCursor(8, 86);
  tft.print("CS=5 DC=21 RST=22");
  tft.drawRect(2, 2, w - 4, h - 4, 0xFFFF);
}

static void probeST7789Soft(const BusChoice &bus, uint8_t mode) {
  char name[22];
  snprintf(name, sizeof(name), "ST7789 soft m%u", mode);
  Serial.printf("\nBUS probe: %s %s\n", name, bus.name);
  Adafruit_ST7789 tft(TFT_CS, TFT_DC, bus.mosi, bus.sclk, TFT_RST);
  tft.init(240, 320, mode);
  tft.setSPISpeed(1000000UL);
  tft.setRotation(0);
  drawCommon(tft, name, bus.name, 240, 320, ST77XX_RED);
  pulseLed(1);
  delay(1500);
  drawCommon(tft, name, bus.name, 240, 320, ST77XX_GREEN);
  delay(1500);
  drawCommon(tft, name, bus.name, 240, 320, ST77XX_BLUE);
  delay(1500);
}

static void probeILI9341Soft(const BusChoice &bus) {
  Serial.printf("\nBUS probe: ILI9341 soft %s\n", bus.name);
  Adafruit_ILI9341 tft(TFT_CS, TFT_DC, bus.mosi, bus.sclk, TFT_RST);
  tft.begin(1000000UL);
  tft.setRotation(0);
  drawCommon(tft, "ILI9341 soft", bus.name, 240, 320, ILI9341_RED);
  pulseLed(1);
  delay(1500);
  drawCommon(tft, "ILI9341 soft", bus.name, 240, 320, ILI9341_GREEN);
  delay(1500);
  drawCommon(tft, "ILI9341 soft", bus.name, 240, 320, ILI9341_BLUE);
  delay(1500);
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  Serial.begin(115200);
  delay(300);
  Serial.println();
  Serial.println("=== ESP32 TFT bus/SCK/MOSI sweep ===");
  Serial.println("Uses software SPI to test whether SCK/MOSI are swapped or labeled differently.");
  pulseLed(6);
}

void loop() {
  for (const auto &bus : buses) {
    probeST7789Soft(bus, SPI_MODE3);
    probeST7789Soft(bus, SPI_MODE0);
    probeILI9341Soft(bus);
    yield();
  }
  Serial.println("Bus sweep complete. Restarting in 5 seconds.");
  delay(5000);
}
