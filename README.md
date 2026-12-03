# hw-tvbgone-v2r2 — TV-B-Gone kit V2 r2 with an ESP32-C3 SuperMini

A board straddle for the Cornfield Electronics **TV-B-Gone kit V2 r2** carrying
an **ESP32-C3 SuperMini** (ESP32-C3FH4: 4 MB in-package flash, no PSRAM). It
describes the board and parks its pins; what the device does belongs to the
buildable that adds it with `--with spangap/hw-tvbgone-v2r2` —
[tvbgone](../tvbgone) is the first.

Schematic:
<https://github.com/maltman23/TV-B-Gone-kit_V2/blob/main/schematic/TV-B-Gone_kit_v2_r2_PCB_schematic.pdf>

| Function | GPIO | Notes |
|---|---|---|
| IR LEDs | 4 | gate of an IRLU024N MOSFET switching four LEDs at amperes through 1 Ω each: **active high**, short pulses only |
| IR receiver (TSOP38238) | 3 | active low, idles high on the receiver's own pull-up |
| Button S1 | 10 | to ground, internal pull-up |
| Button S2 | 9 | to ground; the C3's boot strap: held at reset, the chip starts in download mode |

The pins are this straddle's own Kconfig (`CONFIG_TVBGONE_*`), set explicitly
in `straddle.yaml`.

## The IR LED pin

Nothing holds the MOSFET off before firmware drives GPIO 4 but a 47 kΩ
pull-down, and LEDs and MOSFET survive only short pulses. So the pin is driven
to its off level first thing in `detect_hw()` — which runs before any
`onStart()` — and again in `TvbGoneBoard::onStart()`, and flashmon's detector
copy does the same. Driving it low is harmless on any other C3 board this image
could land on.

## Detection

`detect_hw()` holds the IR LED pin off, then checks for 4 MB of flash. The IR
receiver probe (its line idling high) is written but disabled until the
receiver is powered from 3.3 V. flashmon's C3 detector carries the copy as
`detect_hw_tvbgone_v2r2`: change one, change the other.

## Board values

- 4 MB flash, `/state` the top 256 KB (`CONFIG_SPANGAP_MAX_FIRMWARE_KB=3840`).
  Moving the floor relocates `/state`, which factory-resets existing devices.
- Wi-Fi transmit power capped at 8.5 dBm
  (`CONFIG_SPANGAP_NET_WIFI_TX_POWER_QDBM=34`): at full power the SuperMini's
  radio fails to authenticate.
- `target: esp32c3`, so the build gets the no-PSRAM profile described in
  spangap-core's [docs/esp32c3.md](../spangap-core/docs/esp32c3.md).
