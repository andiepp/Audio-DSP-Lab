# Audio-DSP-Lab

Seven audio instruments for the **Elektor Audio-DSP-FX board** (ADAU1701 DSP + ESP32), run from a Windows PC over USB.

The project's home is **[github.com/andiepp/Audio-DSP-Lab](https://github.com/andiepp/Audio-DSP-Lab)**: the source, the [releases](https://github.com/andiepp/Audio-DSP-Lab/releases) and the documentation.

![Audio-DSP-Lab: the analysis application's Frequency Response measuring a low-pass](docs/images/screenshots/analyzer.png)

| Application | What it does |
| --- | --- |
| **Generator** | Sine, rectangle, triangle, saw, inverse saw or noise, 20 Hz to 20 kHz, −60 to 0 dBFS; a width for the rectangle (pulse) and the triangle (rise) |
| **Equalizer** | Bass, middle and treble with adjustable frequencies on the line input |
| **Radio** | MP3 internet radio over WiFi, through the equalizer; eight editable stations |
| **Analysis** | **Frequency Response**: sweeps a device under test, with a reference to subtract the board's own response. **THD**: the harmonic distortion and THD+N of a device, with its spectrum. **Spectrum**: what comes on the line input, with its RMS and strongest peaks |
| **SigmaStudio** | Runs your own SigmaStudio programs; the pots go to the DSP's auxiliary ADC, your program survives the other applications |
| **Synthesizer** | A Minimoog-style monophonic synthesizer: three oscillators, ladder filter, envelopes, two LFOs, glide, played from any MIDI keyboard |
| **Receiver** | An SDR receiver backend from the IF (a real IF or I/Q at K2, from your front end, with full scale, noise and sensitivity specified at K2): AM, USB, LSB, CW and FM, channel filters of up to 511 taps (designed on the board, or on the PC and downloaded), AGC, S-meter, noise reduction, squelch |

The four pots on the board play the main values of each application, side by side with the PC. The board can start an application by itself at power-up and run without a PC. The window comes in three themes, Classic, Studio dark and Studio light.

## How it works

The ESP32 runs the Audio-DSP-Lab firmware. It writes each application's DSP program into the ADAU1701's EEPROM, computes the filters, reads the pots and MIDI, streams the radio, makes the synthesizer's sound, runs the receiver's filters and demodulators, and computes the line input's spectrum for THD and Spectrum. The PC application sets values and shows what the board reports, over a simple **text protocol** on the USB serial port: you can use the same protocol from a terminal or a script.

```
> app generator
< ok generator running
> set frequency 440
< ok 440
> set output on
< ok on
< ! value amplitude -14.27        (P2 turned on the board)
```

![Overview](docs/images/overview.png)

## Get started

1. Set the board's jumpers: **JP1 on ext. MCLK**, **JP2 on Selfboot**.
2. Download the latest **[release](https://github.com/andiepp/Audio-DSP-Lab/releases)**, `Audio-DSP-Lab-<version>-windows-x64.zip` under its **Assets** (not the green **Code** button: that is the source code, without the application), and unzip it.
3. Flash the firmware: `firmware\Flash-Firmware.cmd`, or in the browser with Espressif's web flasher.
4. Start `AudioDspLab.exe`, choose the board's COM port, **Connect**.

No board yet? Start the application and choose **Simulator (demo)**.

Step by step: **[Installation guide](docs/Installation.md)**.

## Documentation

| Document | For |
| --- | --- |
| [Installation guide](docs/Installation.md) | Preparing the board, flashing, installing, first steps, WiFi, MIDI |
| [Manual](docs/Manual.md) ([PDF](docs/Manual.pdf)) | Every application, the pots, stored settings, power-up, the synthesizer and the receiver in depth, troubleshooting |
| [Protocol](docs/Protocol.md) | The serial protocol: commands, events, every parameter; for scripts and other front ends |
| [SigmaStudio](docs/SigmaStudio.md) | Your own DSP programs on the board; the built-in applications' projects |
| [Front panel](docs/Panel.md) | A touch panel on an ESP32 "CYD" display board, and WiFi control through it: wiring, flashing, use |
| [Building from source](docs/Building.md) | Firmware and application builds, tests, releases, code structure |
| [Implementation details](docs/Implementation-Details.md) ([PDF](docs/Implementation-Details.pdf)) | How it is built: the board and its clocks, the DSP programs, the firmware's runtime, the protocol, the signal processing and the receiver, the panel, the application, the tools |

## Requirements

- Elektor Audio-DSP-FX board v2.2, with either ESP32 kit: ESP32-PICO-KIT V4 (PICO-D4) or ESP32-PICO-KIT-1 (PICO-V3)
- Windows 10 or 11, 64-bit (the application is self-contained; nothing else to install)
- Optional: 2.4 GHz WiFi for the radio; a MIDI keyboard with DIN MIDI Out for the synthesizer; a front end that delivers a real IF or I/Q for the receiver (see the manual's chapter on the receiver for what K2 expects); SigmaStudio 4.7 and a USBi for your own programs

Scripting works on any system: [tools/adl.py](tools/adl.py) is a Python client (needs pyserial).

## Repository

| Folder | Content |
| --- | --- |
| [firmware](firmware) | The ESP32 firmware (Arduino, ESP32 core 3.3.10), the front panel's firmware, and the libraries they need |
| [app](app) | The Windows application (.NET 10, WPF), its protocol library, a board simulator and tests |
| [sigmastudio](sigmastudio) | The DSP programs as SigmaStudio projects |
| [tools](tools) | Flash tool, release builder, Python client |
| [docs](docs) | The documentation |
| [CAD](CAD) | The 3D-printed enclosure for the board and the front panel as STL files (the manual's chapter "Mechanical design") |

## Licence

MIT for this project's own code: see [LICENSE](LICENSE). The compiled firmware includes third-party libraries under their own licences (GPL-3.0, RPSL, LGPL-2.1, Apache-2.0; the panel firmware LVGL, MIT): see [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md).

Audio-DSP-Lab is an independent project, not affiliated with Elektor or Analog Devices.
