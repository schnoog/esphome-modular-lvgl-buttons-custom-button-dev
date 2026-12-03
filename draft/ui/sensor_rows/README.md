[← Back to draft overview](../../README.md)

# ui/sensor_rows

Read-only tile with four rows `icon | title | value` — e.g. a heating overview with storage and
boiler temperature, pressure and burner state. Each row can show a number, raw text, or an
on/off state with its own icon and colour.

## Files

| File | Purpose |
|---|---|
| `remote_onlineimage.yaml` | Four HA entities (state read as text, so sensor and binary_sensor both work) |
| `local_onlineimage.yaml` | Four components on this device (sensor, text_sensor or binary_sensor) |
| `_core_onlineimage.yaml` | Internal – the tile itself |

## Variables

Per row, N = 1 … 4:

| Variable | Required | Description |
|---|---|---|
| `rowN_entity` | ✅ | HA entity (remote) or component ID (local) |
| `rowN_title` | — | Text between icon and value (default: none) |
| `rowN_icon` | — | Glyph, e.g. `$mdi_thermometer` |
| `rowN_mode` | — | `numeric` (value with precision + unit) / `binary` (on/off text and icon) / `text` (raw state). Default: `numeric` |
| `rowN_unit` | — | Unit after the number, e.g. `"°C"`, `"bar"` |
| `rowN_precision` | — | Decimals in numeric mode (default: `1`) |
| `rowN_on_text`, `rowN_off_text` | — | Binary: value text (default: `"ON"` / `"OFF"`) |
| `rowN_icon_on`, `rowN_icon_off` | — | Binary: icon per state (default: `rowN_icon`) |
| `rowN_on_color`, `rowN_off_color` | — | Binary: icon colour (default: `$icon_on_color` / `$icon_off_color`) |

Tile:

| Variable | Required | Description |
|---|---|---|
| `uid` | ✅ | Unique identifier — prefixes all IDs, globals and scripts |
| `row`, `column` | ✅ | Grid position (0-based) |
| `row_span` | — | Rows to span (default: `1`) |
| `column_span` | — | Columns to span (default: `2`) |
| `page_id` | — | Parent page (default: `main_page`) |
| `icon_font`, `icon_color` | — | Icon column (default: `$icon_font`, `$label_on_color`) |
| `title_font`, `title_color` | — | Titles (default: `$text_font`, `$label_on_color`) |
| `value_font`, `value_color` | — | Values (default: `$text_font`, `$label_on_color`) |
| `icon_width` | — | Width of the icon column in px (default: `40`) |
| `pad_all`, `radius` | — | Inner padding, corner radius (default: `10`, `25`) |
| `bg_color`, `bg_grad_dir`, `bg_grad_color`, `bg_main_stop`, `bg_grad_stop`, `bg_opa` | — | Background colour / gradient |
| `image_url`, `image_width`, `image_height`, `image_format`, `image_alignment`, `image_x`, `image_y`, `image_opa`, `image_update_interval` | — | Background image (default size `200` × `120`) |

## Usage

```yaml
heating: !include
  file: draft/ui/sensor_rows/remote_onlineimage.yaml
  vars:
    uid: heating
    row: 1
    column: 0
    row1_entity: sensor.water_storage_temperature
    row1_title: "Storage"
    row1_icon: $mdi_water_boiler
    row1_unit: "°C"
    row2_entity: sensor.boiler_temperature
    row2_title: "Boiler"
    row2_icon: $mdi_water_boiler
    row2_unit: "°C"
    row3_entity: binary_sensor.burner
    row3_title: "Burner"
    row3_mode: binary
    row3_icon_on: $mdi_fire
    row3_icon_off: $mdi_fire_off
    row3_on_text: "ON"
    row3_off_text: "OFF"
    row4_entity: sensor.water_pressure
    row4_title: "Pressure"
    row4_icon: $mdi_gauge
    row4_unit: "bar"
    bg_grad_dir: VER
    bg_color: 0x3A1C1C
    bg_grad_color: 0x18213A
```

For the local variant use `local_onlineimage.yaml` with component IDs as `rowN_entity`;
a binary_sensor delivers `"on"` / `"off"` and fits `rowN_mode: binary`.

## Notes

- Binary mode counts `on`, `true`, `open`, `home` and any number > 0 as "on".
- Values show `--` until the first state arrives and while the entity is unavailable/unknown.
- All icons must be in the glyph list of the icon font; fonts need the `°` glyph and the glyphs of non-ASCII titles.
- Script contract of the core: `${uid}_set_1` … `${uid}_set_4` (parameter `x: string`), called by the data source.
