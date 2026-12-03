[← Back to draft overview](../../README.md)

# ui/image_switch

Tile whose **look** — background colour/gradient, online image and display text — switches with
the value of an entity. Up to four values get their own look (`state_1` … `state_4`); anything
else (e.g. `unavailable`) shows the default look.

Read-only. For a tile that also runs an action on tap, see
[button/remote_imageswitch_onlineimage.yaml](../button/README.md).

## Files

| File | Purpose |
|---|---|
| `remote_onlineimage.yaml` | Value of a Home Assistant entity (or attribute); tap → history chart (optional) |
| `local_onlineimage.yaml` | Value of a sensor / text_sensor / binary_sensor on this device |
| `_core_onlineimage.yaml` | Internal – tile, looks, image downloads (also used by the button variants) |
| `_source_remote.yaml`, `_source_local.yaml` | Internal – data sources |

## Comparison modes

| `mode` | Look N applies when … | Shown text |
|---|---|---|
| `text` (default) | the value **equals** `state_N` (case-insensitive); first match wins | `state_N_label`, otherwise the raw value |
| `numeric` | the value is **greater than** `state_N`; if several match, the **highest** threshold wins (order does not matter) | `state_N_label`, otherwise the number with `precision` + `unit`, `--` without a value |

## Variables

| Variable | Required | Description |
|---|---|---|
| `uid` | ✅ | Unique identifier — prefixes all IDs, globals and scripts |
| `entity_id` | ✅ | HA entity (remote) or component ID (local) |
| `row`, `column` | ✅ | Grid position (0-based) |
| `mode` | — | `text` / `numeric` (default: `text`) |
| `attribute` | — | HA attribute instead of the state (remote only) |
| `row_span`, `column_span` | — | Cells to span (default: `1`) |
| `page_id` | — | Parent page (default: `main_page`) |
| `text`, `icon` | — | Tile name and glyph (hidden if omitted) |
| `history` | — | Remote only: `6h` / `1d` / `7d` — tap opens the history chart |
| `unit`, `precision` | — | Numeric mode only (default: none, `1`) |
| `show_value` | — | `false` hides the value, e.g. when the image already shows the state (default: `true`) |
| `label_font`, `sensor_font` | — | Fonts (default: `$text_font`; text mode needs letter glyphs) |
| `icon_alignment`, `label_alignment`, `value_alignment` | — | Default: `top_left` / `bottom_left` / `top_right` |
| `icon_x/_y`, `label_x/_y`, `value_x/_y`, `image_x/_y` | — | Fine offsets in px (default: `0`) |
| `image_width`, `image_height`, `image_format`, `image_alignment`, `image_opa`, `image_update_interval` | — | Image settings for all looks (default size `128` × `128`) |
| `bg_opa`, `bg_grad_dir` | — | Apply to all looks (default: `COVER`, `NONE`) |

Default look and looks N = 1 … 4:

| Variable | Description |
|---|---|
| `bg_color`, `bg_grad_color`, `image_url` | Default look (also the fallback for looks without their own image) |
| `state_N` | Comparison value (text) or threshold (numeric). **Quote it**: `"on"`, `"off"`, `"0"` — otherwise YAML turns it into a boolean |
| `state_N_label` | Text shown instead of the value |
| `state_N_bg_color`, `state_N_bg_grad_color` | Background of look N (default: default look) |
| `state_N_image_url` | Image of look N (default: `image_url`) |

## Usage

```yaml
# Text — heating circuit state
heat_state: !include
  file: draft/ui/image_switch/remote_onlineimage.yaml
  vars:
    uid: heat_state
    entity_id: "select.thermostat_hc1_mode"
    row: 0
    column: 0
    state_1: "auto"
    state_1_label: "Automatic"
    state_1_image_url: "http://homeassistant.local:8123/local/images/auto.png"
    state_2: "off"
    state_2_label: "Off"
    state_2_bg_color: 0x3A3A3C

# Numeric — battery: discharging (default) / charging (> 0 W), history on tap
battery_power: !include
  file: draft/ui/image_switch/remote_onlineimage.yaml
  vars:
    uid: battery_power
    entity_id: "sensor.battery_power"
    row: 0
    column: 2
    column_span: 2
    mode: numeric
    unit: "W"
    precision: 0
    history: 1d
    bg_grad_dir: VER
    bg_color: 0x5A3426
    image_url: "http://homeassistant.local:8123/local/images/discharging.png"
    state_1: "0"
    state_1_bg_color: 0x2C5A3A
    state_1_image_url: "http://homeassistant.local:8123/local/images/charging.png"

# Numeric — traffic light with three levels
co2: !include
  file: draft/ui/image_switch/remote_onlineimage.yaml
  vars:
    uid: co2
    entity_id: "sensor.office_co2"
    row: 1
    column: 0
    mode: numeric
    unit: "ppm"
    precision: 0
    bg_color: green
    state_1: "1000"
    state_1_bg_color: orange
    state_2: "1500"
    state_2_bg_color: red

# Local — door contact (binary_sensor on this device)
door: !include
  file: draft/ui/image_switch/local_onlineimage.yaml
  vars:
    uid: door
    entity_id: door_contact
    row: 1
    column: 1
    state_1: "on"
    state_1_label: "Open"
    state_1_bg_color: red
    state_2: "off"
    state_2_label: "Closed"
```

## Notes

- All five `online_image`s are always declared; without a URL they get a dummy URL and are never downloaded (no RAM).
- Images are downloaded one after another (no parallel HTTP requests).
- The remote variant references the history chart script, so [popup/history_chart.yaml](../popup/README.md) must be included even without `history`.
- The local data source attaches a callback at boot and converts the value: sensor → `"%g"`, text_sensor → unchanged, binary_sensor → `"on"` / `"off"`.
