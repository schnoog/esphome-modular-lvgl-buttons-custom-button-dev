[← Back to draft overview](../../README.md)

# ui/popup

History chart popup, shared by every tile that sets `history: 6h | 1d | 7d`
([sensor](../sensor/README.md), [sensor_area](../sensor_area/README.md),
[image_switch](../image_switch/README.md)). Shows one or two series of the last 6 hours, day or week,
with a legend and a second axis when the units differ. The range can be switched in the popup.

It is a singleton (fixed IDs `hist_*`, `popup_history`) — include it **once** per display, after the
library's `popup_system.yaml`.

## Files

| File | Purpose |
|---|---|
| `history_chart.yaml` | Popup, scripts, `show_history` API action |
| `history_chart.h` | Native `lv_chart` + axis labels (ESPHome has no YAML chart widget) |

## Variables

All optional — `!include draft/ui/popup/history_chart.yaml` without vars works.

| Variable | Default | Description |
|---|---|---|
| `hist_width`, `hist_height` | `94%`, `93%` | Popup size, relative to the screen |
| `hist_bg_color`, `hist_bg_grad_color` | `0x18213A`, `0x0A0F1E` | Popup background (top → bottom) |
| `hist_border_color` | `0x34405E` | Border and chart grid |
| `hist_btn_color` | `0x2A3A5C` | Range buttons (the active one uses `$button_on_color`) |
| `hist_series1_color`, `hist_series2_color` | `0xFFB547`, `0x4FC3F7` | Series, legend and axis colours |
| `hist_dim_color` | `0x9AA4BC` | Time axis, close icon, status text |
| `hist_title_font`, `hist_button_font`, `hist_legend_font`, `hist_axis_font` | `nunito_36`, `nunito_20`, `nunito_24`, `nunito_18` | Fonts |
| `hist_text_6h`, `hist_text_1d`, `hist_text_7d` | `"6 Std"`, `"1 Tag"`, `"7 Tage"` | Range button texts |
| `hist_text_loading`, `hist_text_no_data`, `hist_text_error` | German status texts | Shown in the chart area |

## Usage

```yaml
packages:
  popup_system: !include esphome-modular-lvgl-buttons/ui/popup/popup_system.yaml
  history_chart: !include
    file: draft/ui/popup/history_chart.yaml
    vars:                                  # optional, e.g. English texts
      hist_text_6h: "6 h"
      hist_text_1d: "1 day"
      hist_text_7d: "7 days"
      hist_text_loading: "Loading …"
      hist_text_no_data: "No history (state_class?)"
      hist_text_error: "History could not be loaded"
```

Open it from a tile or any script:

```yaml
- script.execute:
    id: hist_open
    title: "Living room"          # empty → friendly_name of entity 1
    e1: "sensor.lr_temperature"
    e2: "sensor.lr_humidity"      # empty → single series
    range: "6h"                   # 6h | 1d | 7d
```

From Home Assistant (automation, dashboard button):

```yaml
action: esphome.<device>_show_history
data: {title: "Living room", entity1: "sensor.x", entity2: "", range: "1d"}
```

## Notes

- Data comes from HA `recorder.get_statistics` (mean values), so the entities need a `state_class` (e.g. `measurement`).
  6h → 5-min statistics (72 points), 1d → averaged to 15 min (96 points), 7d → hourly (168 points).
- Enable **"Allow the device to perform Home Assistant actions"** in the HA ESPHome integration options.
- The layout is a flex column (title + close / range buttons / legend / chart); the chart takes the remaining
  height and is measured at runtime, so the popup works on any resolution (tested 480 × 480 and 1024 × 600).
- Auto-closes after `popup_timeout_seconds` like every popup of the library.
- Requires `system_time`, `$icon_font` with `$mdi_chevron_down`, and the fonts above.
