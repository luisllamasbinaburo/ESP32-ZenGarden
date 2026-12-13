# ESP32-ZenGarden

A quiet Japanese rock garden for the M5StickC Plus. Petals drift over raked sand, clouds pass the mountain and fireflies appear as the garden fades into night.

<p align="center"><img src="docs/images/demo.gif" width="432" alt="Cherry blossoms, raked sand and a stone lantern at sunset and at night"></p>

![ESP32](https://img.shields.io/badge/platform-ESP32-blue)
![M5StickC Plus](https://img.shields.io/badge/device-M5StickC%20Plus-orange)
![Arduino](https://img.shields.io/badge/framework-Arduino-00979D)
![License](https://img.shields.io/badge/license-Apache--2.0-blue)

## Controls

| Gesture | Action |
|---|---|
| Tap A | Send a five-second breeze through the blossoms |
| Tap B | Switch between sunset and moonlight over four seconds |
| Hold A | Pause or resume the scene |

The garden stays in the selected light until you change it. While paused, new effects wait until the scene resumes. The sketch is silent.

| Breeze | Moonlight |
|---|---|
| ![Petals](docs/images/action.png) | ![Fireflies](docs/images/late.png) |

## Drawing the garden

Elliptical distance fields bend the rake marks around two groups of stones. Small changes in colour give the rocks, moss and sand their texture. The cherry boughs carry clusters of blossoms. Individual petals follow drifting paths with staggered starts during a breeze.

Adjust BreezeMs and TwilightMs in [Config.h](ZenGarden/Config.h) to change the timing.

All graphics are drawn in C++ on a 240 × 135 RGB565 canvas of 64,800 bytes. Two eight-row DMA strips transfer the image. The default 50 ms frame interval caps refresh at 20 FPS.

## Hardware and setup

| Board | Landscape output |
|---|---|
| M5StickC Plus | Native 240 × 135 |
| M5Stack Core2 | 320 × 180 centred on 320 × 240 |

1. Install the M5Stack board package in Arduino IDE and select your board.
2. Install [M5Unified](https://github.com/m5stack/M5Unified) and [M5GFX](https://github.com/m5stack/M5GFX), both version 0.3.1.
3. Open [ZenGarden.ino](ZenGarden/ZenGarden.ino), select the serial port and upload.
4. Open the serial monitor at 115200 baud for memory usage and frame timing.

To compile with local library copies, start in a fresh checkout with Git, Arduino CLI and m5stack:esp32 2.0.8 installed.

~~~sh
git clone --depth 1 -b 0.3.1 https://github.com/m5stack/M5GFX.git build/M5GFX
git clone --depth 1 -b 0.3.1 https://github.com/m5stack/M5Unified.git build/M5Unified
arduino-cli compile --fqbn m5stack:esp32:stickc_plus --library build/M5GFX --library build/M5Unified ZenGarden
arduino-cli compile --fqbn m5stack:esp32:core2 --library build/M5GFX --library build/M5Unified ZenGarden
~~~

Physical display timing and button response still need testing on a device.

## Desktop simulator

The [simulator](tools/simulator/README.md) runs the same scene code as the ESP32. The demo starts at sunset, sends a breeze through the cherry tree at 1.5 seconds and fades into night from 4.8 seconds.

With CMake, a C++17 compiler and ImageMagick 7 on PATH, run the following in PowerShell.

~~~powershell
./tools/simulator/make_images.ps1
ctest --test-dir build -C Release --output-on-failure
~~~

## Project structure

~~~text
ZenGarden/
├── ZenGarden.ino    Display, DMA, controls and serial diagnostics
├── Config.h       Shared settings
├── Canvas.h       Pixel drawing and display scaling
└── Scene.h / .cpp Simulation and rendering
tools/simulator/   Desktop demo and image export
tests/             CTest checks
docs/images/       Generated GIF and PNGs
~~~

## License

[Apache License 2.0](LICENSE). Based on the display and simulator code from [ESP32-Aquarium](https://github.com/luisllamasbinaburo/ESP32-Aquarium) by [Luis Llamas](https://www.luisllamas.es).
