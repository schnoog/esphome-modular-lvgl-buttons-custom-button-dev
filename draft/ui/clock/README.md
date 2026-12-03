[← Back to draft overview](../../README.md)

# ui/clock

Clock tile with weekday + day of month and a large time. The background gradient follows the
time of day (night → dawn → day → dusk → night), interpolated smoothly between configurable stops.

Read-only, no actions.

## Files

| File | Purpose |
|---|---|
| `daytime_gradient_clock.yaml` | The clock tile |

## Variables

| Variable | Required | Description |
|---|---|---|
| `uid` | ✅ | Unique identifier |
| `row`, `column` | ✅ | Grid position (0-based) |
| `row_span` | — | Rows to span (default: `1`) |
| `column_span` | — | Columns to span (default: `2`) |
| `page_id` | — | Parent page (default: `main_page`) |
| `time_id` | — | Time component (default: `system_time`) |
| `weekday_names` | — | 7 names starting Monday (default: `["Monday", …, "Sunday"]`) |
| `date_format` | — | First line; `{weekday}` and `{day}` are replaced (default: `"{weekday} {day}"`) |
| `time_format` | — | strftime format (default: `"%H:%M"`) |
| `date_font`, `date_color` | — | Date line (default: `nunito_20`, `$label_on_color`) |
| `time_font`, `time_color` | — | Time (default: `nunito_48`, `$label_on_color`) |
| `date_alignment`, `date_x`, `date_y` | — | Date position (default: `top_left`, `0`, `0`) |
| `time_alignment`, `time_x`, `time_y` | — | Time position (default: `bottom_right`, `0`, `6`) |
| `radius` | — | Corner radius (default: `25`) |
| `bg_grad_dir` | — | `VER` / `HOR` (default: `VER`) |
| `gradient_stops` | — | List of `[hour, top_colour, bottom_colour]`, hours ascending in 0 … 24 (`6.5` = 06:30); wraps from the last stop to the first |

## Usage

```yaml
clock: !include
  file: draft/ui/clock/daytime_gradient_clock.yaml
  vars:
    uid: clock
    row: 0
    column: 6
    weekday_names: ["Montag", "Dienstag", "Mittwoch", "Donnerstag",
                    "Freitag", "Samstag", "Sonntag"]
    date_format: "{weekday}, {day}."

# Own colours
clock_custom: !include
  file: draft/ui/clock/daytime_gradient_clock.yaml
  vars:
    uid: clock_custom
    row: 0
    column: 0
    gradient_stops: [
      [0.0,  0x000010, 0x000000],   # night
      [7.0,  0x203060, 0x101830],   # morning
      [12.0, 0x3060A0, 0x203060],   # noon
      [19.0, 0x603020, 0x201010],   # evening
    ]
```

## Notes

- Updated once per second; labels and colours only change when the minute changes. `--:--` before the first time sync.
- Use minute formats — with `%H:%M:%S` the seconds would lag.
- Fonts need the glyphs of the weekday names (umlauts: `GF_Latin_Core`).
