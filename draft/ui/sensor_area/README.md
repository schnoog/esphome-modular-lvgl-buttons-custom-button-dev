[← Back to draft overview](../../README.md)

# ui/sensor_area

Read-only "area" tile: an area name plus two or three live values (e.g. temperature, humidity,
air pressure of a room), drawn on top of an optional background image. A tap can open the
history chart popup for the first two values.

## Files

| File | Purpose |
|---|---|
| `remote_double_onlineimage.yaml` | Two HA sensor values |
| `remote_triple_onlineimage.yaml` | Three HA sensor values |
| `local_double_onlineimage.yaml` | Two sensor components on this device |
| `local_triple_onlineimage.yaml` | Three sensor components on this device |
| `_core_double_onlineimage.yaml`, `_core_triple_onlineimage.yaml` | Internal – the tiles themselves |

## Variables

Common to both variants:

| Variable | Required | Description |
|---|---|---|
| `uid` | ✅ | Unique identifier — prefixes all IDs, globals and scripts |
| `row`, `column` | ✅ | Grid position (0-based) |
| `row_span`, `column_span` | — | Cells to span (default: `1`) |
| `page_id` | — | Parent page (default: `main_page`) |
| `text` | — | Area name at the top (hidden if omitted) |
| `icon` | — | MDI glyph top left (hidden if omitted) |
| `label_font` | — | Font of the area name (default: `$text_font`) |
| `history` | — | `6h` / `1d` / `7d` — tap opens the history chart of value 1 (+ 2) |
| `history_entity1`, `history_entity2` | — | Local only: HA entities for the history chart |
| `icon_alignment`, `icon_x`, `icon_y` | — | Icon position (default: `top_left`) |
| `label_alignment`, `label_x`, `label_y` | — | Area name position (default: `top_mid`) |
| `image_url`, `image_width`, `image_height`, `image_format`, `image_alignment`, `image_x`, `image_y`, `image_opa`, `image_update_interval` | — | Background image, as in [ui/sensor](../sensor/README.md) (default size `128` × `128`) |
| `bg_color`, `bg_grad_dir`, `bg_grad_color`, `bg_main_stop`, `bg_grad_stop`, `bg_opa` | — | Background colour / gradient, as in [ui/sensor](../sensor/README.md) |

Double:

| Variable | Required | Description |
|---|---|---|
| `sensor_entity1`, `sensor_entity2` | ✅ | HA entities (remote) or component IDs (local) |
| `sensor_unit1`, `sensor_unit2` | — | Units (default: `"°C"` / `"°C"`) |
| `sensor_1_icon`, `sensor_2_icon` | — | Glyph in front of each value (hidden if omitted) |
| `sensor_font` | — | Font of both values (default: `$text_font`) |
| `icon_t1_alignment` / `_x` / `_y`, `value_alignment` / `value_x` / `value_y` | — | Position of icon + value 1 (default: `left_mid`) |
| `icon_t2_alignment` / `_x` / `_y`, `value_sensor2_alignment` / `value_sensor2_x` / `value_sensor2_y` | — | Position of icon + value 2 (default: `bottom_left`) |

Triple:

| Variable | Required | Description |
|---|---|---|
| `sensor1_entity`, `sensor2_entity`, `sensor3_entity` | ✅ | HA entities (remote) or component IDs (local) |
| `sensor1_unit`, `sensor2_unit`, `sensor3_unit` | — | Units (default: `"°C"` / `"%%"` / `"hPa"`) |
| `sensor1_font`, `sensor2_font`, `sensor3_font` | — | Font per value (default: `$text_font`) |
| `value_N_alignment`, `value_N_x`, `value_N_y` | — | Position of value N (default: `left_mid` / `right_mid` / `bottom_right`) |

## Usage

```yaml
# Remote — living room: temperature + humidity, 1-day history on tap
area_living: !include
  file: draft/ui/sensor_area/remote_double_onlineimage.yaml
  vars:
    uid: area_living
    row: 0
    column: 2
    column_span: 2
    text: "Living room"
    icon: $mdi_thermometer
    sensor_entity1: "sensor.living_room_temperature"
    sensor_entity2: "sensor.living_room_humidity"
    sensor_unit2: "%%"
    history: 1d

# Local — three sensors of this device
area_display: !include
  file: draft/ui/sensor_area/local_triple_onlineimage.yaml
  vars:
    uid: area_display
    row: 0
    column: 0
    column_span: 2
    text: "Display"
    sensor1_entity: bme_temperature
    sensor2_entity: bme_humidity
    sensor3_entity: bme_pressure
```

## Notes

- The double and triple variants use different variable names (`sensor_entity1` vs. `sensor1_entity`) — kept for compatibility with existing configs.
- The unit is part of a printf format string: write a percent sign as `"%%"`.
- Values are shown with one decimal. An unavailable sensor shows `nan`.
- Script contract of the cores: `${uid}_set_1(x: float)`, `${uid}_set_2(x: float)` (and `${uid}_set_3` for triple), called by the data source.
