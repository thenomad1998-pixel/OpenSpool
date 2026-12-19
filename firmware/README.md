# OpenSpool — ESP32-S3 SuperMini build (X2D)

A fork of [OpenSpool](https://github.com/spuder/OpenSpool) (branched from upstream commit
`c060a06`, OpenSpool 1.21.2). Everything lives in `firmware/`. It adds a build for a single-reader OpenSpool on an
ESP32-S3 SuperMini, with a switch that picks which AMS slot a tag goes to.

**Entry point:** `supermini.yaml`. The web UI shows the version as `1.21.2-supermini`.

## Build and flash

Use ESPHome **2025.8.1**, the version OpenSpool pins. Newer ESPHome removed APIs OpenSpool uses.

```powershell
python -m venv venv-esphome
venv-esphome\Scripts\pip install esphome==2025.8.1
cd firmware
..\venv-esphome\Scripts\esphome run supermini.yaml
```

The first flash is over USB. After that you can flash over Wi-Fi:
`esphome upload supermini.yaml --device <reader IP>`.

On Windows, if the build fails with long-path errors, clone to a short folder or add
`build_path: C:/esphome-build/openspool` under `esphome:` in `supermini.yaml`.

Copy `secrets.yaml.example` to `secrets.yaml` and fill it in.

Wi-Fi comes from `secrets.yaml` (`wifi_ssid`, `wifi_password`; 2.4 GHz only). It holds
your Wi-Fi password in plain text: keep it out of anything you share. Printer IP, access
code and serial number are entered on the device's web page.

## Wiring

| Part | SuperMini pin | Notes |
|---|---|---|
| PN532 SCK / MISO / MOSI / SS | GPIO12 / 13 / 11 / 10 | Direct, no shifter. Switches on **SPI**; power-cycle after changing them |
| PN532 VCC / GND | 5V (or 3V3) / GND | |
| WS2812 LED DIN | GPIO9 → shifter LV1, HV1 → DIN | Shifter LV = 3V3, HV = 5V; LED VCC = 5V |
| Slot switch | GPIO8 and GND | Internal pull-up, no resistor |

## Using it

- **Short press** (under 1 s): next slot. The LED shows it: AMS 1 red, AMS 2 green,
  AMS 3 blue, AMS 4 yellow, External white (the left nozzle's external spool). The slot is also an **AMS Slot** dropdown
  on the web page, and it's remembered across reboots.
- **Hold 10 s**: factory reset.
- **Tap a tag**: it's sent to the selected slot. The LED blinks the slot colour 3 times
  once the printer answers success; magenta for 1 s means it isn't an OpenSpool tag,
  the printer refused it, or the printer couldn't be reached.
- **Tap first, then load**: an AMS slot refuses filament settings while it's empty.
  If the printer reports the selected slot empty, the reader holds the filament (the
  LED slowly blinks the slot colour) and sends it a few seconds after the spool is
  loaded. It gives up after 2 minutes; a new tap replaces the held filament.
- The reader stays connected to the printer (`mqtt_keep_connected: 'true'` in
  `supermini.yaml`). `'false'` connects only while sending, but on the X2D the client
  reconnected by itself after being disabled, so it isn't used.
- The log shows the printer's replies to commands and, after connecting and after each
  send, the AMS units and trays it reports.

### Tags with your own slicer preset

Tags may carry an optional `"tray_info_idx"`: a Bambu/Orca filament preset code. It
replaces OpenSpool's generic preset for that type, so the printer and Orca load your own
preset. Set it with **Filament Preset Code** on the web page, or write it with a phone app:

```json
{"version":"1.0","protocol":"openspool","color_hex":"DB011C","type":"PCTG","min_temp":240,"max_temp":270,"brand":"3D-Fuel","tray_info_idx":"P9e57294"}
```

An Orca user preset's code is its `filament_id`, in
`%APPDATA%\OrcaSlicer\user\<id>\filament\base\<preset>.json`. Recreating a preset gives
it a new ID. Stock OpenSpool readers ignore the field and use the generic preset.

## Hardware tests

Before flashing OpenSpool, `hardware-tests/` checks each part on its own, using PlatformIO:

- `pn532_test`: prints the PN532 firmware version and the UID of any tag you tap.
- `led_test`: cycles the LED through red, green, blue, yellow and white.
- `button_test`: prints each switch press and release.

Run one with `pio run -t upload -t monitor` from its folder.

## Changes from stock OpenSpool

**Changed OpenSpool files** (general fixes and features, not specific to this board):

| File | Change |
|---|---|
| `conf.d/mqtt_bambu_lan.yaml` | Also trusts **BBL Device CA N6-V2** (under BBL CA2 RSA), the CA newer printers such as the X2D use. Without it the connection fails with TLS error `0x2700`. New `mqtt_keep_connected` option (default `'true'`, stock behaviour) and a `send_to_printer` script that, when it's `'false'`, connects only while sending. Logs the printer's replies and AMS trays, tracks which AMS slots are loaded, and holds a scan for an empty slot until it's loaded. |
| `conf.d/bambu_printer.yaml` | **X2D** added to Printer Model (at the end, so saved choices don't shift). The setting is still unused by OpenSpool itself. Only connects on setting changes when `mqtt_keep_connected` is `'true'`. |
| `bambu.h` | A tag's optional `tray_info_idx` overrides the type/brand preset lookup. |
| `conf.d/filament.yaml` | New **Filament Preset Code** field. It clears when type or brand changes, so it can't carry over to another filament. |
| `conf.d/automation.yaml` | NFC Preview and Upload Settings include the preset code; Upload Settings sends to the selected slot instead of the external spool, through `send_to_printer`. Filament types missing from the web page's preset table (PCTG, PP, PE, ...) use the `bambu.h` table instead of keeping the previous type's code. |
| `conf.d/led-external.yaml` | Adds the missing **Breathing Green** effect that a script referenced (newer ESPHome rejects the config without it). |

**New files** (this board and the slot picker):

| File | Purpose |
|---|---|
| `supermini.yaml` | Board (4 MB flash), pins, Wi-Fi, version label |
| `secrets.yaml.example` | Template for `secrets.yaml` (which git ignores) |
| `hardware-tests/` | PlatformIO sketches to check the reader, LED and switch one at a time |
| `common-supermini.yaml` | Copy of `common.yaml` using the slot-aware reader and showing the slot colour after boot |
| `conf.d/pn532_rfid-slot.yaml` | Copy of `pn532_rfid-solo.yaml`: sends tags to the selected slot, slot-colour LED feedback, preset code in Write NFC; holds scans for empty AMS slots; ignores a failed re-read of a tag just read |
| `conf.d/slot_picker.yaml` | AMS Slot dropdown, GPIO8 switch, slot colours, factory reset on 10 s hold |

**Unused upstream files** are kept as they were, so merging upstream updates stays easy: `common.yaml`, `openspool-mini.yaml`, `openspool-ams.yaml`, the
`lolin_*` and `esp32-s3-devkitc-1.yaml` board files, `conf.d/pn532_rfid-solo.yaml`,
`conf.d/pn532_rfid-ams.yaml`, `conf.d/button.yaml`, `components/`, `Makefile`,
`manifest.json`.
