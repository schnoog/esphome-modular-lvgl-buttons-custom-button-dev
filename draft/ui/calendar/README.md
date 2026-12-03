[← Back to draft overview](../../README.md)

# ui/calendar

Month calendar with an event list: month grid on the left (days with events highlighted, today in
the accent colour), the events of the selected day on the right. `<` / `>` switch months, a tap on
the month name jumps back to the current month, a tap on a day shows its events.

A single include provides everything (HA sensors, globals, scripts, widget). All IDs carry the
`${uid}_` prefix, so several calendars can run on one display.

The calendar data is prepared by a small **Home Assistant package** — see
[Home Assistant setup](#home-assistant-setup) below.

## Files

| File | Purpose |
|---|---|
| `calendar.yaml` | Calendar widget + data handling; added to page `page_id` via `!extend` |
| [`../../example_code/ha_display_kalender.yaml`](../../example_code/ha_display_kalender.yaml) | Home Assistant package (sensor + input_number) |
| [`../../example_code/calendar.yaml`](../../example_code/calendar.yaml) | Example device config |

## Variables

| Variable | Required | Description |
|---|---|---|
| `uid` | ✅ | Unique identifier — prefixes all IDs, globals and scripts |
| `cal_sensor` | ✅ | HA sensor created by the HA package, e.g. `sensor.display_kalender` |
| `page_id` | — | Page the widget is added to (default: `main_page`) |
| `offset_entity` | — | `input_number` holding the displayed month offset (default: `input_number.display_kalender_offset`) |
| `home_page` | — | Target of the home button (default: `main_page`) |
| `width`, `height` | — | Widget size (default: `100%` × `100%`) |
| `align` | — | LVGL alignment on the page (default: `CENTER`) |

Language (default: English):

| Variable | Default |
|---|---|
| `month_names` | `["January", …, "December"]` |
| `weekday_names` | `["Mo", "Tu", "We", "Th", "Fr", "Sa", "Su"]` (starting Monday) |
| `title_format` | `"{month} {year}"` — header above the grid |
| `day_format` | `"{month} {day}"` — header of the event list |
| `today_format` | `"Today, {month} {day}"` — header if the selected day is today |
| `text_events` | `"Events"` — header while no day is selected |
| `text_all_day` | `"all day"` — instead of a time for all-day events |
| `text_no_events` | `"No events"` |
| `title_placeholder`, `events_placeholder` | `"Calendar"`, `"Events"` — until the first data arrives |
| `home_label` | `"Home"` |

Fonts and colours:

| Variable | Default | Used for |
|---|---|---|
| `title_font` | `montserrat_28` | Month name |
| `nav_font` | `montserrat_24` | `<` `>` buttons (needs LVGL symbol glyphs) |
| `cell_font` | `montserrat_24` | Days in the grid |
| `header_font` | `montserrat_24` | Header of the event list |
| `event_font` | `montserrat_20` | Event list |
| `home_font` | `montserrat_20` | Home button (needs LVGL symbol glyphs) |
| `weekday_font` | `montserrat_14` | Weekday row |
| `container_color`, `container_opa` | `0x1C1C1E`, `COVER` | Calendar background |
| `panel_color` | `0x2C2C2E` | Event list, day cells, buttons |
| `home_btn_color` | `0x3A3A3C` | Home button |
| `pressed_color` | `0x48484A` | Pressed state |
| `title_color` | `0xFFFFFF` | Month name, button symbols |
| `cell_text_color` | `0xE5E5EA` | Days, event texts |
| `weekday_color` | `0x8E8E93` | Weekday row |
| `event_day_color` | `0x0A84FF` | Cell of a day with events |
| `accent_color` | `0xFFB300` | Today + header of the event list |

> The Montserrat built-ins have no umlauts. For "März", "Müll" & co. pass your own fonts
> (e.g. Nunito with `glyphsets: GF_Latin_Core`) via the `*_font` variables — but keep
> `nav_font` / `home_font` on Montserrat, they show LVGL symbols.

## Usage

```yaml
packages:
  cal_family: !include
    file: draft/ui/calendar/calendar.yaml
    vars:
      uid: cal_family
      page_id: cal_page
      cal_sensor: sensor.display_kalender
      offset_entity: input_number.display_kalender_offset
      # German
      month_names: ["Januar", "Februar", "März", "April", "Mai", "Juni",
                    "Juli", "August", "September", "Oktober", "November", "Dezember"]
      weekday_names: ["Mo", "Di", "Mi", "Do", "Fr", "Sa", "So"]
      day_format: "{day}. {month}"
      today_format: "Heute, {day}. {month}"
      text_events: "Termine"
      text_all_day: "ganztags"
      text_no_events: "Keine Termine"
      title_placeholder: "Kalender"
      events_placeholder: "Termine"
      home_label: "Start"
      title_font: nunito_28
      cell_font: nunito_24
      header_font: nunito_24
      event_font: nunito_20

lvgl:
  pages:
    - id: cal_page            # the page itself is yours; the calendar is added to it
      on_unload:              # optional: back to the current month when leaving
        - homeassistant.action:
            action: input_number.set_value
            data:
              entity_id: input_number.display_kalender_offset
              value: "0"
```

Two calendars on one page: give both `width: 50%` and `align: LEFT_MID` / `RIGHT_MID`
(grid cells are not possible — ESPHome rejects `grid_cell_*` on pages without a grid layout).
Each calendar needs its own HA sensor and `input_number` (see below).

## Home Assistant setup

The display does not read calendars itself. A template sensor in Home Assistant collects the
events of the displayed month with `calendar.get_events` and hands them over in a compact form.

1. **Enable packages** in `configuration.yaml` (skip if you already use them):

   ```yaml
   homeassistant:
     packages: !include_dir_named packages
   ```

2. **Copy the package** [`draft/example_code/ha_display_kalender.yaml`](../../example_code/ha_display_kalender.yaml)
   to `/config/packages/display_kalender.yaml`.

3. **Add your calendars** in the package, at `# >>> add your calendars here <<<`:

   ```yaml
   - action: calendar.get_events
     target:
       entity_id:
         - calendar.family
         - calendar.holidays
   ```

   Any calendar entity works (Google, CalDAV, local calendar, holidays, waste collection, …).

4. **Restart Home Assistant** (or reload template entities and input numbers). Check under
   *Developer tools → States* that these exist:
   - `sensor.display_kalender` — state = number of events in the displayed month,
     attributes `grid`, `days`, `events`
   - `input_number.display_kalender_offset` — displayed month relative to today (0 = current month)

5. **Allow actions from the display:** *Settings → Devices & services → ESPHome → (your display) →
   Configure* → enable **"Allow the device to perform Home Assistant actions"**.
   Without it, `<` / `>` and the tap on the month name do nothing.

### Data format

The sensor updates at HA start, when the month offset changes, every 15 minutes and just after midnight.

| Attribute | Example | Meaning |
|---|---|---|
| `grid` | `"0;31;1;202612"` | `<column of the 1st, 0 = Monday>;<days in month>;<today, 0 if not the current month>;<yyyymm>` |
| `days` | `"3;7;15;22"` | Days that have events |
| `events` | `"03\|09:30\|Dentist\n07\|-\|Waste bio"` | One line per event and day: `<day>\|<time or ->\|<title>` (`-` = all day), max. 80 lines |

Month names and language are built by the display from `yyyymm`, so the HA package is language-independent.
Multi-day events appear on every day they cover; bracketed suffixes in titles
(`"Reformationstag (regionaler Feiertag)"`) are cut off — see the comment in the package to keep them.

### Second calendar

For a second, independent calendar (e.g. waste collection on its own), copy the package and rename
`input_number.display_kalender_offset`, the sensor name / `unique_id` and the trigger entity, then
pass the new names as `cal_sensor` / `offset_entity` to a second include with its own `uid`.
