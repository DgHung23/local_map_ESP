# Báo cáo dung lượng tệp

> Phạm vi: ảnh chụp toàn bộ tệp thường và tệp ẩn trong project tại thời điểm tạo báo cáo; bao gồm mã nguồn, dữ liệu, thư viện phụ thuộc và sản phẩm build. Metadata nội bộ `.git`, chính báo cáo này và trình tạo báo cáo tạm thời không nằm trong tập đo.

- Thời điểm tạo: 2026-07-27 02:26:01 -07:00
- Đơn vị: `1 KiB = 1.024 byte`, `1 MiB = 1.048.576 byte`; cột byte dùng giá trị chính xác.
- Số liệu là **kích thước logic của nội dung tệp**, không phải dung lượng cấp phát trên đĩa và không tính dung lượng thư mục.

## Tổng quan

| Chỉ số | Giá trị |
|---|---:|
| Tổng số tệp | 251 |
| Tổng số thư mục con | 55 |
| Tổng dung lượng | 10,598,938 byte (10.11 MiB) |
| Kích thước trung bình mỗi tệp | 42,227 byte (41.24 KiB) |
| Trung vị của các tệp không rỗng | 8,462 byte (8.26 KiB) |
| Tệp rỗng | 3 |
| Tệp có ít nhất một thành phần đường dẫn bắt đầu bằng dấu chấm | 241 |
| Tệp lớn nhất | `firmware/.pio/build/nodemcuv2/littlefs.bin` — 2,072,576 byte (1.98 MiB) |
| Tệp không rỗng nhỏ nhất | `firmware/.pio/build/nodemcuv2/libFrameworkArduinoVariant.a` — 8 byte (8 B) |

## Dung lượng theo nhóm chức năng

| Nhóm | Số tệp | Số byte | Dễ đọc | Tỷ lệ |
|---|---:|---:|---:|---:|
| Build PlatformIO (`firmware/.pio/build`) | 113 | 7,395,049 | 7.05 MiB | 69.77% |
| Thư viện PlatformIO (`firmware/.pio/libdeps`) | 123 | 1,852,634 | 1.77 MiB | 17.48% |
| Tệp tại gốc project | 2 | 1,214,751 | 1.16 MiB | 11.46% |
| Mã nguồn/cấu hình/dữ liệu firmware (không gồm `.pio`) | 11 | 109,113 | 106.56 KiB | 1.03% |
| Công cụ chuyển đổi (`converter`) | 2 | 27,391 | 26.75 KiB | 0.26% |
| **Tổng** | **251** | **10,598,938** | **10.11 MiB** | **100.00%** |

## Dung lượng theo mục cấp cao nhất

| Mục | Số tệp | Số byte | Dễ đọc | Tỷ lệ |
|---|---:|---:|---:|---:|
| `firmware` | 247 | 9,356,796 | 8.92 MiB | 88.28% |
| `[gốc project]` | 2 | 1,214,751 | 1.16 MiB | 11.46% |
| `converter` | 2 | 27,391 | 26.75 KiB | 0.26% |

## Dung lượng theo loại tệp

| Phần mở rộng | Số tệp | Số byte | Dễ đọc | Tỷ lệ |
|---|---:|---:|---:|---:|
| `.bin` | 5 | 2,458,600 | 2.34 MiB | 23.20% |
| `.a` | 8 | 1,579,682 | 1.51 MiB | 14.90% |
| `.o` | 98 | 1,565,792 | 1.49 MiB | 14.77% |
| `.h` | 64 | 1,469,123 | 1.40 MiB | 13.86% |
| `.elf` | 1 | 1,331,416 | 1.27 MiB | 12.56% |
| `.osm` | 1 | 1,209,697 | 1.15 MiB | 11.41% |
| `.dblite` | 1 | 498,121 | 486.45 KiB | 4.70% |
| `.cpp` | 10 | 305,096 | 297.95 KiB | 2.88% |
| `.ino` | 13 | 46,203 | 45.12 KiB | 0.44% |
| `.py` | 2 | 31,768 | 31.02 KiB | 0.30% |
| `.md` | 11 | 27,056 | 26.42 KiB | 0.26% |
| `.json` | 5 | 24,450 | 23.88 KiB | 0.23% |
| `.c` | 2 | 19,334 | 18.88 KiB | 0.18% |
| `.clang-format` | 2 | 13,507 | 13.19 KiB | 0.13% |
| `.ld` | 1 | 9,429 | 9.21 KiB | 0.09% |
| `.yml` | 4 | 2,654 | 2.59 KiB | 0.03% |
| `.txt` | 3 | 2,097 | 2.05 KiB | 0.02% |
| `[không có đuôi]` | 2 | 1,321 | 1.29 KiB | 0.01% |
| `.sh` | 1 | 1,221 | 1.19 KiB | 0.01% |
| `.properties` | 3 | 1,032 | 1.01 KiB | 0.01% |
| `.piopm` | 3 | 524 | 524 B | 0.00% |
| `.ini` | 1 | 369 | 369 B | 0.00% |
| `.gitignore` | 3 | 288 | 288 B | 0.00% |
| `.mk` | 2 | 62 | 62 B | 0.00% |
| `.dat` | 1 | 56 | 56 B | 0.00% |
| `.checksum` | 1 | 40 | 40 B | 0.00% |
| `.skip` | 2 | 0 | 0 B | 0.00% |
| `.gitkeep` | 1 | 0 | 0 B | 0.00% |

## 20 tệp lớn nhất

| # | Đường dẫn | Số byte | Dễ đọc | Tỷ lệ |
|---:|---|---:|---:|---:|
| 1 | `firmware/.pio/build/nodemcuv2/littlefs.bin` | 2,072,576 | 1.98 MiB | 19.55% |
| 2 | `firmware/.pio/build/nodemcuv2/firmware.elf` | 1,331,416 | 1.27 MiB | 12.56% |
| 3 | `tan_binh.osm` | 1,209,697 | 1.15 MiB | 11.41% |
| 4 | `firmware/.pio/build/nodemcuv2/libFrameworkArduino.a` | 1,095,740 | 1.04 MiB | 10.34% |
| 5 | `firmware/.pio/build/nodemcuv2/.sconsign311.dblite` | 498,121 | 486.45 KiB | 4.70% |
| 6 | `firmware/.pio/build/nodemcuv2/firmware.bin` | 329,792 | 322.06 KiB | 3.11% |
| 7 | `firmware/.pio/build/nodemcuv2/lib2bd/libLittleFS.a` | 235,530 | 230.01 KiB | 2.22% |
| 8 | `firmware/.pio/build/nodemcuv2/lib185/libAdafruit GFX Library.a` | 144,912 | 141.52 KiB | 1.37% |
| 9 | `firmware/.pio/build/nodemcuv2/lib2bd/LittleFS/lfs.c.o` | 117,016 | 114.27 KiB | 1.10% |
| 10 | `firmware/.pio/build/nodemcuv2/lib2bd/LittleFS/LittleFS.cpp.o` | 107,820 | 105.29 KiB | 1.02% |
| 11 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Adafruit_GFX.cpp` | 102,797 | 100.39 KiB | 0.97% |
| 12 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Adafruit_SPITFT.cpp` | 99,447 | 97.12 KiB | 0.94% |
| 13 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/spiffs_api.cpp.o` | 84,312 | 82.34 KiB | 0.80% |
| 14 | `firmware/.pio/build/nodemcuv2/lib185/Adafruit GFX Library/Adafruit_GFX.cpp.o` | 79,300 | 77.44 KiB | 0.75% |
| 15 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/WString.cpp.o` | 68,220 | 66.62 KiB | 0.64% |
| 16 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSansBoldOblique24pt7b.h` | 64,465 | 62.95 KiB | 0.61% |
| 17 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSansOblique24pt7b.h` | 60,416 | 59.00 KiB | 0.57% |
| 18 | `firmware/.pio/build/nodemcuv2/src/main.cpp.o` | 56,988 | 55.65 KiB | 0.54% |
| 19 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSerifBoldItalic24pt7b.h` | 56,852 | 55.52 KiB | 0.54% |
| 20 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/spiffs/spiffs_nucleus.cpp.o` | 56,756 | 55.43 KiB | 0.54% |

## Tệp rỗng

- `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/examples/genericdevice_uartregtest/.uno.test.skip`
- `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/examples/genericdevice_uarttest/.uno.test.skip`
- `firmware/data/.gitkeep`

## Danh sách đầy đủ từng tệp

| # | Đường dẫn | Số byte | Dễ đọc | Tỷ lệ |
|---:|---|---:|---:|---:|
| 1 | `converter/convert_osm.py` | 27,281 | 26.64 KiB | 0.26% |
| 2 | `converter/environment.yml` | 110 | 110 B | 0.00% |
| 3 | `firmware/.gitignore` | 99 | 99 B | 0.00% |
| 4 | `firmware/.pio/build/nodemcuv2/.sconsign311.dblite` | 498,121 | 486.45 KiB | 4.70% |
| 5 | `firmware/.pio/build/nodemcuv2/firmware.bin` | 329,792 | 322.06 KiB | 3.11% |
| 6 | `firmware/.pio/build/nodemcuv2/firmware.elf` | 1,331,416 | 1.27 MiB | 12.56% |
| 7 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/abi.cpp.o` | 6,240 | 6.09 KiB | 0.06% |
| 8 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/aes_unwrap.cpp.o` | 2,392 | 2.34 KiB | 0.02% |
| 9 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/base64.cpp.o` | 2,928 | 2.86 KiB | 0.03% |
| 10 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/cbuf.cpp.o` | 8,656 | 8.45 KiB | 0.08% |
| 11 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/cont.S.o` | 1,664 | 1.63 KiB | 0.02% |
| 12 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/cont_util.cpp.o` | 3,340 | 3.26 KiB | 0.03% |
| 13 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_app_entry_noextra4k.cpp.o` | 1,972 | 1.93 KiB | 0.02% |
| 14 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_eboot_command.cpp.o` | 2,564 | 2.50 KiB | 0.02% |
| 15 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_features.cpp.o` | 1,728 | 1.69 KiB | 0.02% |
| 16 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_flash_quirks.cpp.o` | 2,036 | 1.99 KiB | 0.02% |
| 17 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_flash_utils.cpp.o` | 2,064 | 2.02 KiB | 0.02% |
| 18 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_i2s.cpp.o` | 22,816 | 22.28 KiB | 0.22% |
| 19 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_main.cpp.o` | 17,904 | 17.48 KiB | 0.17% |
| 20 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_non32xfer.cpp.o` | 1,264 | 1.23 KiB | 0.01% |
| 21 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_noniso.cpp.o` | 5,132 | 5.01 KiB | 0.05% |
| 22 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_phy.cpp.o` | 4,352 | 4.25 KiB | 0.04% |
| 23 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_postmortem.cpp.o` | 17,664 | 17.25 KiB | 0.17% |
| 24 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_si2c.cpp.o` | 29,768 | 29.07 KiB | 0.28% |
| 25 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_sigma_delta.cpp.o` | 6,072 | 5.93 KiB | 0.06% |
| 26 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_spi_utils.cpp.o` | 2,980 | 2.91 KiB | 0.03% |
| 27 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_timer.cpp.o` | 6,860 | 6.70 KiB | 0.06% |
| 28 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_vm.cpp.o` | 688 | 688 B | 0.01% |
| 29 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_waveform_phase.cpp.o` | 10,996 | 10.74 KiB | 0.10% |
| 30 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_waveform_pwm.cpp.o` | 18,364 | 17.93 KiB | 0.17% |
| 31 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_wiring.cpp.o` | 5,716 | 5.58 KiB | 0.05% |
| 32 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_wiring_analog.cpp.o` | 2,004 | 1.96 KiB | 0.02% |
| 33 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_wiring_digital.cpp.o` | 11,856 | 11.58 KiB | 0.11% |
| 34 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_wiring_pulse.cpp.o` | 3,088 | 3.02 KiB | 0.03% |
| 35 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_wiring_pwm.cpp.o` | 4,808 | 4.70 KiB | 0.05% |
| 36 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/core_esp8266_wiring_shift.cpp.o` | 2,460 | 2.40 KiB | 0.02% |
| 37 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/crc32.cpp.o` | 1,508 | 1.47 KiB | 0.01% |
| 38 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/Crypto.cpp.o` | 47,088 | 45.98 KiB | 0.44% |
| 39 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/debug.cpp.o` | 2,760 | 2.70 KiB | 0.03% |
| 40 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/Esp.cpp.o` | 43,736 | 42.71 KiB | 0.41% |
| 41 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/Esp-frag.cpp.o` | 3,288 | 3.21 KiB | 0.03% |
| 42 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/Esp-version.cpp.o` | 3,040 | 2.97 KiB | 0.03% |
| 43 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/exc-c-wrapper-handler.S.o` | 1,704 | 1.66 KiB | 0.02% |
| 44 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/exc-sethandler.cpp.o` | 688 | 688 B | 0.01% |
| 45 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/flash_hal.cpp.o` | 2,900 | 2.83 KiB | 0.03% |
| 46 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/FS.cpp.o` | 48,788 | 47.64 KiB | 0.46% |
| 47 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/FSnoop.cpp.o` | 2,028 | 1.98 KiB | 0.02% |
| 48 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/FunctionalInterrupt.cpp.o` | 10,304 | 10.06 KiB | 0.10% |
| 49 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/gdb_hooks.cpp.o` | 1,400 | 1.37 KiB | 0.01% |
| 50 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/HardwareSerial.cpp.o` | 24,036 | 23.47 KiB | 0.23% |
| 51 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/heap.cpp.o` | 6,128 | 5.98 KiB | 0.06% |
| 52 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/hwdt_app_entry.cpp.o` | 688 | 688 B | 0.01% |
| 53 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/IPAddress.cpp.o` | 25,824 | 25.22 KiB | 0.24% |
| 54 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/libb64/cdecode.cpp.o` | 4,928 | 4.81 KiB | 0.05% |
| 55 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/libb64/cencode.cpp.o` | 4,656 | 4.55 KiB | 0.04% |
| 56 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/libc_replacements.cpp.o` | 5,188 | 5.07 KiB | 0.05% |
| 57 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/LwipDhcpServer.cpp.o` | 27,592 | 26.95 KiB | 0.26% |
| 58 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/LwipDhcpServer-NonOS.cpp.o` | 6,936 | 6.77 KiB | 0.07% |
| 59 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/LwipIntf.cpp.o` | 4,184 | 4.09 KiB | 0.04% |
| 60 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/LwipIntfCB.cpp.o` | 14,100 | 13.77 KiB | 0.13% |
| 61 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/MD5Builder.cpp.o` | 7,876 | 7.69 KiB | 0.07% |
| 62 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/mmu_iram.cpp.o` | 2,368 | 2.31 KiB | 0.02% |
| 63 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/Print.cpp.o` | 23,320 | 22.77 KiB | 0.22% |
| 64 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/reboot_uart_dwnld.cpp.o` | 3,860 | 3.77 KiB | 0.04% |
| 65 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/Schedule.cpp.o` | 12,848 | 12.55 KiB | 0.12% |
| 66 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/spiffs/spiffs_cache.cpp.o` | 8,884 | 8.68 KiB | 0.08% |
| 67 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/spiffs/spiffs_check.cpp.o` | 23,476 | 22.93 KiB | 0.22% |
| 68 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/spiffs/spiffs_gc.cpp.o` | 14,904 | 14.55 KiB | 0.14% |
| 69 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/spiffs/spiffs_hydrogen.cpp.o` | 43,056 | 42.05 KiB | 0.41% |
| 70 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/spiffs/spiffs_nucleus.cpp.o` | 56,756 | 55.43 KiB | 0.54% |
| 71 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/spiffs_api.cpp.o` | 84,312 | 82.34 KiB | 0.80% |
| 72 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/sqrt32.cpp.o` | 1,216 | 1.19 KiB | 0.01% |
| 73 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/StackThunk.cpp.o` | 7,368 | 7.20 KiB | 0.07% |
| 74 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/stdlib_noniso.cpp.o` | 2,392 | 2.34 KiB | 0.02% |
| 75 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/Stream.cpp.o` | 17,544 | 17.13 KiB | 0.17% |
| 76 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/StreamSend.cpp.o` | 32,032 | 31.28 KiB | 0.30% |
| 77 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/time.cpp.o` | 25,260 | 24.67 KiB | 0.24% |
| 78 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/Tone.cpp.o` | 4,508 | 4.40 KiB | 0.04% |
| 79 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/TypeConversion.cpp.o` | 5,892 | 5.75 KiB | 0.06% |
| 80 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/uart.cpp.o` | 32,160 | 31.41 KiB | 0.30% |
| 81 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/umm_malloc/umm_info.c.o` | 680 | 680 B | 0.01% |
| 82 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/umm_malloc/umm_integrity.c.o` | 684 | 684 B | 0.01% |
| 83 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/umm_malloc/umm_local.c.o` | 680 | 680 B | 0.01% |
| 84 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/umm_malloc/umm_malloc.cpp.o` | 26,672 | 26.05 KiB | 0.25% |
| 85 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/umm_malloc/umm_poison.c.o` | 680 | 680 B | 0.01% |
| 86 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/Updater.cpp.o` | 29,960 | 29.26 KiB | 0.28% |
| 87 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/WMath.cpp.o` | 4,732 | 4.62 KiB | 0.04% |
| 88 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/wpa2_eap_patch.cpp.o` | 2,488 | 2.43 KiB | 0.02% |
| 89 | `firmware/.pio/build/nodemcuv2/FrameworkArduino/WString.cpp.o` | 68,220 | 66.62 KiB | 0.64% |
| 90 | `firmware/.pio/build/nodemcuv2/idedata.json` | 8,201 | 8.01 KiB | 0.08% |
| 91 | `firmware/.pio/build/nodemcuv2/ld/local.eagle.app.v6.common.ld` | 9,429 | 9.21 KiB | 0.09% |
| 92 | `firmware/.pio/build/nodemcuv2/lib185/Adafruit GFX Library/Adafruit_GFX.cpp.o` | 79,300 | 77.44 KiB | 0.75% |
| 93 | `firmware/.pio/build/nodemcuv2/lib185/Adafruit GFX Library/Adafruit_GrayOLED.cpp.o` | 15,148 | 14.79 KiB | 0.14% |
| 94 | `firmware/.pio/build/nodemcuv2/lib185/Adafruit GFX Library/Adafruit_SPITFT.cpp.o` | 42,256 | 41.27 KiB | 0.40% |
| 95 | `firmware/.pio/build/nodemcuv2/lib185/Adafruit GFX Library/glcdfont.c.o` | 680 | 680 B | 0.01% |
| 96 | `firmware/.pio/build/nodemcuv2/lib185/libAdafruit GFX Library.a` | 144,912 | 141.52 KiB | 1.37% |
| 97 | `firmware/.pio/build/nodemcuv2/lib28a/libWire.a` | 27,790 | 27.14 KiB | 0.26% |
| 98 | `firmware/.pio/build/nodemcuv2/lib28a/Wire/Wire.cpp.o` | 26,052 | 25.44 KiB | 0.25% |
| 99 | `firmware/.pio/build/nodemcuv2/lib2bd/libLittleFS.a` | 235,530 | 230.01 KiB | 2.22% |
| 100 | `firmware/.pio/build/nodemcuv2/lib2bd/LittleFS/lfs.c.o` | 117,016 | 114.27 KiB | 1.10% |
| 101 | `firmware/.pio/build/nodemcuv2/lib2bd/LittleFS/lfs_util.c.o` | 1,576 | 1.54 KiB | 0.01% |
| 102 | `firmware/.pio/build/nodemcuv2/lib2bd/LittleFS/LittleFS.cpp.o` | 107,820 | 105.29 KiB | 1.02% |
| 103 | `firmware/.pio/build/nodemcuv2/lib9b6/Adafruit BusIO/Adafruit_BusIO_Register.cpp.o` | 13,244 | 12.93 KiB | 0.12% |
| 104 | `firmware/.pio/build/nodemcuv2/lib9b6/Adafruit BusIO/Adafruit_GenericDevice.cpp.o` | 4,100 | 4.00 KiB | 0.04% |
| 105 | `firmware/.pio/build/nodemcuv2/lib9b6/Adafruit BusIO/Adafruit_I2CDevice.cpp.o` | 7,072 | 6.91 KiB | 0.07% |
| 106 | `firmware/.pio/build/nodemcuv2/lib9b6/Adafruit BusIO/Adafruit_SPIDevice.cpp.o` | 13,532 | 13.21 KiB | 0.13% |
| 107 | `firmware/.pio/build/nodemcuv2/lib9b6/libAdafruit BusIO.a` | 41,672 | 40.70 KiB | 0.39% |
| 108 | `firmware/.pio/build/nodemcuv2/libb04/libSPI.a` | 23,470 | 22.92 KiB | 0.22% |
| 109 | `firmware/.pio/build/nodemcuv2/libb04/SPI/SPI.cpp.o` | 22,496 | 21.97 KiB | 0.21% |
| 110 | `firmware/.pio/build/nodemcuv2/libe35/Adafruit GC9A01A/Adafruit_GC9A01A.cpp.o` | 9,816 | 9.59 KiB | 0.09% |
| 111 | `firmware/.pio/build/nodemcuv2/libe35/libAdafruit GC9A01A.a` | 10,560 | 10.31 KiB | 0.10% |
| 112 | `firmware/.pio/build/nodemcuv2/libFrameworkArduino.a` | 1,095,740 | 1.04 MiB | 10.34% |
| 113 | `firmware/.pio/build/nodemcuv2/libFrameworkArduinoVariant.a` | 8 | 8 B | 0.00% |
| 114 | `firmware/.pio/build/nodemcuv2/littlefs.bin` | 2,072,576 | 1.98 MiB | 19.55% |
| 115 | `firmware/.pio/build/nodemcuv2/src/main.cpp.o` | 56,988 | 55.65 KiB | 0.54% |
| 116 | `firmware/.pio/build/project.checksum` | 40 | 40 B | 0.00% |
| 117 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/.clang-format` | 6,815 | 6.66 KiB | 0.06% |
| 118 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/.github/ISSUE_TEMPLATE.md` | 2,624 | 2.56 KiB | 0.02% |
| 119 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/.github/PULL_REQUEST_TEMPLATE.md` | 1,415 | 1.38 KiB | 0.01% |
| 120 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/.github/workflows/githubci.yml` | 887 | 887 B | 0.01% |
| 121 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/.piopm` | 170 | 170 B | 0.00% |
| 122 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/Adafruit_BusIO_Register.cpp` | 12,495 | 12.20 KiB | 0.12% |
| 123 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/Adafruit_BusIO_Register.h` | 3,802 | 3.71 KiB | 0.04% |
| 124 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/Adafruit_GenericDevice.cpp` | 3,301 | 3.22 KiB | 0.03% |
| 125 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/Adafruit_GenericDevice.h` | 2,268 | 2.21 KiB | 0.02% |
| 126 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/Adafruit_I2CDevice.cpp` | 9,404 | 9.18 KiB | 0.09% |
| 127 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/Adafruit_I2CDevice.h` | 1,139 | 1.11 KiB | 0.01% |
| 128 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/Adafruit_I2CRegister.h` | 252 | 252 B | 0.00% |
| 129 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/Adafruit_SPIDevice.cpp` | 14,297 | 13.96 KiB | 0.13% |
| 130 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/Adafruit_SPIDevice.h` | 5,515 | 5.39 KiB | 0.05% |
| 131 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/CMakeLists.txt` | 383 | 383 B | 0.00% |
| 132 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/component.mk` | 31 | 31 B | 0.00% |
| 133 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/examples/genericdevice_uartregtest/.uno.test.skip` | 0 | 0 B | 0.00% |
| 134 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/examples/genericdevice_uartregtest/genericdevice_uartregtest.ino` | 6,283 | 6.14 KiB | 0.06% |
| 135 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/examples/genericdevice_uarttest/.uno.test.skip` | 0 | 0 B | 0.00% |
| 136 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/examples/genericdevice_uarttest/genericdevice_uarttest.ino` | 2,676 | 2.61 KiB | 0.03% |
| 137 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/examples/i2c_address_detect/i2c_address_detect.ino` | 465 | 465 B | 0.00% |
| 138 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/examples/i2c_readwrite/i2c_readwrite.ino` | 1,086 | 1.06 KiB | 0.01% |
| 139 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/examples/i2c_registers/i2c_registers.ino` | 1,075 | 1.05 KiB | 0.01% |
| 140 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/examples/i2corspi_register/i2corspi_register.ino` | 1,039 | 1.01 KiB | 0.01% |
| 141 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/examples/spi_modetest/spi_modetest.ino` | 805 | 805 B | 0.01% |
| 142 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/examples/spi_readwrite/spi_readwrite.ino` | 963 | 963 B | 0.01% |
| 143 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/examples/spi_register_bits/spi_register_bits.ino` | 9,090 | 8.88 KiB | 0.09% |
| 144 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/examples/spi_registers/spi_registers.ino` | 991 | 991 B | 0.01% |
| 145 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/library.properties` | 340 | 340 B | 0.00% |
| 146 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/LICENSE` | 1,085 | 1.06 KiB | 0.01% |
| 147 | `firmware/.pio/libdeps/nodemcuv2/Adafruit BusIO/README.md` | 525 | 525 B | 0.00% |
| 148 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GC9A01A/.github/ISSUE_TEMPLATE.md` | 2,624 | 2.56 KiB | 0.02% |
| 149 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GC9A01A/.github/PULL_REQUEST_TEMPLATE.md` | 1,415 | 1.38 KiB | 0.01% |
| 150 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GC9A01A/.github/workflows/githubci.yml` | 744 | 744 B | 0.01% |
| 151 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GC9A01A/.gitignore` | 77 | 77 B | 0.00% |
| 152 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GC9A01A/.piopm` | 174 | 174 B | 0.00% |
| 153 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GC9A01A/Adafruit_GC9A01A.cpp` | 9,673 | 9.45 KiB | 0.09% |
| 154 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GC9A01A/Adafruit_GC9A01A.h` | 5,314 | 5.19 KiB | 0.05% |
| 155 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GC9A01A/examples/graphicstest/graphicstest.ino` | 8,269 | 8.08 KiB | 0.08% |
| 156 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GC9A01A/library.properties` | 280 | 280 B | 0.00% |
| 157 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GC9A01A/README.md` | 757 | 757 B | 0.01% |
| 158 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/.clang-format` | 6,692 | 6.54 KiB | 0.06% |
| 159 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/.github/ISSUE_TEMPLATE.md` | 2,624 | 2.56 KiB | 0.02% |
| 160 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/.github/PULL_REQUEST_TEMPLATE.md` | 1,415 | 1.38 KiB | 0.01% |
| 161 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/.github/workflows/githubci.yml` | 913 | 913 B | 0.01% |
| 162 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/.gitignore` | 112 | 112 B | 0.00% |
| 163 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/.piopm` | 180 | 180 B | 0.00% |
| 164 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Adafruit_GFX.cpp` | 102,797 | 100.39 KiB | 0.97% |
| 165 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Adafruit_GFX.h` | 18,022 | 17.60 KiB | 0.17% |
| 166 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Adafruit_GrayOLED.cpp` | 15,424 | 15.06 KiB | 0.15% |
| 167 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Adafruit_GrayOLED.h` | 3,920 | 3.83 KiB | 0.04% |
| 168 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Adafruit_SPITFT.cpp` | 99,447 | 97.12 KiB | 0.94% |
| 169 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Adafruit_SPITFT.h` | 25,059 | 24.47 KiB | 0.24% |
| 170 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Adafruit_SPITFT_Macros.h` | 329 | 329 B | 0.00% |
| 171 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/CMakeLists.txt` | 370 | 370 B | 0.00% |
| 172 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/component.mk` | 31 | 31 B | 0.00% |
| 173 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/examples/GFXcanvas/GFXcanvas.ino` | 3,671 | 3.58 KiB | 0.03% |
| 174 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/examples/GFXcanvas/GFXcanvasSerialDemo.cpp` | 2,094 | 2.04 KiB | 0.02% |
| 175 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/examples/GFXcanvas/GFXcanvasSerialDemo.h` | 2,408 | 2.35 KiB | 0.02% |
| 176 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/examples/mock_ili9341/mock_ili9341.ino` | 9,790 | 9.56 KiB | 0.09% |
| 177 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/fontconvert/bdf2adafruit.py` | 4,487 | 4.38 KiB | 0.04% |
| 178 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/fontconvert/fontconvert.c` | 10,270 | 10.03 KiB | 0.10% |
| 179 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/fontconvert/fontconvert_win.md` | 3,831 | 3.74 KiB | 0.04% |
| 180 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/fontconvert/Makefile` | 236 | 236 B | 0.00% |
| 181 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/fontconvert/makefonts.sh` | 1,221 | 1.19 KiB | 0.01% |
| 182 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeMono12pt7b.h` | 13,799 | 13.48 KiB | 0.13% |
| 183 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeMono18pt7b.h` | 24,117 | 23.55 KiB | 0.23% |
| 184 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeMono24pt7b.h` | 40,387 | 39.44 KiB | 0.38% |
| 185 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeMono9pt7b.h` | 9,702 | 9.47 KiB | 0.09% |
| 186 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeMonoBold12pt7b.h` | 15,460 | 15.10 KiB | 0.15% |
| 187 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeMonoBold18pt7b.h` | 28,745 | 28.07 KiB | 0.27% |
| 188 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeMonoBold24pt7b.h` | 47,645 | 46.53 KiB | 0.45% |
| 189 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeMonoBold9pt7b.h` | 10,813 | 10.56 KiB | 0.10% |
| 190 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeMonoBoldOblique12pt7b.h` | 17,082 | 16.68 KiB | 0.16% |
| 191 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeMonoBoldOblique18pt7b.h` | 31,586 | 30.85 KiB | 0.30% |
| 192 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeMonoBoldOblique24pt7b.h` | 52,988 | 51.75 KiB | 0.50% |
| 193 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeMonoBoldOblique9pt7b.h` | 11,829 | 11.55 KiB | 0.11% |
| 194 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeMonoOblique12pt7b.h` | 15,329 | 14.97 KiB | 0.14% |
| 195 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeMonoOblique18pt7b.h` | 26,771 | 26.14 KiB | 0.25% |
| 196 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeMonoOblique24pt7b.h` | 45,474 | 44.41 KiB | 0.43% |
| 197 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeMonoOblique9pt7b.h` | 10,635 | 10.39 KiB | 0.10% |
| 198 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSans12pt7b.h` | 17,025 | 16.63 KiB | 0.16% |
| 199 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSans18pt7b.h` | 30,893 | 30.17 KiB | 0.29% |
| 200 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSans24pt7b.h` | 51,823 | 50.61 KiB | 0.49% |
| 201 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSans9pt7b.h` | 11,733 | 11.46 KiB | 0.11% |
| 202 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSansBold12pt7b.h` | 18,348 | 17.92 KiB | 0.17% |
| 203 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSansBold18pt7b.h` | 33,022 | 32.25 KiB | 0.31% |
| 204 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSansBold24pt7b.h` | 56,169 | 54.85 KiB | 0.53% |
| 205 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSansBold9pt7b.h` | 12,269 | 11.98 KiB | 0.12% |
| 206 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSansBoldOblique12pt7b.h` | 20,593 | 20.11 KiB | 0.19% |
| 207 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSansBoldOblique18pt7b.h` | 38,016 | 37.13 KiB | 0.36% |
| 208 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSansBoldOblique24pt7b.h` | 64,465 | 62.95 KiB | 0.61% |
| 209 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSansBoldOblique9pt7b.h` | 13,802 | 13.48 KiB | 0.13% |
| 210 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSansOblique12pt7b.h` | 19,475 | 19.02 KiB | 0.18% |
| 211 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSansOblique18pt7b.h` | 35,968 | 35.13 KiB | 0.34% |
| 212 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSansOblique24pt7b.h` | 60,416 | 59.00 KiB | 0.57% |
| 213 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSansOblique9pt7b.h` | 13,184 | 12.88 KiB | 0.12% |
| 214 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSerif12pt7b.h` | 16,208 | 15.83 KiB | 0.15% |
| 215 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSerif18pt7b.h` | 29,170 | 28.49 KiB | 0.28% |
| 216 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSerif24pt7b.h` | 48,958 | 47.81 KiB | 0.46% |
| 217 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSerif9pt7b.h` | 11,296 | 11.03 KiB | 0.11% |
| 218 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSerifBold12pt7b.h` | 17,115 | 16.71 KiB | 0.16% |
| 219 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSerifBold18pt7b.h` | 31,666 | 30.92 KiB | 0.30% |
| 220 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSerifBold24pt7b.h` | 54,298 | 53.03 KiB | 0.51% |
| 221 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSerifBold9pt7b.h` | 11,765 | 11.49 KiB | 0.11% |
| 222 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSerifBoldItalic12pt7b.h` | 18,806 | 18.37 KiB | 0.18% |
| 223 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSerifBoldItalic18pt7b.h` | 34,638 | 33.83 KiB | 0.33% |
| 224 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSerifBoldItalic24pt7b.h` | 56,852 | 55.52 KiB | 0.54% |
| 225 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSerifBoldItalic9pt7b.h` | 12,830 | 12.53 KiB | 0.12% |
| 226 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSerifItalic12pt7b.h` | 17,178 | 16.78 KiB | 0.16% |
| 227 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSerifItalic18pt7b.h` | 30,788 | 30.07 KiB | 0.29% |
| 228 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSerifItalic24pt7b.h` | 52,612 | 51.38 KiB | 0.50% |
| 229 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/FreeSerifItalic9pt7b.h` | 11,781 | 11.50 KiB | 0.11% |
| 230 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/Org_01.h` | 9,394 | 9.17 KiB | 0.09% |
| 231 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/Picopixel.h` | 9,089 | 8.88 KiB | 0.09% |
| 232 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/Tiny3x3a2pt7b.h` | 5,684 | 5.55 KiB | 0.05% |
| 233 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/Fonts/TomThumb.h` | 20,296 | 19.82 KiB | 0.19% |
| 234 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/gfxfont.h` | 1,108 | 1.08 KiB | 0.01% |
| 235 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/glcdfont.c` | 9,064 | 8.85 KiB | 0.09% |
| 236 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/library.properties` | 412 | 412 B | 0.00% |
| 237 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/license.txt` | 1,344 | 1.31 KiB | 0.01% |
| 238 | `firmware/.pio/libdeps/nodemcuv2/Adafruit GFX Library/README.md` | 4,772 | 4.66 KiB | 0.05% |
| 239 | `firmware/.pio/libdeps/nodemcuv2/integrity.dat` | 56 | 56 B | 0.00% |
| 240 | `firmware/.vscode/c_cpp_properties.json` | 11,911 | 11.63 KiB | 0.11% |
| 241 | `firmware/.vscode/extensions.json` | 284 | 284 B | 0.00% |
| 242 | `firmware/.vscode/launch.json` | 1,885 | 1.84 KiB | 0.02% |
| 243 | `firmware/data/.gitkeep` | 0 | 0 B | 0.00% |
| 244 | `firmware/data/map.bin` | 24,960 | 24.38 KiB | 0.24% |
| 245 | `firmware/data/metadata.json` | 2,169 | 2.12 KiB | 0.02% |
| 246 | `firmware/data/places.bin` | 332 | 332 B | 0.00% |
| 247 | `firmware/data/routes.bin` | 30,940 | 30.21 KiB | 0.29% |
| 248 | `firmware/platformio.ini` | 369 | 369 B | 0.00% |
| 249 | `firmware/src/main.cpp` | 36,164 | 35.32 KiB | 0.34% |
| 250 | `README.md` | 5,054 | 4.94 KiB | 0.05% |
| 251 | `tan_binh.osm` | 1,209,697 | 1.15 MiB | 11.41% |
|  | **Tổng** | **10,598,938** | **10.11 MiB** | **100.00%** |

## Ghi chú diễn giải

- `firmware/.pio/build` chứa sản phẩm biên dịch; có thể được tái tạo bằng quá trình build.
- `firmware/.pio/libdeps` chứa thư viện do PlatformIO tải/quản lý; có thể được khôi phục từ cấu hình phụ thuộc.
- Các tệp `.bin`, `.elf`, `.a` và `.o` là nhị phân hoặc sản phẩm build; kích thước byte của chúng có ý nghĩa hơn số dòng.
- Báo cáo là ảnh chụp tại một thời điểm. Sau khi tệp thay đổi hoặc build lại, các số liệu có thể không còn khớp.

