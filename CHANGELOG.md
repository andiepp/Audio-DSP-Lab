# Changelog

## 1.8.1 — the synthesizer's sine and the THD measurement

Board firmware 1.8 with two fixes (it still reports 1.8), protocol 1, application 1.8.1, panel firmware 1.8 (unchanged).

- Synthesizer: a **sine** oscillator no longer sounds distorted. The C library's `sinf`, `exp2f` and `tanf` compute in double precision, which the ESP32 has no hardware for; with a sine the audio task needed about 135 % of its time, so the sound came out stretched and broken and the watchdog could restart the board. `Oscillators.h` has fast single-precision functions instead (`fastSine`, `fastExp2`, `fastTanPi`), also for the generator's sine. One note now takes 28 % with any wave shape (sawtooth before: 75 %); the sine measures 0.46 % THD from line out to line in, the filter's third harmonic.
- Analysis: the **THD measurement** starts after the radio has run. WiFi leaves the heap in pieces, and the measurement could fail with "not enough free memory" while 184 KB were free; its two sum arrays are now taken in pieces of 4 KB, so it needs one block of 32 KB and one of 16 KB.
- Docs: `docs/Manual.pdf` in the repository (made by `tools/Build-ManualPdf.py`), linked from the README.
- `tools/Build-ManualPdf.py` in the current house style: the author on the cover, *italic*, chapter leads over several lines, `\|` in tables, the cover picture at most 80 mm high; the first paragraph is the cover's lead; symbols Segoe UI lacks (↻, ✕) from Segoe UI Symbol; `code` in a table header stays readable, and table columns are as wide as their longest `code` word.
- Manual, Mechanical design: the photos show the box labelled Audio-DSP-Lab (the same photos as the article), with captions to match; the photo from above is gone, the box's other side with its panel connector is new.
- `tools/Build-ManualPdf.py`: a section heading followed by a picture goes with it to the next page.

## 1.8 — RTTY and weather fax

Board firmware 1.8, protocol 1 (new commands and events only), application 1.8, panel firmware 1.8.

- Receiver: **RTTY and weather fax decoders** on the board (design/rtty-fax.md), the SDR-IQ Receiver's DWD RTTY and WEATHER FAX decoders ported to C++: from the down-converter's output, with the station's listed frequency on the IF and an AFC of ±300 Hz. RTTY: 50 baud ITA2, shift 85 to 850 Hz, both polarities decoded side by side (DWD sends mark on the lower tone). Fax: 60 to 240 lines a minute, IOC 288 or 576, start and stop tones, phasing, slant. New parameters `decoder`, `rtty-shift`, `rtty-polarity`, `fax-lpm`, `fax-ioc`, `fax-slant`, `decoder-afc`; requests `rtty`, `fax`, `fax events`; events `! rtty`, `! decoder`, `! fax`. About 4 to 5 % of a block of CPU and 20 to 30 KB of heap while one runs.
- Receiver: the test signal sends RTTY (a test text) or fax (a test chart) besides the tone (`test-mode`).
- Fax lines: the phased line is the end of one received line and the start of the next, so a chart has no one-line step at the phase column (the SDR-IQ Receiver rotates within one line).
- Application: a **Decoder** view on the Receiver page: the RTTY text with its daily log and the ZCZC..NNNN messages saved on their own, the weather chart as it arrives, saved as PNG; the simulator plays a DWD text and a chart; screenshots `receiver-rtty.png` and `receiver-fax.png`.
- Panel: decoder keys on the receiver page, RTTY's last lines and the chart's newest rows; the `scroll` test command.
- Docs: `docs/Implementation-Details.md`, also as `docs/Implementation-Details.pdf` (made by `tools/Build-ManualPdf.py`; its diagrams by `tools/Make-DesignFigures.py`): how the board, the DSP programs, the firmware, the protocol, the signal processing, the receiver, the panel and the application are built. The release package carries the PDF.
- Manual: the receiver starts at an IF of 10 kHz (a step still said 12 kHz). The PDFs' cover says seven applications.

## 1.7.2 — one panel image for both CYDs

Board firmware 1.7 (unchanged), protocol 1, application 1.7.2, panel firmware 1.7.2.

- Panel: finds out at start-up which display the CYD carries: it reads the controller's ID (ILI9341: D3h through D9h, ST7789: 04h) and drives the one it finds, so one image serves both CYD versions. `DISPLAY_ST7789` only decides for a display that gives no ID; the start-up log names the controller and the raw ID reads. Checked on the two-USB CYD with the ILI9341-fallback image: ST7789 found, picture, colours and touch right; on the one-USB CYD: ILI9341 found.

## 1.7.1 — the panel on the two-USB CYD

Board firmware 1.7 (unchanged), protocol 1, application 1.7.1, panel firmware 1.7.1.

- Release: a second panel image for the CYD with two USB ports (micro-USB and USB-C) and its ST7789 display, `AudioDspLabPanel-ST7789-merged.bin`; `Flash-Panel.cmd COMn -ST7789` writes it. `DISPLAY_ST7789` and `DISPLAY_INVERT` can now come from the build.
- Panel: built with `DISPLAY_ST7789` for the two-USB CYD, the firmware no longer inverts the ST7789's colours (checked on such a board: picture, touch and colours right); a new `DISPLAY_INVERT` in `Config.h` inverts them for a batch that needs it. Panel guide and manual say so.

## 1.7 — the receiver's IF back at 10 kHz

Firmware 1.7, protocol 1 (unchanged), application 1.7, panel firmware 1.7.

- Receiver: the **IF** starts at **10 kHz** again (1.6: 12 kHz). With I/Q, 12 kHz is a quarter of the sample rate, where a front end's third-order products fold onto the image and cap the image null (56 dB against 67 dB at 10 kHz on the author's bench); 10 kHz keeps clear of that and of the noise near a front end's LO. An IF front end sets the dial to its own IF.
- Docs: the manual, the installation guide and the protocol give 10 kHz as the default and explain why; screenshots of the application and the panel at 1.7.

## 1.6 — the receiver as a backend only

Firmware 1.6, protocol 1 (unchanged), application 1.6, panel firmware 1.6.

- Receiver: the application no longer drives a front end. The **Front end on** card (the author's test front end: an Arduino Uno with the Si5351A), the RF dial and its tuning, the 20 m band warning and `app/tools/RxTuneCheck` are removed; the front end is entirely yours. **Null image** and the I/Q correction stay.
- Receiver: the dial is called **IF** in the application and on the front panel (the protocol's parameter stays `offset`), and it starts at **12 kHz** instead of 10 kHz.
- Docs: what a front end should deliver is one simple rule now, about **1 mV amplitude** at K2 (the S-meter reads about −63.5 dBFS); the manual's sections on the test front end, its card, the Uno's commands and its measurements are removed. The installation guide has a short section on connecting a front end.

## 1.5 — the SDR receiver

Firmware 1.5, protocol 1 (new requests, events and errors only), application 1.5, panel firmware 1.5.

- **The receiver**, application 0x07 (`receiver`, "SDR receiver"): an SDR receiver backend from the IF on, the receiver chain of the author's TMS320C6713 DSP-Box on the ESP32, defined at its input K2: a real IF on K2 left, or I and Q (I left, Q right), from your front end. At K2, in 2.4 kHz: full scale 2.98 Vpp (+2.7 dBu), noise-equivalent input 3.7 µV RMS (−106 dBu) per channel with I/Q and 5.4 µV RMS (−103 dBu) with an IF, 10 dB S/N at 12 and 17 µV RMS, a dynamic range of about 109 and 106 dB; the I/Q correction covers ±3 dB and ±10°, with an image rejection of its own above 130 dB. The IF or I and Q go untouched to the DSP's serial output; the ESP32 down-converts them to 12 kHz complex (DC removal, I/Q correction), filters the channel, runs a hang AGC with look-ahead and the S-meter, demodulates AM, USB, LSB, CW or FM, reduces the noise (LMS or spectral), mutes with the squelch and interpolates back to 48 kHz; the audio goes back to the DSP through the equalizer and volume to K3 and K4. Offset ±21 kHz, filter edges ±5.5 kHz; the internal test signal (tone, noise, keying, I/Q errors) for checks without a front end. 15 to 31 % of one core.
- Channel filters of up to 511 complex taps, designed on the board from two edges and the stop band (Kaiser) in a background task and switched in without a click, run as a partitioned FFT convolution (`RxChain.cpp` at -O2, esp-dsp's FFT): a tenth of the direct form's time.
- Firmware: the new DSP image `DspImageReceiver.h` from the SigmaStudio project `sigmastudio/Receiver` (the Radio project plus `SerialOutL` / `SerialOutR` from ADC0 / ADC1; recipe `Receiver-Instructions.md`). New requests `meter` (S-meter, AGC gain, FM offset, squelch, audio level, CPU load, spectral NR gain), `rxfilter` (the filter in force; `load`, `data`, `end <crc32>` for a filter designed on the PC, float32 values, CRC-32 as zlib's) and `diag rx`; the event `! meter`, five times a second; new errors `count-wrong`, `crc-wrong`, `not-loading`. `diag capture` and `diag record` answer `busy` while the receiver runs.
- Pots in the receiver: P1 the filter width (100 Hz to 11 kHz, logarithmic), P2 the NR level (0 to 30 dB), P3 the squelch (off over the first 5 %, then −130 to −30 dBFS), P4 the volume. With **Last application** the receiver comes up at power-up with its defaults (USB, offset +10 kHz) and its output on.
- Application: a **Receiver** page with three views. **Receiver**: mode keys, the offset dial, which with the author's test front end (a QRP Labs module whose Si5351A an Arduino Uno with the author's sketch SDRFrontend 1.0 drives on its own USB port) becomes an RF dial that tunes the front end and the offset together, keeping the station 6 to 18 kHz above the front end and re-centring it at +10 kHz; the S-meter and meters, the filter, AGC, noise reduction, squelch, the input with its I/Q correction and **Null image**, the card for the test front end (port, LO drive, crystal correction), the equalizer. **Filter**: the channel filter's response with draggable edges and stop band, **Measure** with the test tone and the S-meter, the test tone. **Designer**: mask filters (bands at any gain, templates) designed on the PC and downloaded, CSV import and export, designs kept on the PC. The simulator runs the receiver and a simulated test front end; `app/tools/RxTuneCheck` checks the tuning on the bench.
- Panel: a **Receiver** page: an offset dial of five digits (tap a digit, − and +, or drag along the dial), the S-meter bar with the squelch's mark and the AGC gain (the FM offset in FM), the squelch's dot, mode keys, width keys that suit the mode with a passband sketch, the noise reduction keys with the CPU load; the other values as tiles below. Home has seven application keys. USB command `digit <n>` for screenshots.
- Docs: the manual's chapter "The receiver" (what the receiver expects at K2: inputs, full scale, noise and sensitivity, frequencies for an IF and for I/Q, band-limiting, I/Q balance, and what a front end should deliver; what you need, wiring, the three views, the pots, levels and sensitivity; the author's test front end with its card and the Uno's commands as an optional example), the receiver in the protocol, the front panel guide, Building and SigmaStudio; the Receiver project's recipe. With the author's test front end the receiver reaches about −108 dBm in 2.4 kHz (−102 dBm with the generator's own noise in the channel).

## 1.4 — serial terminals

Firmware 1.4, protocol 1 (requests may also end with CR; terminal mode), application 1.4 (unchanged but for its number), panel firmware 1.4.

- Serial terminals such as PuTTY and Tera Term work with their default settings. A request may end with CR alone, as their Enter key sends it, besides LF and CR LF; before, the board waited for an LF and stayed silent. The same holds over WiFi through the panel. A request ending with CR alone puts the port into terminal mode: the board echoes what is typed, takes Backspace and ends its lines with CR LF. A request ending with LF, as programs send it, switches the port back.

## 1.3 — the front panel's spectrum

Firmware 1.3 (unchanged but for its number), protocol 1, application 1.3 (unchanged but for its number), panel firmware 1.3.

- Panel: the THD and Spectrum views draw the whole spectrum, all 256 points instead of 64, from 0 to −120 dBFS (was −140) with a grid line every 20 dB, and the plot grows while the values show; the values in a smaller font. Harmonics now stand as spikes of their own.
- Panel: the plots' grid lines are a little brighter, on every page with a plot (equalizer, analysis, synthesizer).
- Panel: a spectrum answer the panel could not take in whole no longer shows with points missing (a straight line across them): the panel's receive buffer holds a whole answer (16 KB), and an answer with a line lost keeps the spectrum shown.

## 1.2 — analysis with THD and spectrum, the DSP's true clock

Firmware 1.2, protocol 1 (new requests and events only), application 1.2, panel firmware 1.2.

- `diag heap` reports the ESP32's free heap, its largest free block and the lowest free since the start.
- A failed EEPROM read is tried again after the firmware frees the I2C bus (clocks out a byte a device was left sending, then a STOP); `diag boot` reports the reset reason, the bus lines at the start and the EEPROM reads that failed since.
- Docs: a front panel with its own supply half-powers the board's ESP32 through its cable while the board is unplugged, and the next power-up is not clean (the board silent until EN, or `eeprom-failed` in the SigmaStudio mode). Switch both together.
- Panel: the panel drives its TX line only while the board's TX line lives. It lets the line go (high-Z) within a tenth of a second of the board losing power, so it no longer feeds an unplugged board, and the board powers up cleanly with the panel on its own supply (5 of 5 replugs `power-on 0x01`). A board that loses power is noticed at once rather than after an unanswered request.
- **The DSP's clock is right now.** The ESP32 gave the ADAU1701 24.576 MHz instead of 12.288 MHz: on the ESP32 the MCLK pin carries the APLL itself, which the I2S driver runs at twice the port's MCLK. The DSP ran at twice its rating, and its converters made sporadic single-sample errors (about 4 % THD in a loopback, hidden from the Frequency Response by its band-pass). All three clock sources (the firmware's own, the generator's and synthesizer's, the radio's) now ask for 128 x fs, so 256 x fs reaches the DSP. The DSP samples at 48 kHz (at the stream's rate while the radio plays) and its core runs at 96 kHz, twice the sample rate, not four times; every DSP frequency is computed for that rate, also in the application's and the panel's equalizer curve. The loopback now measures 0.014 % THD, and the Frequency Response sweep is flat within 0.3 dB from 20 Hz to 20 kHz. A Frequency Response reference kept before this change was measured at the old rate: keep it again.
- **Response is now Analysis**, with three parts: **Frequency Response** (the sweep, as before), **THD** and **Spectrum**. The application, the panel, the docs and the SigmaStudio project carry the new name (`sigmastudio/Analysis`, `Analysis-Instructions.md`, `ADAU1701_Analysis.dspproj`, `DspImageAnalysis.h`); the protocol keeps the application's word `analyzer`, so scripts go on working. Its title in `apps` is "Analysis".
- **THD** in the analysis: `thd start` measures continuously what returns on the line input, about every 1.6 s: per channel the fundamental's level, THD (H2 to H10 below 20 kHz) and THD+N (20 Hz to 20 kHz), `harmonics` gives each harmonic, `spectrum points` a spectrum of up to 256 points; `! thd` reports each result. 8192 frames per FFT (esp-dsp), Blackman-Harris window, 4 captures averaged per channel, the tone on an FFT bin; about 82 KB of heap while it runs, in blocks small enough to fit after the radio has played (the radio leaves the heap at about 193 KB in smaller pieces). A K3→K2 loopback measures, at `level` -20 dB (-27 dBFS at the input), THD+N -66 dB (0.05 %) with the harmonics in the noise (THD below -81 dB); at 0 dB (-7 dBFS) THD+N -75 dB (0.017 %) and THD -76 dB, H2 -81 and H3 -78 dBc: the converters' own. New errors `busy` and `no-memory`.
- **Spectrum** in the analysis: `spectrum start` measures what comes on the line input without a tone of its own (the output and the tone stay as they are), with THD's FFT: per channel the RMS from 20 Hz to 20 kHz (`spectrum`, `! spectrum`), the five strongest peaks (`spectrum peaks`) and the spectrum (`spectrum points`). The board's open input: about -97.5 dBFS RMS, mains hum near 50 Hz around -105 dBFS. In the application **Measure: Spectrum** (RMS, the strongest peak per channel, the five peaks marked in the spectrum); on the panel a third view, **Spec**.
- How THD gets its samples: the analysis' DSP program also sends both line inputs, untouched, to the DSP's serial output (SerialOutL on DIG0, SerialOutR on DIG1: MP6, with the clocks on MP10 and MP11), which the ESP32 receives on its second I2S port (GPIO32, 13, 19). The firmware carries the new image; the band-pass cells and the readback settings moved and are taken over. `Analysis-Instructions.md` step 8 describes the serial output.
- The application's analysis page: **Measure: Frequency Response | THD**; THD shows the spectrum (the tone and its harmonics marked), THD and THD+N per channel in % and dB, and the harmonics. The panel's analysis page: a **Resp** / **THD** / **Spec** key in the plot's corner, Start/Stop, the spectrum below the keys; while THD or Spectrum measures, its values (THD, THD+N and level, or RMS and the strongest peak, per channel) take the tiles' place. A measurement started elsewhere shows itself. A sweep or THD started on one port now reports the output going on to the others.
- Docs brought up to date: the installation guide has a first measurement with the analysis (the board's own floor) and new troubleshooting rows; the manual has THD and Spectrum examples for the console and Python, the analysis' troubleshooting and a technical note on the line input's path to the ESP32; Building describes the DSP's clock and the measurement's memory. The overview drawing shows the front panel, on its own and as the PC's WiFi link (`tools/Make-Overview.py` draws it now), and the manual's front panel chapter carries the wiring and flashing too. The PDFs of the manual and the installation guide are built again.
- **Mechanical design**: the 3D-printed enclosure for the board and the front panel in `CAD` (STL: the box's base and lid, the panel's case and front plate), a manual chapter with photos of the built Audio-MiniLab (the box on its own, all the parts, the empty panel case with the connector between box and panel, the complete assembly) and pictures of the parts drawn from the STL files (`tools/Render-Cad.py`).
- Diagnostics for the serial output and the heap: `diag clocks` (the serial output's clocks and its data pin), `diag capture` (levels from the DC offset, frequency, DC), `diag record` (contiguous frames), `diag thd-test` (the THD analysis on a synthetic signal), `diag blocks` (the heap's free blocks). New error `no-clock`.

## 1.1 — front panel and WiFi control

Firmware 1.1, protocol 1 (new requests and events only), application 1.1, panel firmware 1.1.

- **A front panel** on an ESP32-2432S028R ("CYD") display board, on a three-wire cable to the board (docs/Panel.md): the home screen and a settings screen (pot control, power-up, brightness); each application's parameters as tiles with a value editor; the output switch; a knob strip in the knob colours whose knobs open the value their pot plays; the equalizer's curve; station keys with names and the stream title for the radio; Start/Stop, progress, a plot and a measurement cursor for the analyzer; section keys with the filter's and the envelopes' graphs for the synthesizer. It connects and reconnects by itself and follows changes made by the pots, the PC application and scripts live. `Flash-Panel.cmd` flashes it; the release carries its image.
- **WiFi control through the panel:** the panel joins the board's WiFi networks and takes the PC application on TCP port 7000 (`audio-dsp-lab.local`). The application's port list offers "Network: <address>", set up in the WiFi dialog's new Front panel section.
- **The board's panel port:** a second protocol port on UART2 (GPIO37 RX, GPIO4 TX, 115200 baud); a value one port sets reaches the other as an event. New: `wifi secrets` (panel port only), the `panel` request, and the `! wifi` and `! panel` events. The synthesizer's MIDI port no longer claims GPIO4.
- **The manual** has a chapter on the front panel, with screenshots taken from the panel itself (`tools/Capture-PanelScreen.ps1`).

## 1.0 — first public release

Firmware 1.0, protocol 1, application 1.0.

- Six applications for the Elektor Audio-DSP-FX board: generator, equalizer, internet radio, response analyzer, SigmaStudio mode, synthesizer.
- The generator makes its signal on the ESP32: sine, rectangle, triangle, saw, inverse saw and noise, band-limited, with a width for the rectangle and the triangle; its pots follow the other applications (P1 waveform, P2 frequency, P3 width, P4 amplitude).
- A line-based text protocol on the USB serial port (921600 baud) with self-describing parameters and events instead of polling.
- WiFi networks for the radio are entered from the PC and kept on the board; no credentials are compiled into the firmware.
- Windows application with one page per application, the board's pots shown live, stored settings, a protocol console and a built-in board simulator.
- The synthesizer page draws the filter's response and the two envelopes beside their dials, like the equalizer's curve.
- Three themes for the window: Classic, Studio dark and Studio light; the pot knobs in the knob-cap colours P1 blue, P2 green, P3 yellow, P4 red.
- Python client `tools/adl.py`; flash tool and release builder.

Audio-DSP-Lab grew out of the author's Audio-MiniLab, an instrument of a private lab automation system; this release is the standalone version, with its own protocol and PC application.
