[← Back to draft overview](../../README.md)

# ui/weather

Weather forecast in three parts that share one `uid`:

- **backend** — fetches the daily and hourly forecast of an HA weather entity (no widgets)
- **tile** — the next days in one tile; a tap on a day opens the page on that day
- **page** — hourly forecast per day with `◀` / `▶` to switch days

The backend calls `weather.get_forecasts` directly; Home Assistant reduces the answer to compact
JSON (`response_template`), so **no template sensor is needed in HA**.

## Files

| File | Purpose |
|---|---|
| `forecast_backend.yaml` | Data only: forecasts, units, weather icon font |
| `forecast_tile.yaml` | Tile with 1 … 5 day columns (icon, max / min, precipitation) |
| `forecast_page.yaml` | Content for an existing page: day header + one card per forecast hour |

## Variables — backend

| Variable | Required | Description |
|---|---|---|
| `uid` | — | Prefix shared with tile / page (default: `wx`) |
| `weather_entity` | — | HA weather entity (default: `weather.forecast_home`) |
| `update_interval` | — | How often the forecast is fetched (default: `30min`) |
| `days_max`, `hours_max` | — | Entries kept (default: `7`, `96`) |
| `icon_size` | — | Weather icon font size in px (default: `40`) |

## Variables — tile

| Variable | Required | Description |
|---|---|---|
| `uid` | — | Same as the backend (default: `wx`) |
| `row`, `column` | ✅ | Grid position (0-based) |
| `row_span`, `column_span` | — | Cells to span (default: `1`, `2`) |
| `page_id` | — | Page of the tile (default: `main_page`) |
| `click_page` | — | Weather page opened on tap (default: `weather_page`) |
| `days` | — | Number of day columns, 1 … 5 (default: `3`) |
| `weekday_short` | — | 7 short names starting Monday (default: `Mon` … `Sun`) |
| `today_short` | — | Name of the first column, `""` = weekday (default: `"Today"`) |
| `day_font`, `temp_font`, `precip_font` | — | Fonts (default: `nunito_18`, `nunito_18`, `nunito_14`) |
| `day_color`, `temp_color`, `precip_color`, `icon_color` | — | Colours (default: `$label_off_color`, `$label_on_color`, `0x64B5F6`, `$label_on_color`) |
| `pressed_color` | — | Highlight of a tapped day column (default: `0xFFFFFF`, 20 %) |
| `pad_all` | — | Inner padding (default: `6`) |
| `bg_color`, `bg_opa`, `bg_grad_dir`, `bg_grad_color`, `bg_main_stop`, `bg_grad_stop` | — | Background colour / gradient |

## Variables — page

| Variable | Required | Description |
|---|---|---|
| `uid` | — | Same as the backend (default: `wx`) |
| `page_id` | — | The (existing) weather page (default: `weather_page`) |
| `home_page`, `home_label` | — | Home button target and text (default: `main_page`, `"Home"`) |
| `weekday_names` | — | 7 names starting Monday |
| `date_format` | — | Header; `{weekday}` and `{day}` are replaced (default: `"{weekday} {day}"`) |
| `today_label`, `tomorrow_label` | — | Replace `{weekday}` for today / tomorrow, `""` = off (default: `"Today"`, `"Tomorrow"`) |
| `no_hourly_text` | — | Shown when a day has no hourly values |
| `title_font`, `summary_font`, `hour_font`, `temp_font`, `small_font` | — | Fonts (default: `nunito_36`, `24`, `20`, `24`, `14`) |
| `text_color`, `dim_color`, `precip_color` | — | Colours (default: `0xFFFFFF`, `0xB0B0B8`, `0x64B5F6`) |
| `card_width`, `card_height`, `card_color`, `card_opa` | — | Hour cards (default: `112`, `136`, `0x000000`, `80` of 255) |
| `pad_all` | — | Padding of the page content (default: `12`) |
| `nav_btn_color`, `home_btn_color`, `pressed_color` | — | Buttons (default: `0x2C2C2E`, `0x3A3A3C`, `0x48484A`) |
| `nav_font`, `home_font` | — | Button fonts with LVGL symbol glyphs (default: `montserrat_28`, `montserrat_20`) |

## Usage

```yaml
packages:
  weather: !include
    file: draft/ui/weather/forecast_backend.yaml
    vars:
      uid: wx
      weather_entity: weather.forecast_home

  weather_tile: !include
    file: draft/ui/weather/forecast_tile.yaml
    vars:
      uid: wx
      row: 2
      column: 4
      column_span: 2
      days: 3
      weekday_short: ["Mo", "Di", "Mi", "Do", "Fr", "Sa", "So"]
      today_short: "Heute"

  weather_page: !include
    file: draft/ui/weather/forecast_page.yaml
    vars:
      uid: wx
      page_id: weather_page
      today_label: "Heute"
      tomorrow_label: "Morgen"

lvgl:
  pages:
    - id: weather_page        # styles, background, swipe navigation are yours
```

## Notes

- Enable **"Allow the device to perform Home Assistant actions"** in the HA ESPHome integration options — `weather.get_forecasts` is an action call.
- met.no delivers hourly values for about 2–3 days only; later days show `no_hourly_text`.
- The hour cards are created at runtime, as many as the day has hours.
- Tile and page are optional; other views can hook into the script `${uid}_updated` and read `${uid}_daily` / `${uid}_hourly`.
