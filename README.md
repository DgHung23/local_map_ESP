# ESP8266 Offline Local Map Demo

Offline OSM map and step-by-step route demo for:

- NodeMCU ESP8266 / ESP-12E
- 1.28 inch 240x240 round TFT, GC9A01/GC9A01A driver
- One push button
- Precomputed map data stored in LittleFS

## Wiring

### GC9A01 TFT

| GC9A01 pin | NodeMCU ESP8266 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SCL / SCK | D5 / GPIO14 |
| SDA / MOSI | D7 / GPIO13 |
| DC | D2 / GPIO4 |
| CS | D8 / GPIO15 |
| RST | D1 / GPIO5 |

`SCL` is SPI clock and `SDA` is SPI MOSI; they are not I2C pins. The firmware
uses ESP8266 hardware SPI and initializes the display as `GC9A01A` at 240x240.

### Button

Connect a normally-open push button:

```text
D4 / GPIO2 ---- button ---- GND
```

The firmware uses `INPUT_PULLUP`, so no external resistor is required.

Boot note: D4/GPIO2 and D8/GPIO15 are ESP8266 boot strap pins. Do not hold the
D4 button while powering/resetting. If the board does not boot with CS on D8,
check that the TFT CS line is not being pulled HIGH during reset.

## Generated Map Files

`firmware/data` contains the files uploaded to LittleFS:

- `map.bin`: simplified road geometry
- `places.bin`: route point/place list
- `routes.bin`: precomputed directed routes and navigation steps
- `metadata.json`: readable conversion details

## Convert Map Data

From the project root:

```powershell
cd converter
conda activate mapesp
python .\convert_osm.py ..\tan_binh.osm --output-dir ..\firmware\data
```

Useful lighter geometry settings:

```powershell
python .\convert_osm.py ..\tan_binh.osm `
  --output-dir ..\firmware\data `
  --exclude-service `
  --simplify-m 8 `
  --route-simplify-m 4
```

## Build And Upload

From the `firmware` folder:

```powershell
python -m platformio device list
python -m platformio run
python -m platformio run -t upload --upload-port COM7
python -m platformio run -t uploadfs --upload-port COM7
```

Upload firmware again after code changes. Upload LittleFS again after changing
anything in `firmware/data`.

## Controls

- Short press: cycle through places or advance to the next navigation step
- Hold 3 seconds: confirm selection, start navigation, or reset after arrival

## Expected Serial Output

```text
ESP8266 interactive OSM navigation demo v4
LittleFS total=2072576 used=...
Places loaded: 10
Ready. Short press: next. Hold 3s: confirm/reset.
```
