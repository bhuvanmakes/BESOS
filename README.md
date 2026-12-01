# BESOS

**B**ook **E**lectronic **S**imple **O**pen **S**ource — a simple e-ink book reader.

This is the canonical repository: [bhuvanmakes/BESOS](https://github.com/bhuvanmakes/BESOS). It replaces the retired `bhuvanbagwe/Project_BESOS_Book_Electronic_Simple_Open_Source` URL.

## What is in this repository

- `Offline_read_v1.ino` — firmware labelled **BESOS v1.2** in the on-screen header. It paginates text from an embedded book, saves reading position with the ESP32 `Preferences` library, and uses a single button to turn pages.

## What is not in this repository

The original project description mentioned PCB and 3D-print files. **Those files are not in this repository.** The sketch also `#include`s a local `Book.h` (the book text as `myBookContent`). **That header is not in this repository**, so the sketch will not compile until you add a `Book.h` of your own.

## Hardware assumed by the sketch

| Part | Notes |
|---|---|
| E-ink panel | `GxEPD2_420_GDEY042T81` (4.2 inch), driven with the GxEPD2 library |
| SPI pins | SCK 6, MOSI 7, CS 10, DC 2, RST 1, BUSY 5; MISO unused |
| Button | GPIO 9, with the OneButton library |

Libraries: GxEPD2, OneButton, Preferences, SPI, and FreeSerif9pt7b.

This is early-stage firmware, not a complete, documented hardware release.

## License

[MIT License](LICENSE).
