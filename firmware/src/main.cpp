#include <Arduino.h>
#include <LittleFS.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>
#include <new>
#include <math.h>

// ESP8266 NodeMCU + 1.28" 240x240 GC9A01 round TFT wiring:
// VCC -> 3V3, GND -> GND, SCL/SCK -> D5/GPIO14, SDA/MOSI -> D7/GPIO13
// CS -> D8/GPIO15, DC -> D2/GPIO4, RST -> D1/GPIO5
// Button: D4/GPIO2 -> button -> GND.
#define TFT_MOSI D7
#define TFT_SCLK D5
#define TFT_CS D8
#define TFT_DC D2
#define TFT_RST D1
#define BUTTON_PIN D4

static constexpr int16_t SCREEN_W = 240;
static constexpr int16_t SCREEN_H = 240;
static constexpr int16_t SCREEN_CENTER_X = SCREEN_W / 2;
static constexpr int16_t OVERVIEW_CENTER_Y = 112;
static constexpr int16_t NAV_CENTER_Y = 124;
static constexpr int16_t NAV_SAFE_TOP = 62;
static constexpr int16_t NAV_SAFE_BOTTOM = 200;
static constexpr int16_t NAV_SAFE_LEFT = 16;
static constexpr int16_t NAV_SAFE_RIGHT = SCREEN_W - NAV_SAFE_LEFT;
static constexpr int16_t NAV_HALF_WIDTH_PIXELS =
    (NAV_SAFE_RIGHT - NAV_SAFE_LEFT) / 2;
static constexpr uint16_t COORD_MAX = 65535;
static constexpr uint8_t MAX_PLACES = 16;
static constexpr uint32_t HOLD_TIME_MS = 3000;
static constexpr uint32_t DEBOUNCE_MS = 35;
static constexpr uint16_t MARKER_FRAME_DELAY_MS = 14;
static constexpr float PI_F = 3.14159265358979323846f;

// High-contrast dark map palette in RGB565.
// Static frames show every road class. Animation frames temporarily keep only
// the stronger road classes so movement stays responsive.
static constexpr uint16_t COLOR_MAP_BG = 0x0083;       // deep blue-black
static constexpr uint16_t COLOR_MAP_BG_DARK = 0x0042;  // darker overview
static constexpr uint16_t COLOR_ROAD_MAJOR = 0xFFDF;   // near white
static constexpr uint16_t COLOR_ROAD_MEDIUM = 0xBE9D;  // pale blue-grey
static constexpr uint16_t COLOR_ROAD_MINOR = 0x7497;   // medium steel blue
static constexpr uint16_t COLOR_ROAD_SMALL = 0x3AEF;   // visible dark blue
static constexpr uint16_t COLOR_ROUTE = 0x1D3F;        // bright navigation blue
static constexpr uint16_t COLOR_ROUTE_PAST = 0x3B71;   // muted completed route
static constexpr uint16_t COLOR_NAVY = 0x0149;         // panel navy
static constexpr uint16_t COLOR_GREEN = 0x26A9;
static constexpr uint16_t COLOR_RED = 0xE8E4;
static constexpr uint16_t COLOR_YELLOW = 0xFE40;
static constexpr uint16_t COLOR_WHITE = 0xFFFF;
static constexpr uint16_t COLOR_BLACK = 0x0000;
static constexpr uint16_t COLOR_TEXT_DARK = 0x1105;
static constexpr uint16_t COLOR_PANEL = 0xF7DF;
static constexpr uint16_t COLOR_HOLD_TRACK = 0x1147;
static constexpr uint16_t COLOR_HOLD_FILL = 0xFEA7;
static constexpr uint16_t COLOR_HOLD_GLOW = 0xFF94;

Adafruit_GC9A01A tft(TFT_CS, TFT_DC, TFT_RST);

#pragma pack(push, 1)
struct MapHeader {
  char magic[4];
  uint16_t version;
  uint16_t flags;
  uint32_t segmentCount;
};

struct SegmentHeader {
  uint16_t pointCount;
  uint8_t roadClass;
  uint8_t flags;
};

struct PackedPoint {
  uint16_t x;
  uint16_t y;
};

struct PlacesHeader {
  char magic[4];
  uint16_t version;
  uint16_t flags;
  uint32_t placeCount;
};

struct PlaceRecord {
  uint16_t x;
  uint16_t y;
  char name[24];
  uint32_t reserved;
};

struct RoutesHeader {
  char magic[4];
  uint16_t version;
  uint16_t placeCount;
  uint16_t routeCount;
  uint16_t reserved;
  uint32_t directoryBytes;
};

struct RouteDirectoryEntry {
  uint8_t source;
  uint8_t target;
  uint16_t pointCount;
  uint16_t stepCount;
  uint16_t reserved;
  uint32_t lengthMeters;
  uint32_t dataOffset;
};

struct NavStep {
  uint16_t pointIndex;
  uint16_t distanceFromPreviousM;
  int16_t turnAngleDeg;
  uint8_t maneuver;
  uint8_t reserved;
};
#pragma pack(pop)

static_assert(sizeof(PlaceRecord) == 32, "PlaceRecord binary layout mismatch");
static_assert(sizeof(RouteDirectoryEntry) == 16, "RouteDirectoryEntry layout mismatch");
static_assert(sizeof(NavStep) == 8, "NavStep binary layout mismatch");

enum Maneuver : uint8_t {
  MANEUVER_START = 0,
  MANEUVER_STRAIGHT = 1,
  MANEUVER_LEFT = 2,
  MANEUVER_RIGHT = 3,
  MANEUVER_ARRIVE = 4,
  MANEUVER_UTURN = 5,
};

enum AppMode : uint8_t {
  MODE_SELECT_START,
  MODE_SELECT_END,
  MODE_NAVIGATING,
  MODE_ARRIVED,
  MODE_ERROR,
};

struct ViewState {
  float centerX;
  float centerY;
  float heading;
  float scale;
  int16_t screenCenterX;
  int16_t screenCenterY;
  uint8_t maxRoadClass;
};

struct RoutePosition {
  float x;
  float y;
  float heading;
  uint16_t basePointIndex;
};

static AppMode appMode = MODE_SELECT_START;
static PlaceRecord places[MAX_PLACES]{};
static uint8_t placeCount = 0;
static uint8_t highlightedPlace = 0;
static uint8_t startPlace = 0;
static uint8_t endPlace = 1;

static PackedPoint *routePoints = nullptr;
static NavStep *routeSteps = nullptr;
static uint16_t routePointCount = 0;
static uint16_t routeStepCount = 0;
static uint32_t routeLengthMeters = 0;
static uint16_t currentStep = 0;
static float smoothedHeading = PI_F / 2.0f;

// Debounced button state.
static bool lastRawPressed = false;
static bool stablePressed = false;
static uint32_t rawChangedAt = 0;
static uint32_t pressStartedAt = 0;
static bool longActionHandled = false;
static int16_t lastHoldPixelWidth = -1;

static void drawMovingArrow(int16_t x, int16_t y, float relativeHeading);

static bool readExact(File &file, void *destination, size_t size) {
  return static_cast<size_t>(file.read(reinterpret_cast<uint8_t *>(destination), size)) == size;
}

static bool magicEquals(const char actual[4], const char expected[5]) {
  return actual[0] == expected[0] && actual[1] == expected[1] &&
         actual[2] == expected[2] && actual[3] == expected[3];
}

static float clampFloat(float value, float minimum, float maximum) {
  if (value < minimum) return minimum;
  if (value > maximum) return maximum;
  return value;
}

static float smoothStep(float value) {
  value = clampFloat(value, 0.0f, 1.0f);
  return value * value * (3.0f - 2.0f * value);
}

static float smootherStep(float value) {
  value = clampFloat(value, 0.0f, 1.0f);
  return value * value * value * (value * (value * 6.0f - 15.0f) + 10.0f);
}

static float normalizeAngle(float angle) {
  while (angle <= -PI_F) angle += 2.0f * PI_F;
  while (angle > PI_F) angle -= 2.0f * PI_F;
  return angle;
}

static float lerpAngle(float from, float to, float amount) {
  return from + normalizeAngle(to - from) * amount;
}

static float pointDistance(const PackedPoint &a, const PackedPoint &b) {
  const float dx = static_cast<float>(b.x) - static_cast<float>(a.x);
  const float dy = static_cast<float>(b.y) - static_cast<float>(a.y);
  return sqrtf(dx * dx + dy * dy);
}

static void freeRoute() {
  delete[] routePoints;
  delete[] routeSteps;
  routePoints = nullptr;
  routeSteps = nullptr;
  routePointCount = 0;
  routeStepCount = 0;
  routeLengthMeters = 0;
  currentStep = 0;
}

static void textCentered(const char *text, int16_t centerX, int16_t y,
                         uint8_t size, uint16_t color) {
  tft.setTextSize(size);
  tft.setTextColor(color);
  tft.setTextWrap(false);
  int16_t x1 = 0;
  int16_t y1 = 0;
  uint16_t width = 0;
  uint16_t height = 0;
  tft.getTextBounds(text, 0, y, &x1, &y1, &width, &height);
  tft.setCursor(centerX - static_cast<int16_t>(width / 2), y);
  tft.print(text);
}

static void textCenteredOutlined(const char *text, int16_t centerX, int16_t y,
                                 uint8_t size, uint16_t textColor,
                                 uint16_t outlineColor) {
  tft.setTextSize(size);
  tft.setTextWrap(false);
  int16_t x1 = 0;
  int16_t y1 = 0;
  uint16_t width = 0;
  uint16_t height = 0;
  tft.getTextBounds(text, 0, y, &x1, &y1, &width, &height);
  const int16_t x = centerX - static_cast<int16_t>(width / 2);

  tft.setTextColor(outlineColor);
  tft.setCursor(x - 1, y);
  tft.print(text);
  tft.setCursor(x + 1, y);
  tft.print(text);
  tft.setCursor(x, y - 1);
  tft.print(text);
  tft.setCursor(x, y + 1);
  tft.print(text);

  tft.setTextColor(textColor);
  tft.setCursor(x, y);
  tft.print(text);
}

static void formatDistance(uint32_t meters, char *buffer, size_t size) {
  if (meters >= 1000) {
    const uint32_t tenths = (meters + 50) / 100;
    snprintf(buffer, size, "%lu.%lu km",
             static_cast<unsigned long>(tenths / 10),
             static_cast<unsigned long>(tenths % 10));
  } else {
    snprintf(buffer, size, "%lu m", static_cast<unsigned long>(meters));
  }
}

static uint16_t roadColor(uint8_t roadClass) {
  if (roadClass <= 1) return COLOR_ROAD_MAJOR;
  if (roadClass == 2) return COLOR_ROAD_MEDIUM;
  if (roadClass <= 4) return COLOR_ROAD_MINOR;
  return COLOR_ROAD_SMALL;
}

static void drawThickLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1,
                          uint16_t color, uint8_t thickness) {
  if (thickness <= 1) {
    tft.drawLine(x0, y0, x1, y1, color);
    return;
  }
  const int16_t dx = abs(x1 - x0);
  const int16_t dy = abs(y1 - y0);
  const int8_t half = static_cast<int8_t>(thickness / 2);
  if (dx >= dy) {
    for (int8_t offset = -half; offset <= half; ++offset) {
      tft.drawLine(x0, y0 + offset, x1, y1 + offset, color);
    }
  } else {
    for (int8_t offset = -half; offset <= half; ++offset) {
      tft.drawLine(x0 + offset, y0, x1 + offset, y1, color);
    }
  }
}

static bool transformPoint(const PackedPoint &point, const ViewState &view,
                           int16_t &screenX, int16_t &screenY) {
  const float dx = static_cast<float>(point.x) - view.centerX;
  const float dy = static_cast<float>(point.y) - view.centerY;
  const float forwardX = cosf(view.heading);
  const float forwardY = sinf(view.heading);
  const float rightX = forwardY;
  const float rightY = -forwardX;
  const float right = dx * rightX + dy * rightY;
  const float forward = dx * forwardX + dy * forwardY;
  const float sx = static_cast<float>(view.screenCenterX) + right * view.scale;
  const float sy = static_cast<float>(view.screenCenterY) - forward * view.scale;
  if (sx < -5000.0f || sx > 5000.0f || sy < -5000.0f || sy > 5000.0f) {
    return false;
  }
  screenX = static_cast<int16_t>(sx);
  screenY = static_cast<int16_t>(sy);
  return true;
}

static bool triviallyOutside(int16_t x0, int16_t y0, int16_t x1, int16_t y1) {
  constexpr int16_t PAD = 12;
  if (x0 < -PAD && x1 < -PAD) return true;
  if (x0 > SCREEN_W + PAD && x1 > SCREEN_W + PAD) return true;
  if (y0 < -PAD && y1 < -PAD) return true;
  if (y0 > SCREEN_H + PAD && y1 > SCREEN_H + PAD) return true;
  return false;
}

static bool drawMapViewport(const ViewState &view, bool fastFrame) {
  File file = LittleFS.open("/map.bin", "r");
  if (!file) {
    Serial.println("Cannot open /map.bin");
    return false;
  }

  MapHeader header{};
  if (!readExact(file, &header, sizeof(header)) || !magicEquals(header.magic, "MP01")) {
    Serial.println("Invalid map.bin header");
    file.close();
    return false;
  }

  // During camera movement only render major/medium roads. The full road
  // hierarchy is restored immediately when the camera reaches the next step.
  const uint8_t effectiveMaxClass = fastFrame
                                        ? (view.maxRoadClass < 2 ? view.maxRoadClass : 2)
                                        : view.maxRoadClass;

  for (uint32_t segmentIndex = 0; segmentIndex < header.segmentCount; ++segmentIndex) {
    SegmentHeader segment{};
    if (!readExact(file, &segment, sizeof(segment))) {
      file.close();
      return false;
    }
    if (segment.pointCount == 0) continue;

    PackedPoint previous{};
    if (!readExact(file, &previous, sizeof(previous))) {
      file.close();
      return false;
    }

    const bool shouldDraw = segment.roadClass <= effectiveMaxClass;
    const uint16_t color = roadColor(segment.roadClass);
    uint8_t thickness = 1;
    if (segment.roadClass <= 1) thickness = fastFrame ? 2 : 3;
    else if (!fastFrame && segment.roadClass == 2) thickness = 2;

    for (uint16_t pointIndex = 1; pointIndex < segment.pointCount; ++pointIndex) {
      PackedPoint current{};
      if (!readExact(file, &current, sizeof(current))) {
        file.close();
        return false;
      }
      if (shouldDraw) {
        int16_t x0, y0, x1, y1;
        if (transformPoint(previous, view, x0, y0) &&
            transformPoint(current, view, x1, y1) &&
            !triviallyOutside(x0, y0, x1, y1)) {
          drawThickLine(x0, y0, x1, y1, color, thickness);
        }
      }
      previous = current;
    }

    if ((segmentIndex & 0x7F) == 0) yield();
  }

  file.close();
  return true;
}

static ViewState overviewView() {
  ViewState view{};
  view.centerX = COORD_MAX / 2.0f;
  view.centerY = COORD_MAX / 2.0f;
  view.heading = PI_F / 2.0f;  // north up
  view.scale = 110.0f / (COORD_MAX / 2.0f);
  view.screenCenterX = SCREEN_CENTER_X;
  view.screenCenterY = OVERVIEW_CENTER_Y;
  view.maxRoadClass = 5;
  return view;
}

static void drawPlaceMarker(const ViewState &view, uint8_t index,
                            uint16_t fillColor, uint16_t outlineColor,
                            uint8_t radius) {
  PackedPoint point{places[index].x, places[index].y};
  int16_t x = 0;
  int16_t y = 0;
  if (!transformPoint(point, view, x, y)) return;
  if (x < -10 || x > SCREEN_W + 10 || y < -10 || y > SCREEN_H + 10) return;
  tft.fillCircle(x, y, radius, fillColor);
  tft.drawCircle(x, y, radius + 1, outlineColor);
  char number[4];
  snprintf(number, sizeof(number), "%u", static_cast<unsigned>(index + 1));
  textCentered(number, x, y - 3, 1, fillColor == COLOR_WHITE ? COLOR_TEXT_DARK : COLOR_WHITE);
}

static void drawRoutePolyline(const ViewState &view, uint16_t currentPointIndex,
                              bool previewOnly, bool fastFrame = false) {
  if (!routePoints || routePointCount < 2) return;

  // White casing for the active route gives a Google-Maps-like separation from roads.
  if (!previewOnly && !fastFrame) {
    for (uint16_t i = currentPointIndex + 1; i < routePointCount; ++i) {
      int16_t x0, y0, x1, y1;
      if (transformPoint(routePoints[i - 1], view, x0, y0) &&
          transformPoint(routePoints[i], view, x1, y1) &&
          !triviallyOutside(x0, y0, x1, y1)) {
        drawThickLine(x0, y0, x1, y1, COLOR_WHITE, 7);
      }
    }
  }

  for (uint16_t i = 1; i < routePointCount; ++i) {
    int16_t x0, y0, x1, y1;
    if (!transformPoint(routePoints[i - 1], view, x0, y0) ||
        !transformPoint(routePoints[i], view, x1, y1) ||
        triviallyOutside(x0, y0, x1, y1)) {
      continue;
    }
    if (previewOnly) {
      drawThickLine(x0, y0, x1, y1, COLOR_ROUTE, 3);
    } else if (i <= currentPointIndex) {
      drawThickLine(x0, y0, x1, y1, COLOR_ROUTE_PAST, fastFrame ? 1 : 3);
    } else {
      drawThickLine(x0, y0, x1, y1, COLOR_ROUTE, fastFrame ? 3 : 4);
    }
  }
}

static bool loadPlaces() {
  File file = LittleFS.open("/places.bin", "r");
  if (!file) {
    Serial.println("Cannot open /places.bin");
    return false;
  }
  PlacesHeader header{};
  if (!readExact(file, &header, sizeof(header)) || !magicEquals(header.magic, "PL01")) {
    Serial.println("Invalid places.bin header");
    file.close();
    return false;
  }
  if (header.placeCount < 2 || header.placeCount > MAX_PLACES) {
    Serial.printf("Unsupported place count: %lu\n", static_cast<unsigned long>(header.placeCount));
    file.close();
    return false;
  }
  placeCount = static_cast<uint8_t>(header.placeCount);
  for (uint8_t i = 0; i < placeCount; ++i) {
    if (!readExact(file, &places[i], sizeof(PlaceRecord))) {
      file.close();
      return false;
    }
    places[i].name[sizeof(places[i].name) - 1] = '\0';
  }
  file.close();
  Serial.printf("Places loaded: %u\n", placeCount);
  return true;
}

static bool loadRoute(uint8_t source, uint8_t target) {
  if (source == target) return false;

  File file = LittleFS.open("/routes.bin", "r");
  if (!file) {
    Serial.println("Cannot open /routes.bin");
    return false;
  }

  RoutesHeader header{};
  if (!readExact(file, &header, sizeof(header)) || !magicEquals(header.magic, "RS01")) {
    Serial.println("Invalid routes.bin header");
    file.close();
    return false;
  }

  RouteDirectoryEntry found{};
  bool matched = false;
  for (uint16_t i = 0; i < header.routeCount; ++i) {
    RouteDirectoryEntry entry{};
    if (!readExact(file, &entry, sizeof(entry))) {
      file.close();
      return false;
    }
    if (entry.source == source && entry.target == target) {
      found = entry;
      matched = true;
      break;
    }
  }

  if (!matched || found.pointCount < 2 || found.stepCount < 2) {
    Serial.printf("Route %u -> %u not found\n", source, target);
    file.close();
    return false;
  }

  PackedPoint *newPoints = new (std::nothrow) PackedPoint[found.pointCount];
  NavStep *newSteps = new (std::nothrow) NavStep[found.stepCount];
  if (!newPoints || !newSteps) {
    delete[] newPoints;
    delete[] newSteps;
    Serial.println("Not enough RAM for selected route");
    file.close();
    return false;
  }

  if (!file.seek(found.dataOffset, SeekSet) ||
      !readExact(file, newPoints, sizeof(PackedPoint) * found.pointCount) ||
      !readExact(file, newSteps, sizeof(NavStep) * found.stepCount)) {
    delete[] newPoints;
    delete[] newSteps;
    Serial.println("Cannot read selected route block");
    file.close();
    return false;
  }
  file.close();

  for (uint16_t i = 0; i < found.stepCount; ++i) {
    if (newSteps[i].pointIndex >= found.pointCount) {
      delete[] newPoints;
      delete[] newSteps;
      Serial.println("Invalid navigation step index");
      return false;
    }
  }

  freeRoute();
  routePoints = newPoints;
  routeSteps = newSteps;
  routePointCount = found.pointCount;
  routeStepCount = found.stepCount;
  routeLengthMeters = found.lengthMeters;
  currentStep = 0;

  Serial.printf("Route %u -> %u: %u points, %u steps, %lu m\n",
                source, target, routePointCount, routeStepCount,
                static_cast<unsigned long>(routeLengthMeters));
  return true;
}

static void drawHoldProgress(uint32_t elapsedMs) {
  // Wide, bright progress pill near the bottom of the round display.
  const int16_t x = 40;
  const int16_t y = 224;
  const int16_t width = 160;
  const int16_t height = 8;
  const int16_t usableWidth = width - 4;
  const uint32_t clampedElapsed = min(elapsedMs, HOLD_TIME_MS);
  const int16_t innerWidth = static_cast<int16_t>(
      (static_cast<uint32_t>(usableWidth) * clampedElapsed) / HOLD_TIME_MS);
  if (innerWidth == lastHoldPixelWidth) return;
  lastHoldPixelWidth = innerWidth;

  tft.fillRoundRect(x - 1, y - 1, width + 2, height + 2, 6, COLOR_HOLD_GLOW);
  tft.fillRoundRect(x, y, width, height, 5, COLOR_HOLD_TRACK);
  if (innerWidth > 0) {
    const uint16_t fillColor = clampedElapsed >= (HOLD_TIME_MS * 3UL) / 4UL
                                   ? COLOR_GREEN
                                   : COLOR_HOLD_FILL;
    tft.fillRoundRect(x + 2, y + 2, innerWidth, height - 4, 3, fillColor);
    const int16_t capCandidate = x + 2 + innerWidth;
    const int16_t capX = capCandidate < x + width - 3 ? capCandidate : x + width - 3;
    tft.fillCircle(capX, y + height / 2, 2, COLOR_WHITE);
  }
}

static void resetHoldProgress() {
  lastHoldPixelWidth = -1;
  drawHoldProgress(0);
}

static void renderSelection() {
  const ViewState view = overviewView();
  tft.fillScreen(COLOR_MAP_BG_DARK);
  if (!drawMapViewport(view, false)) return;

  if (appMode == MODE_SELECT_END && routePoints) {
    drawRoutePolyline(view, 0, true);
  }

  for (uint8_t i = 0; i < placeCount; ++i) {
    uint16_t fill = COLOR_WHITE;
    uint16_t outline = COLOR_NAVY;
    uint8_t radius = 5;
    if (appMode == MODE_SELECT_END && i == startPlace) {
      fill = COLOR_GREEN;
      outline = COLOR_WHITE;
      radius = 7;
    }
    if (i == highlightedPlace) {
      fill = appMode == MODE_SELECT_START ? COLOR_ROUTE : COLOR_RED;
      outline = COLOR_WHITE;
      radius = 8;
    }
    drawPlaceMarker(view, i, fill, outline, radius);
  }

  // Small floating chips keep the road network visible on the round display.
  tft.fillRoundRect(55, 11, 130, 22, 10, COLOR_NAVY);
  tft.drawRoundRect(55, 11, 130, 22, 10, COLOR_ROUTE);
  textCentered(appMode == MODE_SELECT_START ? "CHON DIEM DI" : "CHON DIEM DEN",
               SCREEN_CENTER_X, 19, 1, COLOR_WHITE);

  char indexText[16];
  snprintf(indexText, sizeof(indexText), "DIEM %u/%u",
           static_cast<unsigned>(highlightedPlace + 1),
           static_cast<unsigned>(placeCount));
  textCenteredOutlined(indexText, SCREEN_CENTER_X, 156, 1, COLOR_WHITE, COLOR_BLACK);

  tft.fillRoundRect(25, 170, 190, 23, 11, COLOR_NAVY);
  tft.drawRoundRect(25, 170, 190, 23, 11,
                    appMode == MODE_SELECT_START ? COLOR_ROUTE : COLOR_RED);
  textCentered(places[highlightedPlace].name, SCREEN_CENTER_X, 178, 1, COLOR_WHITE);

  textCenteredOutlined("Nhan: doi diem", SCREEN_CENTER_X, 202, 1, COLOR_WHITE, COLOR_BLACK);
  textCenteredOutlined("Giu 3s: xac nhan", SCREEN_CENTER_X, 214, 1, COLOR_HOLD_FILL, COLOR_BLACK);
  resetHoldProgress();
  tft.drawRoundRect(2, 2, SCREEN_W - 4, SCREEN_H - 4, 8, COLOR_WHITE);
}

static float headingAtPoint(uint16_t index) {
  if (!routePoints || routePointCount < 2) return PI_F / 2.0f;
  uint16_t next = index;
  while (next + 1 < routePointCount) {
    ++next;
    const float dx = static_cast<float>(routePoints[next].x) - routePoints[index].x;
    const float dy = static_cast<float>(routePoints[next].y) - routePoints[index].y;
    if (fabsf(dx) + fabsf(dy) > 0.5f) return atan2f(dy, dx);
  }
  if (index > 0) {
    const float dx = static_cast<float>(routePoints[index].x) - routePoints[index - 1].x;
    const float dy = static_cast<float>(routePoints[index].y) - routePoints[index - 1].y;
    return atan2f(dy, dx);
  }
  return PI_F / 2.0f;
}

static float headingBeforePoint(uint16_t index) {
  if (!routePoints || routePointCount < 2) return PI_F / 2.0f;
  if (index >= routePointCount) index = routePointCount - 1;
  uint16_t previous = index;
  while (previous > 0) {
    --previous;
    const float dx = static_cast<float>(routePoints[index].x) - routePoints[previous].x;
    const float dy = static_cast<float>(routePoints[index].y) - routePoints[previous].y;
    if (fabsf(dx) + fabsf(dy) > 0.5f) return atan2f(dy, dx);
  }
  return headingAtPoint(index);
}

static uint16_t previewEndForStep(uint16_t stepIndex, uint16_t endIndex,
                                  float currentLegLength) {
  if (!routeSteps || stepIndex + 2 >= routeStepCount) return endIndex;
  const uint16_t nextEnd = routeSteps[stepIndex + 2].pointIndex;
  if (nextEnd <= endIndex) return endIndex;

  const float previewLimit = clampFloat(currentLegLength * 0.42f, 650.0f, 2600.0f);
  float walked = 0.0f;
  uint16_t previewEnd = endIndex;
  for (uint16_t i = endIndex + 1; i <= nextEnd; ++i) {
    walked += pointDistance(routePoints[i - 1], routePoints[i]);
    previewEnd = i;
    if (walked >= previewLimit) break;
  }
  return previewEnd;
}

static ViewState fittedTurnView(uint16_t startIndex, uint16_t endIndex,
                                uint16_t previewEndIndex,
                                float incomingHeading,
                                float outgoingHeading) {
  ViewState view{};
  const float turnAmount = fabsf(normalizeAngle(outgoingHeading - incomingHeading));
  const float blend = clampFloat(turnAmount / PI_F, 0.0f, 1.0f);
  // Use the bisector for turns so both the incoming road and outgoing branch
  // remain visible. Straight legs stay aligned with the travel direction.
  view.heading = lerpAngle(incomingHeading, outgoingHeading, 0.46f * blend);

  const float forwardX = cosf(view.heading);
  const float forwardY = sinf(view.heading);
  const float rightX = forwardY;
  const float rightY = -forwardX;

  float minRight = 1.0e9f;
  float maxRight = -1.0e9f;
  float minForward = 1.0e9f;
  float maxForward = -1.0e9f;
  for (uint16_t i = startIndex; i <= previewEndIndex; ++i) {
    const float x = routePoints[i].x;
    const float y = routePoints[i].y;
    const float right = x * rightX + y * rightY;
    const float forward = x * forwardX + y * forwardY;
    if (right < minRight) minRight = right;
    if (right > maxRight) maxRight = right;
    if (forward < minForward) minForward = forward;
    if (forward > maxForward) maxForward = forward;
  }

  // Give the route breathing room and keep the starting position slightly
  // lower than centre, leaving visible space for the upcoming turn.
  const float rightPadding = 420.0f;
  const float forwardPadding = 520.0f;
  minRight -= rightPadding;
  maxRight += rightPadding;
  minForward -= forwardPadding;
  maxForward += forwardPadding;

  const float forwardRange = maxForward - minForward;
  const float centerRight = (minRight + maxRight) * 0.5f;
  const float centerForward = minForward + forwardRange * 0.54f;

  view.screenCenterX = SCREEN_CENTER_X;
  view.screenCenterY = NAV_CENTER_Y;

  const float rightExtent = fmaxf(centerRight - minRight, maxRight - centerRight);
  const float topExtent = maxForward - centerForward;
  const float bottomExtent = centerForward - minForward;
  const float leftPixels = static_cast<float>(view.screenCenterX - NAV_SAFE_LEFT);
  const float rightPixels = static_cast<float>(NAV_SAFE_RIGHT - view.screenCenterX);
  const float topPixels = static_cast<float>(view.screenCenterY - NAV_SAFE_TOP);
  const float bottomPixels = static_cast<float>(NAV_SAFE_BOTTOM - view.screenCenterY);

  float scale = 0.068f;
  if (rightExtent > 1.0f) scale = fminf(scale, fminf(leftPixels, rightPixels) / rightExtent);
  if (topExtent > 1.0f) scale = fminf(scale, topPixels / topExtent);
  if (bottomExtent > 1.0f) scale = fminf(scale, bottomPixels / bottomExtent);
  view.scale = clampFloat(scale * 0.92f, 0.0075f, 0.055f);

  // Convert the right/forward camera-space centre back to map coordinates.
  view.centerX = centerRight * rightX + centerForward * forwardX;
  view.centerY = centerRight * rightY + centerForward * forwardY;

  const float effectiveSpan = NAV_HALF_WIDTH_PIXELS / view.scale;
  if (effectiveSpan > 8000.0f) view.maxRoadClass = 3;
  else if (effectiveSpan > 4800.0f) view.maxRoadClass = 4;
  else view.maxRoadClass = 5;
  return view;
}

static float viewSpanForStep(uint16_t stepIndex) {
  if (!routeSteps || routeStepCount < 2) return 8000.0f;
  if (stepIndex >= routeStepCount - 1) stepIndex = routeStepCount - 2;
  const uint16_t fromIndex = routeSteps[stepIndex].pointIndex;
  const uint16_t toIndex = routeSteps[stepIndex + 1].pointIndex;
  float worldLength = 0.0f;
  for (uint16_t i = fromIndex + 1; i <= toIndex; ++i) {
    worldLength += pointDistance(routePoints[i - 1], routePoints[i]);
  }
  float span = worldLength * 0.72f + 1200.0f;
  const uint8_t nextManeuver = routeSteps[stepIndex + 1].maneuver;
  if (nextManeuver == MANEUVER_LEFT || nextManeuver == MANEUVER_RIGHT ||
      nextManeuver == MANEUVER_UTURN) {
    span *= 0.82f;
  }
  return clampFloat(span, 1700.0f, 10500.0f);
}

static ViewState navigationView(const RoutePosition &position, float span,
                                bool fastFrame) {
  ViewState view{};
  const float lookAhead = span * 0.20f;
  const float directionX = cosf(position.heading);
  const float directionY = sinf(position.heading);
  view.centerX = position.x + directionX * lookAhead;
  view.centerY = position.y + directionY * lookAhead;
  view.heading = position.heading;
  view.scale = static_cast<float>(NAV_HALF_WIDTH_PIXELS - 2) / span;
  view.screenCenterX = SCREEN_CENTER_X;
  view.screenCenterY = NAV_CENTER_Y;
  if (span > 8000.0f) view.maxRoadClass = 3;
  else if (span > 4800.0f) view.maxRoadClass = 4;
  else view.maxRoadClass = 5;
  if (fastFrame && view.maxRoadClass > 3) view.maxRoadClass--;
  return view;
}

static const char *maneuverText(uint8_t maneuver) {
  switch (maneuver) {
    case MANEUVER_LEFT: return "RE TRAI";
    case MANEUVER_RIGHT: return "RE PHAI";
    case MANEUVER_UTURN: return "QUAY DAU";
    case MANEUVER_ARRIVE: return "DEN NOI";
    case MANEUVER_STRAIGHT: return "DI THANG";
    default: return "BAT DAU";
  }
}

static void drawTurnIcon(int16_t centerX, int16_t centerY, uint8_t maneuver) {
  const uint16_t color = COLOR_WHITE;
  if (maneuver == MANEUVER_LEFT) {
    drawThickLine(centerX + 9, centerY + 15, centerX + 9, centerY - 2, color, 3);
    drawThickLine(centerX + 9, centerY - 2, centerX - 8, centerY - 2, color, 3);
    tft.fillTriangle(centerX - 12, centerY - 2, centerX - 4, centerY - 8,
                     centerX - 4, centerY + 4, color);
  } else if (maneuver == MANEUVER_RIGHT) {
    drawThickLine(centerX - 9, centerY + 15, centerX - 9, centerY - 2, color, 3);
    drawThickLine(centerX - 9, centerY - 2, centerX + 8, centerY - 2, color, 3);
    tft.fillTriangle(centerX + 12, centerY - 2, centerX + 4, centerY - 8,
                     centerX + 4, centerY + 4, color);
  } else if (maneuver == MANEUVER_UTURN) {
    tft.drawCircle(centerX, centerY, 10, color);
    tft.fillTriangle(centerX - 12, centerY - 6, centerX - 4, centerY - 12,
                     centerX - 4, centerY, color);
    tft.fillRect(centerX + 7, centerY, 4, 16, color);
  } else if (maneuver == MANEUVER_ARRIVE) {
    tft.drawCircle(centerX, centerY, 12, color);
    tft.fillCircle(centerX, centerY, 5, color);
  } else {
    drawThickLine(centerX, centerY + 15, centerX, centerY - 8, color, 3);
    tft.fillTriangle(centerX, centerY - 15, centerX - 7, centerY - 5,
                     centerX + 7, centerY - 5, color);
  }
}

static void drawNavigationPanel(uint16_t stepIndex, uint32_t remainingMeters) {
  uint8_t maneuver = MANEUVER_ARRIVE;
  if (stepIndex + 1 < routeStepCount) maneuver = routeSteps[stepIndex + 1].maneuver;

  tft.fillRoundRect(52, 12, 136, 58, 15, COLOR_NAVY);
  drawTurnIcon(82, 41, maneuver);
  textCentered(maneuverText(maneuver), 139, 23, 1, COLOR_WHITE);
  char distance[18];
  formatDistance(remainingMeters, distance, sizeof(distance));
  textCentered(distance, 139, 41, 2, COLOR_WHITE);
}

static void drawCurrentArrow(int16_t x, int16_t y) {
  tft.fillCircle(x, y, 10, COLOR_WHITE);
  tft.drawCircle(x, y, 11, COLOR_NAVY);
  tft.fillTriangle(x, y - 9, x - 6, y + 7, x + 6, y + 7, COLOR_ROUTE);
}

static void drawDestinationMarker(const ViewState &view) {
  PackedPoint destination{places[endPlace].x, places[endPlace].y};
  int16_t x, y;
  if (!transformPoint(destination, view, x, y)) return;
  if (x < -10 || x > SCREEN_W + 10 || y < -10 || y > SCREEN_H + 10) return;
  tft.fillCircle(x, y, 7, COLOR_RED);
  tft.drawCircle(x, y, 9, COLOR_WHITE);
  textCentered("B", x, y - 3, 1, COLOR_WHITE);
}

static void drawBottomNavigationChip(uint16_t stepIndex) {
  tft.fillRoundRect(18, 203, 204, 24, 11, COLOR_PANEL);
  tft.drawRoundRect(18, 203, 204, 24, 11, COLOR_NAVY);
  char stepText[18];
  const uint16_t legs = routeStepCount > 0 ? routeStepCount - 1 : 0;
  snprintf(stepText, sizeof(stepText), "%u/%u",
           static_cast<unsigned>((stepIndex + 1 < legs) ? stepIndex + 1 : legs),
           static_cast<unsigned>(legs));
  tft.setTextColor(COLOR_NAVY);
  tft.setTextSize(1);
  tft.setCursor(29, 211);
  tft.print(stepText);

  char destination[20];
  strncpy(destination, places[endPlace].name, sizeof(destination) - 1);
  destination[sizeof(destination) - 1] = '\0';
  textCentered(destination, 128, 211, 1, COLOR_TEXT_DARK);
}

static float routeLegWorldLength(uint16_t startIndex, uint16_t endIndex) {
  float total = 0.0f;
  for (uint16_t i = startIndex + 1; i <= endIndex; ++i) {
    total += pointDistance(routePoints[i - 1], routePoints[i]);
  }
  return total;
}

static RoutePosition routePositionAt(uint16_t startIndex, uint16_t endIndex,
                                     float progress, float totalLength) {
  RoutePosition result{};
  if (endIndex <= startIndex || totalLength <= 0.0f) {
    result.x = routePoints[startIndex].x;
    result.y = routePoints[startIndex].y;
    result.heading = headingAtPoint(startIndex);
    result.basePointIndex = startIndex;
    return result;
  }

  const float wanted = totalLength * clampFloat(progress, 0.0f, 1.0f);
  float walked = 0.0f;

  for (uint16_t i = startIndex + 1; i <= endIndex; ++i) {
    const float segment = pointDistance(routePoints[i - 1], routePoints[i]);
    if (walked + segment >= wanted || i == endIndex) {
      const float local = segment > 0.0f ? (wanted - walked) / segment : 0.0f;
      result.x = routePoints[i - 1].x +
                 (static_cast<float>(routePoints[i].x) - routePoints[i - 1].x) * local;
      result.y = routePoints[i - 1].y +
                 (static_cast<float>(routePoints[i].y) - routePoints[i - 1].y) * local;
      result.heading = atan2f(
          static_cast<float>(routePoints[i].y) - routePoints[i - 1].y,
          static_cast<float>(routePoints[i].x) - routePoints[i - 1].x);
      result.basePointIndex = i - 1;
      return result;
    }
    walked += segment;
  }

  result.x = routePoints[endIndex].x;
  result.y = routePoints[endIndex].y;
  result.heading = headingAtPoint(endIndex);
  result.basePointIndex = endIndex;
  return result;
}

static bool renderNavigationFrame(const RoutePosition &position,
                                  uint16_t stepIndex,
                                  uint32_t remainingMeters,
                                  float span,
                                  bool fastFrame) {
  const ViewState view = navigationView(position, span, fastFrame);
  tft.fillScreen(COLOR_MAP_BG);
  if (!drawMapViewport(view, fastFrame)) return false;
  drawRoutePolyline(view, position.basePointIndex, false, fastFrame);
  drawDestinationMarker(view);

  PackedPoint currentPoint{
      static_cast<uint16_t>(clampFloat(position.x, 0.0f, COORD_MAX)),
      static_cast<uint16_t>(clampFloat(position.y, 0.0f, COORD_MAX)),
  };
  int16_t markerX = SCREEN_CENTER_X;
  int16_t markerY = NAV_CENTER_Y + 13;
  transformPoint(currentPoint, view, markerX, markerY);
  drawCurrentArrow(markerX, markerY);

  drawNavigationPanel(stepIndex, remainingMeters);
  if (!fastFrame) drawBottomNavigationChip(stepIndex);
  tft.drawRoundRect(2, 2, SCREEN_W - 4, SCREEN_H - 4, 8,
                    fastFrame ? COLOR_ROAD_MEDIUM : COLOR_WHITE);
  return true;
}

static void renderNavigationStatic() {
  if (!routePoints || !routeSteps || currentStep >= routeStepCount) return;

  const uint16_t pointIndex = routeSteps[currentStep].pointIndex;
  if (currentStep + 1 >= routeStepCount) {
    RoutePosition position{};
    position.x = routePoints[pointIndex].x;
    position.y = routePoints[pointIndex].y;
    position.heading = headingAtPoint(pointIndex);
    position.basePointIndex = pointIndex;
    renderNavigationFrame(position, currentStep, 0,
                          viewSpanForStep(currentStep), false);
    resetHoldProgress();
    return;
  }

  const uint16_t endIndex = routeSteps[currentStep + 1].pointIndex;
  const float legWorldLength = routeLegWorldLength(pointIndex, endIndex);
  const float incomingHeading = headingAtPoint(pointIndex);
  const float outgoingHeading = headingAtPoint(endIndex);
  const uint16_t previewEndIndex = previewEndForStep(
      currentStep, endIndex, legWorldLength);
  const ViewState view = fittedTurnView(
      pointIndex, endIndex, previewEndIndex, incomingHeading, outgoingHeading);

  tft.fillScreen(COLOR_MAP_BG);
  if (!drawMapViewport(view, false)) return;
  drawRoutePolyline(view, pointIndex, false, false);
  drawDestinationMarker(view);

  int16_t markerX = SCREEN_CENTER_X;
  int16_t markerY = NAV_CENTER_Y + 13;
  transformPoint(routePoints[pointIndex], view, markerX, markerY);
  drawMovingArrow(
      markerX, markerY, normalizeAngle(incomingHeading - view.heading));

  const uint32_t distance = routeSteps[currentStep + 1].distanceFromPreviousM;
  drawNavigationPanel(currentStep, distance);
  drawBottomNavigationChip(currentStep);
  tft.drawRoundRect(2, 2, SCREEN_W - 4, SCREEN_H - 4, 8, COLOR_WHITE);
  smoothedHeading = incomingHeading;
  resetHoldProgress();
}

static void renderArrival() {
  if (routePoints && routePointCount > 0) {
    const uint16_t finalIndex = routePointCount - 1;
    RoutePosition position{};
    position.x = routePoints[finalIndex].x;
    position.y = routePoints[finalIndex].y;
    position.heading = headingAtPoint(finalIndex);
    position.basePointIndex = finalIndex;
    renderNavigationFrame(position, routeStepCount - 1, 0,
                          viewSpanForStep(routeStepCount - 1), false);
  } else {
    tft.fillScreen(COLOR_MAP_BG);
  }

  tft.fillRoundRect(31, 83, 178, 82, 20, COLOR_PANEL);
  tft.drawRoundRect(31, 83, 178, 82, 20, COLOR_GREEN);
  tft.fillCircle(SCREEN_CENTER_X, 106, 15, COLOR_GREEN);
  drawThickLine(112, 106, 118, 113, COLOR_WHITE, 3);
  drawThickLine(118, 113, 130, 98, COLOR_WHITE, 3);
  textCentered("DA DEN NOI", SCREEN_CENTER_X, 128, 2, COLOR_GREEN);
  textCentered(places[endPlace].name, SCREEN_CENTER_X, 151, 1, COLOR_TEXT_DARK);
  textCentered("Giu 3s de chon lai", SCREEN_CENTER_X, 214, 1, COLOR_WHITE);
  resetHoldProgress();
}

static void drawMovingArrow(int16_t x, int16_t y, float relativeHeading) {
  const float directionX = sinf(relativeHeading);
  const float directionY = -cosf(relativeHeading);
  const float sideX = -directionY;
  const float sideY = directionX;

  const int16_t tipX = static_cast<int16_t>(x + directionX * 10.0f);
  const int16_t tipY = static_cast<int16_t>(y + directionY * 10.0f);
  const float backX = x - directionX * 7.0f;
  const float backY = y - directionY * 7.0f;
  const int16_t leftX = static_cast<int16_t>(backX + sideX * 6.0f);
  const int16_t leftY = static_cast<int16_t>(backY + sideY * 6.0f);
  const int16_t rightX = static_cast<int16_t>(backX - sideX * 6.0f);
  const int16_t rightY = static_cast<int16_t>(backY - sideY * 6.0f);

  tft.fillCircle(x, y, 9, COLOR_WHITE);
  tft.drawCircle(x, y, 10, COLOR_NAVY);
  tft.fillTriangle(tipX, tipY, leftX, leftY, rightX, rightY, COLOR_ROUTE);
}

static void restoreRouteUnderArrow(const ViewState &view,
                                   uint16_t pointIndex,
                                   int16_t x, int16_t y) {
  // The arrow sits on the route, so only a tiny route patch must be restored.
  // Underlying road detail at this exact point is already covered by the route.
  tft.fillCircle(x, y, 12, COLOR_MAP_BG);

  const uint16_t firstSegment = pointIndex > 2 ? pointIndex - 2 : 1;
  const uint16_t lastSegmentCandidate = pointIndex + 3;
  const uint16_t lastSegment = lastSegmentCandidate < routePointCount
                                   ? lastSegmentCandidate
                                   : routePointCount - 1;

  for (uint16_t i = firstSegment; i <= lastSegment; ++i) {
    int16_t x0, y0, x1, y1;
    if (transformPoint(routePoints[i - 1], view, x0, y0) &&
        transformPoint(routePoints[i], view, x1, y1) &&
        !triviallyOutside(x0, y0, x1, y1)) {
      drawThickLine(x0, y0, x1, y1, COLOR_WHITE, 7);
    }
  }
  for (uint16_t i = firstSegment; i <= lastSegment; ++i) {
    int16_t x0, y0, x1, y1;
    if (transformPoint(routePoints[i - 1], view, x0, y0) &&
        transformPoint(routePoints[i], view, x1, y1) &&
        !triviallyOutside(x0, y0, x1, y1)) {
      drawThickLine(x0, y0, x1, y1,
                    i <= pointIndex ? COLOR_ROUTE_PAST : COLOR_ROUTE, 4);
    }
  }
}

static void animateToNextStep() {
  if (!routeSteps || currentStep + 1 >= routeStepCount) return;

  const uint16_t startIndex = routeSteps[currentStep].pointIndex;
  const uint16_t endIndex = routeSteps[currentStep + 1].pointIndex;
  const uint32_t legMeters = routeSteps[currentStep + 1].distanceFromPreviousM;
  const float legWorldLength = routeLegWorldLength(startIndex, endIndex);
  const float incomingHeading = headingAtPoint(startIndex);
  const float endIncomingHeading = headingBeforePoint(endIndex);
  const float outgoingHeading = headingAtPoint(endIndex);
  const uint16_t previewEndIndex = previewEndForStep(
      currentStep, endIndex, legWorldLength);

  // Render one adaptive camera view that contains the complete current leg and
  // a preview of the outgoing branch. This prevents the marker and bend from
  // leaving the portrait screen while avoiding full-map redraws per frame.
  const ViewState fixedView = fittedTurnView(
      startIndex, endIndex, previewEndIndex, incomingHeading, outgoingHeading);

  // The current static screen already uses this exact fitted view. Redraw only
  // the small HUD areas to clear the short-press progress bar; the map itself
  // remains untouched.
  drawNavigationPanel(currentStep, legMeters);
  drawBottomNavigationChip(currentStep);

  int16_t previousX = SCREEN_CENTER_X;
  int16_t previousY = NAV_CENTER_Y + 13;
  PackedPoint startPoint{routePoints[startIndex].x, routePoints[startIndex].y};
  transformPoint(startPoint, fixedView, previousX, previousY);
  uint16_t previousBaseIndex = startIndex;
  drawMovingArrow(previousX, previousY, normalizeAngle(incomingHeading - fixedView.heading));

  const uint32_t extraCandidate = legMeters / 260UL;
  const uint8_t extraFrames = static_cast<uint8_t>(extraCandidate < 8UL ? extraCandidate : 8UL);
  const uint8_t frameCount = static_cast<uint8_t>(16 + extraFrames);

  for (uint8_t frame = 1; frame <= frameCount; ++frame) {
    const float raw = static_cast<float>(frame) / frameCount;
    const float eased = smootherStep(raw);
    RoutePosition position = routePositionAt(
        startIndex, endIndex, eased, legWorldLength);

    // Begin rotating before the endpoint so the arrow visibly follows the
    // curve instead of reaching the turn and suddenly snapping direction.
    const float turnPhase = smoothStep((raw - 0.56f) / 0.44f);
    const float pathHeading = lerpAngle(position.heading, endIncomingHeading, turnPhase);
    position.heading = lerpAngle(pathHeading, outgoingHeading, turnPhase);

    PackedPoint currentPoint{
        static_cast<uint16_t>(clampFloat(position.x, 0.0f, COORD_MAX)),
        static_cast<uint16_t>(clampFloat(position.y, 0.0f, COORD_MAX)),
    };
    int16_t currentX = previousX;
    int16_t currentY = previousY;
    if (!transformPoint(currentPoint, fixedView, currentX, currentY)) continue;

    restoreRouteUnderArrow(
        fixedView, previousBaseIndex, previousX, previousY);
    drawThickLine(previousX, previousY, currentX, currentY, COLOR_WHITE, 7);
    drawThickLine(previousX, previousY, currentX, currentY, COLOR_ROUTE_PAST, 4);
    drawMovingArrow(
        currentX, currentY, normalizeAngle(position.heading - fixedView.heading));

    if ((frame & 1U) == 0U || frame == frameCount) {
      const uint32_t remaining = static_cast<uint32_t>(legMeters * (1.0f - eased));
      drawNavigationPanel(currentStep, remaining);
    }

    previousX = currentX;
    previousY = currentY;
    previousBaseIndex = position.basePointIndex;
    yield();
    delay(MARKER_FRAME_DELAY_MS);
  }

  // Hold the outgoing direction briefly. The next static render then switches
  // to its normal follow camera without a confusing direction snap.
  delay(45);
}

static void showError(const __FlashStringHelper *message) {
  appMode = MODE_ERROR;
  tft.fillScreen(COLOR_BLACK);
  textCentered("MAP ERROR", SCREEN_CENTER_X, 104, 2, COLOR_RED);
  tft.setTextColor(COLOR_WHITE);
  tft.setTextSize(1);
  tft.setCursor(28, 138);
  tft.println(message);
}

static uint8_t nextDestination(uint8_t current) {
  if (placeCount < 2) return 0;
  do {
    current = static_cast<uint8_t>((current + 1) % placeCount);
  } while (current == startPlace);
  return current;
}

static void beginSelection() {
  freeRoute();
  appMode = MODE_SELECT_START;
  highlightedPlace = 0;
  startPlace = 0;
  endPlace = placeCount > 1 ? 1 : 0;
  renderSelection();
}

static void handleShortPress() {
  if (appMode == MODE_SELECT_START) {
    highlightedPlace = static_cast<uint8_t>((highlightedPlace + 1) % placeCount);
    renderSelection();
  } else if (appMode == MODE_SELECT_END) {
    highlightedPlace = nextDestination(highlightedPlace);
    endPlace = highlightedPlace;
    if (!loadRoute(startPlace, endPlace)) {
      showError(F("Cannot load route"));
      return;
    }
    renderSelection();
  } else if (appMode == MODE_NAVIGATING) {
    if (currentStep + 1 < routeStepCount) {
      animateToNextStep();
      ++currentStep;
      if (currentStep >= routeStepCount - 1) {
        appMode = MODE_ARRIVED;
        renderArrival();
      } else {
        renderNavigationStatic();
      }
    }
  }
}

static void handleLongPress() {
  if (appMode == MODE_SELECT_START) {
    startPlace = highlightedPlace;
    appMode = MODE_SELECT_END;
    highlightedPlace = startPlace;
    highlightedPlace = nextDestination(highlightedPlace);
    endPlace = highlightedPlace;
    if (!loadRoute(startPlace, endPlace)) {
      showError(F("Cannot load route"));
      return;
    }
    renderSelection();
  } else if (appMode == MODE_SELECT_END) {
    endPlace = highlightedPlace;
    if (!routePoints && !loadRoute(startPlace, endPlace)) {
      showError(F("Cannot load route"));
      return;
    }
    appMode = MODE_NAVIGATING;
    currentStep = 0;
    renderNavigationStatic();
  } else if (appMode == MODE_NAVIGATING || appMode == MODE_ARRIVED) {
    beginSelection();
  }
}

static void updateButton() {
  const uint32_t now = millis();
  const bool rawPressed = digitalRead(BUTTON_PIN) == LOW;

  if (rawPressed != lastRawPressed) {
    lastRawPressed = rawPressed;
    rawChangedAt = now;
  }

  if (now - rawChangedAt >= DEBOUNCE_MS && rawPressed != stablePressed) {
    stablePressed = rawPressed;
    if (stablePressed) {
      pressStartedAt = now;
      longActionHandled = false;
      lastHoldPixelWidth = -1;
      drawHoldProgress(0);
    } else {
      if (!longActionHandled && appMode != MODE_ERROR) {
        handleShortPress();
      }
      longActionHandled = false;
      lastHoldPixelWidth = -1;
    }
  }

  if (stablePressed && !longActionHandled && appMode != MODE_ERROR) {
    const uint32_t elapsed = now - pressStartedAt;
    drawHoldProgress(elapsed);
    if (elapsed >= HOLD_TIME_MS) {
      longActionHandled = true;
      handleLongPress();
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println();
  Serial.println("ESP8266 interactive OSM navigation demo v4");

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  SPI.begin();
  // GC9A01 round TFT. ESP8266 hardware SPI uses SCK=D5 and MOSI=D7.
  tft.begin(27000000);
  tft.setRotation(0);
  tft.setTextWrap(false);
  tft.fillScreen(COLOR_NAVY);
  textCentered("Loading map...", SCREEN_CENTER_X, 116, 1, COLOR_WHITE);

  if (!LittleFS.begin()) {
    Serial.println("LittleFS mount failed");
    showError(F("LittleFS mount failed"));
    return;
  }

#if defined(ESP8266)
  FSInfo fsInfo{};
  if (LittleFS.info(fsInfo)) {
    Serial.printf("LittleFS total=%lu used=%lu\n",
                  static_cast<unsigned long>(fsInfo.totalBytes),
                  static_cast<unsigned long>(fsInfo.usedBytes));
  }
#else
  Serial.printf("LittleFS total=%lu used=%lu\n",
                static_cast<unsigned long>(LittleFS.totalBytes()),
                static_cast<unsigned long>(LittleFS.usedBytes()));
#endif

  if (!LittleFS.exists("/map.bin") ||
      !LittleFS.exists("/places.bin") ||
      !LittleFS.exists("/routes.bin")) {
    Serial.println("Missing map.bin, places.bin, or routes.bin");
    showError(F("Run converter + uploadfs"));
    return;
  }

  if (!loadPlaces()) {
    showError(F("Check places.bin"));
    return;
  }

  beginSelection();
  Serial.println("Ready. Short press: next. Hold 3s: confirm/reset.");
}

void loop() {
  updateButton();
  delay(5);
}
