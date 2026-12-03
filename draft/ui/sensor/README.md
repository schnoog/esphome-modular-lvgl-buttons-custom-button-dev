[← Back to draft overview](../../README.md)

# ui/sensor

Read-only tile that shows one live numeric value on top of an optional background image
(downloaded from a URL). A tap can open the history chart popup.

Like the library's `ui/sensor`, plus: background image, colour gradient, free positioning of
icon / label / value, and the history chart.

## Files

| File | Purpose |
|---|---|
| `remote_onlineimage.yaml` | Home Assistant sensor entity (or one of its attributes) |
| `local_onlineimage.yaml` | Sensor component on this device (also a text_sensor with a number, binary_sensor → 1 / 0) |
| `_core_onlineimage.yaml` | Internal – the tile itself, shared by both |

## Variables

| Variable | Required | Description |
|---|---|---|
| `uid` | ✅ | Unique identifier — prefixes all IDs, globals and scripts |
| `entity_id` | ✅ | HA entity e.g. `"sensor.outdoor_temperature"` (remote) or ESPHome component ID (local) |
| `row`, `column` | ✅ | Grid position (0-based) |
| `row_span`, `column_span` | — | Cells to span (default: `1`) |
| `page_id` | — | Parent page (default: `main_page`) |
| `attribute` | — | HA attribute instead of the state (remote only) |
| `text` | — | Label (hidden if omitted) |
| `icon` | — | MDI glyph (hidden if omitted) |
| `unit` | — | Unit appended to the value, e.g. `"°C"` (default: none) |
| `precision` | — | Decimal places (default: `1`) |
| `history` | — | `6h` / `1d` / `7d` — tap opens the history chart (needs [popup/history_chart.yaml](../popup/README.md)) |
| `history_entity` | — | Local only: HA entity whose history is shown (the history always comes from HA) |
| `label_font`, `sensor_font` | — | Fonts for label and value (default: `$text_font`) |
| `icon_alignment`, `label_alignment`, `value_alignment` | — | LVGL alignment (default: `top_left` / `bottom_left` / `top_right`) |
| `icon_x/_y`, `label_x/_y`, `value_x/_y` | — | Fine offset in px (default: `0`) |
| `image_url` | — | Background image URL (no image if omitted) |
| `image_width`, `image_height` | — | Image is scaled to fit this box (default: `128` × `128`) |
| `image_format` | — | `AUTO` / `PNG` / `JPEG` / `BMP` / `QOI` (default: `AUTO`) |
| `image_alignment`, `image_x`, `image_y` | — | Image position (default: `center`, `0`, `0`) |
| `image_opa` | — | Image opacity, e.g. `60%` (default: `COVER`) |
| `image_update_interval` | — | Re-download interval, e.g. `15min` (default: `never`) |
| `bg_color` | — | Background colour (default: `$button_off_color`) |
| `bg_grad_dir`, `bg_grad_color` | — | `NONE` / `VER` / `HOR` and second colour (default: `NONE`, `bg_color`) |
| `bg_main_stop`, `bg_grad_stop` | — | Gradient stops 0..255 (default: `0` / `255`) |
| `bg_opa` | — | Background opacity (default: `COVER`) |

## Usage

```yaml
# Remote — HA sensor with image and 1-day history on tap
power_now: !include
  file: draft/ui/sensor/remote_onlineimage.yaml
  vars:
    uid: power_now
    entity_id: "sensor.power_consumption"
    row: 0
    column: 0
    column_span: 2
    unit: "W"
    precision: 0
    history: 1d
    image_url: "http://homeassistant.local:8123/local/images/power.png"
    image_width: 256
    image_height: 150
    bg_grad_dir: VER
    bg_color: 0x2C5A6A
    bg_grad_color: 0x18213A

# Local — sensor on this device
cpu_temp: !include
  file: draft/ui/sensor/local_onlineimage.yaml
  vars:
    uid: cpu_temp
    entity_id: cpu_temperature      # your sensor: component id
    row: 0
    column: 2
    text: "CPU"
    unit: "°C"
```

## Notes

- The background image is downloaded once the network is up (retried until it succeeds) and stays hidden until then.
  RAM: width × height × 3 bytes (RGB565 + alpha), 128 × 128 ≈ 48 kB.
- The tile is only tappable when `history` is set.
- Script contract of the core: `${uid}_set_value(x: float)` (called by the data source) → `${uid}_sync_state`.
