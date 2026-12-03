[← Back to draft overview](../../README.md)

# ui/number

Stepper tile for a number entity: shows the value and changes it with − / + buttons, on top of an
optional online background image.

## Files

| File | Purpose |
|---|---|
| `remote_onlineimage.yaml` | HA `number.*` entity, set via `number.set_value` (not for `input_number.*`, which needs `input_number.set_value`) |
| `local_onlineimage.yaml` | Number component on this device (e.g. template number), set via `number.set` |
| `_core_onlineimage.yaml` | Internal – the tile itself |

## Variables

| Variable | Required | Description |
|---|---|---|
| `uid` | ✅ | Unique identifier — prefixes all IDs, globals and scripts |
| `entity_id` | ✅ | HA entity e.g. `"number.thermostat_hc1_party"` (remote) or component ID (local) |
| `row`, `column` | ✅ | Grid position (0-based) |
| `row_span` | — | Rows to span (default: `1`) |
| `column_span` | — | Columns to span (default: `2`) |
| `page_id` | — | Parent page (default: `main_page`) |
| `text` | — | Label top left |
| `icon` | — | Glyph top right |
| `min_value`, `max_value` | — | Range (default: `0` … `100`) |
| `step` | — | Change per tap (default: `1`) |
| `precision` | — | Decimals (default: `0`) |
| `unit` | — | Unit after the value, e.g. `"h"` |
| `label_font`, `label_alignment` | — | Label (default: `$text_font`, `top_left`) |
| `sensor_font`, `value_alignment` | — | Value (default: `$text_font`, `center`) |
| `button_font` | — | Font of − / + (default: `montserrat_28`, needs the LVGL symbol glyphs) |
| `button_size` | — | Button width/height in px (default: `56`) |
| `button_color`, `button_opa` | — | Button background (default: `0x000000`, `35%`) |
| `label_x/_y`, `value_x/_y`, `icon_x/_y` | — | Fine offsets (default: `0`) |
| `bg_color`, `bg_opa`, `bg_grad_dir`, `bg_grad_color`, `bg_main_stop`, `bg_grad_stop` | — | Background colour / gradient |
| `image_url`, `image_width`, `image_height`, `image_format`, `image_alignment`, `image_x`, `image_y`, `image_opa`, `image_update_interval` | — | Background image (default size `256` × `150`) |

## Usage

```yaml
# Remote — heating party mode in hours
heating_party: !include
  file: draft/ui/number/remote_onlineimage.yaml
  vars:
    uid: heating_party
    entity_id: "number.thermostat_hc1_party"
    row: 1
    column: 6
    text: "Party"
    max_value: 48
    unit: "h"

# Local — template number on this device
brightness_step: !include
  file: draft/ui/number/local_onlineimage.yaml
  vars:
    uid: brightness_step
    entity_id: my_template_number
    row: 2
    column: 0
    min_value: 0
    max_value: 10
```

## Notes

- A tap updates the shown value immediately (several quick taps add up) and sends it; the next state from the entity overwrites it.
- The value is clamped to `min_value` … `max_value`. `--` is shown until the first state arrives or while the entity is unavailable.
- Local: set `min_value` / `max_value` / `step` to match the component.
- Remote: enable **"Allow the device to perform Home Assistant actions"** in the HA ESPHome integration options.
- Script contract of the core: `${uid}_set_value(x: float)` (data source), `${uid}_send` (remote / local file), `${uid}_step(delta: float)`, `${uid}_show_value`.
