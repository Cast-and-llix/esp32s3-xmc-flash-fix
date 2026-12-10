# ESP32-S3 N16R8 XMC flash boot loop fix

Patched ESP-IDF second-stage bootloader for generic ESP32-S3 N16R8 boards
whose XMC flash chip is rejected by the stock bootloader.

## Symptom

After any upload the board boot-loops and the serial monitor (115200) spams:

    E (31) bootloader_flash: XMC flash startup fail

`esptool --port COM3 flash_id` reports:

    Manufacturer: 20
    Device: 7018
    Detected flash size: 16MB

## Cause

`is_xmc_chip_strict()` in the ESP-IDF bootloader only accepts a fixed list of
XMC chip IDs. Device ID `0x7018` is not in that list, so startup is aborted.

## Fix

Add a `0x70` branch to `is_xmc_chip_strict()` and rebuild the bootloader.
The patched function is in `patch/is_xmc_chip_strict.c`.

File to edit:

    <esp-idf>/components/bootloader_support/bootloader_flash/src/bootloader_flash.c

## Build (ESP-IDF v6.1.1, Windows)

Copy `examples/get-started/hello_world` from ESP-IDF to a work folder, then
in the IDF terminal:

    idf.py set-target esp32s3
    idf.py menuconfig      (Serial flasher config: flash size 16 MB, mode DIO)
    idf.py build
    idf.py -p COM3 flash monitor

Output: `build/bootloader/bootloader.bin`

## Use with Arduino IDE

Tools settings: Flash Size 16MB, Flash Mode DIO 80MHz, PSRAM OPI PSRAM.

Option A: copy `bootloader.bin` into the sketch folder, next to the `.ino`,
and upload normally. Each sketch needs its own copy.

Option B: upload normally, then overwrite the bootloader:

    esptool --port COM3 write-flash 0x0 bootloader.bin

## Tested with

- Generic ESP32-S3 N16R8 (QFN56, revision v0.2), flash ID 0x20 / 0x7018
- ESP-IDF v6.1.1
- Arduino ESP32 core 4.0.0
- Result: 16 MB flash and 8 MB PSRAM detected, PSRAM read/write test passed

## Disclaimer

The patch only skips the chip ID check. Espressif does not list this flash
chip as supported, so use it for hobby projects only and at your own risk.
The bootloader may need rebuilding after an ESP32 core update.
`bootloader/bootloader.bin` is built from ESP-IDF, which is licensed under
Apache 2.0.
