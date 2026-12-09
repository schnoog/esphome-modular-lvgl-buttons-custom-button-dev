# draft

Additional tiles, pages and popups for [esphome-modular-lvgl-buttons](../esphome-modular-lvgl-buttons/README.md).
They follow the same conventions as the library (one include per tile, `${uid}_` prefix on every ID,
`row` / `column` grid placement, theme variables) and are meant to move into the library later.

## Conventions

- **local / remote** – every entity-bound type has a `remote_*.yaml` (Home Assistant entity) and,
  where it makes sense, a `local_*.yaml` (component on this device). Both share a `_core_*.yaml`
  that holds the tile itself; files starting with `_` are internal and never included directly.
- **image source** – the second part of the file name says where the tile image comes from:
  `onlineimage` = downloaded from a URL (`online_image`), `localimage` = compiled into the firmware (`image:`).
- **Abstract scripts** – a core calls only `${uid}_…` scripts (e.g. `${uid}_set_value`, `${uid}_press`);
  the remote / local file implements them. Each core lists its script contract in its header comment.

## Elements

| Folder | What it is | local | remote |
|---|---|:-:|:-:|
| [ui/sensor](ui/sensor/README.md) | Single value tile with background image, optional history chart | ✅ | ✅ |
| [ui/sensor_area](ui/sensor_area/README.md) | Area tile with two or three values (e.g. temperature + humidity) | ✅ | ✅ |
| [ui/sensor_rows](ui/sensor_rows/README.md) | Four rows (icon / title / value) in one tile | ✅ | ✅ |
| [ui/image_switch](ui/image_switch/README.md) | Tile whose colour, image and text change with the value (text or thresholds) | ✅ | ✅ |
| [ui/button](ui/button/README.md) | Image button, and button with state-dependent look + action | ✅ | ✅ |
| [ui/number](ui/number/README.md) | − / + stepper for a number entity | ✅ | ✅ |
| [ui/calendar](ui/calendar/README.md) | Month calendar with event list (needs a small HA package) | — | ✅ |
| [ui/mealie](ui/mealie/README.md) | Recipe list + recipe view for Mealie (needs a small HA package) | — | ✅ |
| [ui/weather](ui/weather/README.md) | Forecast tile + hourly forecast page | — | ✅ |
| [ui/camera](ui/camera/README.md) | Shared camera snapshot source | — | ✅ |
| [ui/page](ui/page/README.md) | Page navigation tiles (local / online image, camera preview) | — | — |
| [ui/clock](ui/clock/README.md) | Clock tile with a background gradient that follows the time of day | — | — |
| [ui/sendspin](ui/sendspin/README.md) | Now-playing tile for a Sendspin (Music Assistant) group, player on/off + volume tile | ✅ | — |
| [ui/kitchen_timer](ui/kitchen_timer/README.md) | Kitchen timer (countdown on the device, alarm via RTTTL) | — | — |
| [ui/popup](ui/popup/README.md) | History chart popup shared by all tiles with `history` | — | ✅ |
| [common](common/README.md) | Internal helpers (local data source) | | |
| [components/lvgl_screenshot](components/lvgl_screenshot/README.md) | HTTP screenshot of the display | | |
| [example_code](example_code/) | Calendar example + Home Assistant packages (calendar, Mealie) | | |

## Requirements

- ESPHome 2026.11 or newer (the version the displays run; older versions lack some LVGL helpers).
- Tiles that call Home Assistant actions (buttons, number, calendar, weather, history) need
  **"Allow the device to perform Home Assistant actions"** in the ESPHome integration options in HA.
- `history: …` on a tile needs [ui/popup/history_chart.yaml](ui/popup/README.md) included once.
