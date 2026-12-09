# esphome-modular-lvgl-buttons – custom tiles (dev)

Additional tile types, pages and popups for
[agillis/esphome-modular-lvgl-buttons](https://github.com/agillis/esphome-modular-lvgl-buttons),
developed and tested on my own smart home panels.

## Background

I like the idea behind **esphome-modular-lvgl-buttons**: build a touchscreen
control panel for Home Assistant with [ESPHome](https://esphome.io/) +
[LVGL](https://lvgl.io/) by including one YAML file per tile. But for my
displays some kinds of tiles were missing: sensor tiles with background
images and history charts, area tiles with several values, image-based
switches, number steppers, a calendar, a weather forecast, camera previews,
a clock, a now-playing tile and more.

This repository holds those additional tiles. They follow the conventions of
the library (one `!include` per tile, `${uid}_` prefix on every ID,
`row` / `column` grid placement, theme variables), so they can be mixed
freely with the library's own tiles and could move into the library later.

The library itself is **not** part of this repository. It is expected in a
sub-folder called `esphome-modular-lvgl-buttons/` (see [Setup](#setup-for-testing)).

## What's included

| Folder | What it is | local | remote |
|---|---|:-:|:-:|
| [draft/ui/sensor](draft/ui/sensor/README.md) | Single value tile with background image, optional history chart | ✅ | ✅ |
| [draft/ui/sensor_area](draft/ui/sensor_area/README.md) | Area tile with two or three values (e.g. temperature + humidity) | ✅ | ✅ |
| [draft/ui/sensor_rows](draft/ui/sensor_rows/README.md) | Four rows (icon / title / value) in one tile | ✅ | ✅ |
| [draft/ui/image_switch](draft/ui/image_switch/README.md) | Tile whose colour, image and text change with the value (text or thresholds) | ✅ | ✅ |
| [draft/ui/button](draft/ui/button/README.md) | Image button, and button with state-dependent look + action | ✅ | ✅ |
| [draft/ui/number](draft/ui/number/README.md) | − / + stepper for a number entity | ✅ | ✅ |
| [draft/ui/calendar](draft/ui/calendar/README.md) | Month calendar with event list (needs a small HA package) | — | ✅ |
| [draft/ui/mealie](draft/ui/mealie/README.md) | Recipe list + recipe view for Mealie (needs a small HA package) | — | ✅ |
| [draft/ui/weather](draft/ui/weather/README.md) | Forecast tile + hourly forecast page | — | ✅ |
| [draft/ui/camera](draft/ui/camera/README.md) | Shared camera snapshot source | — | ✅ |
| [draft/ui/page](draft/ui/page/README.md) | Page navigation tiles (local / online image, camera preview) | — | — |
| [draft/ui/clock](draft/ui/clock/README.md) | Clock tile with a background gradient that follows the time of day | — | — |
| [draft/ui/sendspin](draft/ui/sendspin/README.md) | Now-playing tile for a Sendspin (Music Assistant) group | ✅ | — |
| [draft/ui/popup](draft/ui/popup/README.md) | History chart popup shared by all tiles with `history` | — | ✅ |
| [draft/common](draft/common/README.md) | Internal helpers (local data source) | | |
| [draft/components/lvgl_screenshot](draft/components/lvgl_screenshot/README.md) | HTTP screenshot of the display (with PSRAM fix for ESP32-P4) | | |
| [draft/example_code](draft/example_code/) | Calendar example + Home Assistant packages (calendar, Mealie) | | |

**local** = the tile shows a component on the display itself,
**remote** = the tile shows a Home Assistant entity.
The general conventions (local/remote, `onlineimage`/`localimage`, abstract
scripts) are described in [draft/README.md](draft/README.md); every element
folder has its own README with all variables and an example.

### Example panels

The repository also contains the configurations of my own displays. They
are real-world examples of how the tiles are combined:

| File | Device |
|---|---|
| [ws7panel.yaml](ws7panel.yaml) | Waveshare ESP32-S3-Touch-LCD-7 (800×480) – test display, every tile type on a few pages |
| [newbig.yaml](newbig.yaml) | CrowPanel Advance 10.1" ESP32-P4 (HW v1.2) – multi-page panel, pages in [pages/newbig/](pages/newbig/) |
| [big.yaml](big.yaml) | CrowPanel Advance 10.1" ESP32-P4 (HW v1.0) – same pages as `newbig.yaml` |
| [kitchenwall.yaml](kitchenwall.yaml) | CrowPanel Advance 10.1" ESP32-P4 (HW v1.2) – kitchen wall panel, same hardware as `newbig.yaml`, pages in [pages/kitchenwall/](pages/kitchenwall/) |

[images/](images/) holds the tile background images. Tiles of type
`onlineimage` download them at runtime, so they have to be served somewhere
reachable by the display, e.g. from Home Assistant's `/config/www/images/`
(URL `http://<ha>:8123/local/images/…`).

## Setup for testing

Both repositories are placed in the **same directory**: this repository is
the project folder, and the library is cloned *into* it as
`esphome-modular-lvgl-buttons/`. All includes use this relative path
(`esphome-modular-lvgl-buttons/…` and `draft/…`). The library folder is
listed in `.gitignore`, so it does not end up in this repository.

```
esphome-modular-lvgl-buttons-custom-button-dev/   ← this repository
├── draft/                          custom tiles, pages, popups, components
├── pages/                          page files of the example panels
├── images/                         tile background images
├── ws7panel.yaml, newbig.yaml, …   example device configs
├── secrets.yaml                    your secrets (not in git)
└── esphome-modular-lvgl-buttons/   ← agillis/esphome-modular-lvgl-buttons (not in git)
```

### 1. Clone both repositories

```bash
git clone https://github.com/schnoog/esphome-modular-lvgl-buttons-custom-button-dev.git
```

```bash
cd esphome-modular-lvgl-buttons-custom-button-dev
```

```bash
git clone https://github.com/agillis/esphome-modular-lvgl-buttons.git
```

To update later, run `git pull` in each of the two folders.

### 2. Install ESPHome

ESPHome **2026.11 or newer** is required (older versions lack some LVGL
helpers). A Python virtual environment works well:

```bash
python3 -m venv venv
```

```bash
venv/bin/pip install esphome -U
```

The ESPHome dashboard / Home Assistant add-on works too, as long as both
folders are in its config directory in the layout shown above.

### 3. Create `secrets.yaml`

Create `secrets.yaml` next to the device YAML files. Which keys are needed
depends on the config; the example panels use:

```yaml
wifi_ssid: "..."
wifi_password: "..."
ap_password: "..."
ota_password: "..."
api_encryption_key: "..."
mqtt_broker: "..."
mqtt_username: "..."
mqtt_password: "..."
latitude: "..."
longitude: "..."
sipuser: "..."
sippass: "..."
ha_long_lived_token: "..."
```

### 4. Validate, compile, flash

Start with `ws7panel.yaml` or copy it as the base for your own device. Change
the hardware include, the entity IDs and the image URLs to your setup, then:

```bash
venv/bin/esphome config ws7panel.yaml
```

```bash
venv/bin/esphome run ws7panel.yaml
```

The first flash has to be done over USB, after that OTA works
(`--device <ip>`).

### 5. Home Assistant

- Add the device in the ESPHome integration.
- Tiles that call Home Assistant actions (buttons, number, calendar,
  weather, history chart) need **"Allow the device to perform Home Assistant
  actions"** in the ESPHome integration options of the device.
- The calendar tile needs the Home Assistant package from
  [draft/example_code](draft/example_code/).
- `history: …` on a tile needs [draft/ui/popup/history_chart.yaml](draft/ui/popup/README.md)
  included once.

## Using the tiles in your own config

A custom tile is included exactly like a library tile, only the path points
into `draft/`:

```yaml
packages:
  # library infrastructure
  theme: !include esphome-modular-lvgl-buttons/common/theme/index.yaml
  popup_system: !include esphome-modular-lvgl-buttons/ui/popup/popup_system.yaml
  history_chart: !include draft/ui/popup/history_chart.yaml

  # custom tile: sensor with background image and history chart
  outdoor_temp: !include
    file: draft/ui/sensor/remote_onlineimage.yaml
    vars:
      uid: outdoor_temp
      entity_id: sensor.outdoor_temperature
      page_id: main_page
      row: 0
      column: 0
      text: "Outside"
      unit: "°C"
      image_url: "http://homeassistant.local:8123/local/images/tile_bg_outside.png"
      image_width: 100
      image_height: 120
      history: 1d
```

See the README in each `draft/ui/<type>/` folder for all variables.

## Credits

- [agillis/esphome-modular-lvgl-buttons](https://github.com/agillis/esphome-modular-lvgl-buttons) –
  the library these tiles are built for.
