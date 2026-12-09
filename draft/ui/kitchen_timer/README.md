[← Back to draft overview](../../README.md)

# ui/kitchen_timer

Kitchen timer (Küchenwecker) tile that counts down on the device itself – no Home Assistant needed.

- `+1` / `+5` / `+10` add minutes **and start** the timer (max 99:59)
- ▶/⏸ pauses and continues, ⟲ resets
- When time is up: tile turns red, shows *Fertig!*, LVGL is resumed (display wakes from night
  mode) and an RTTTL melody plays `alarm_repeats` times. Tap the tile or any button to stop it.
- Binary sensor `<entity_name> abgelaufen` → HA can notify or announce elsewhere.

## Files

| File | Purpose |
|---|---|
| `kitchen_timer.yaml` | Tile, countdown logic, alarm, binary sensor |

## Variables

| Variable | Default | Description |
|---|---|---|
| `uid` | — (required) | Unique prefix for all IDs |
| `row`, `column` | — (required) | Grid position |
| `row_span`, `column_span` | `1` | 2 × 2 recommended (≈ 256 × 300 px) |
| `page_id` | `main_page` | Parent page |
| `text`, `text_done` | `Küchenwecker`, `Fertig!` | Header / text shown when ringing |
| `step1`, `step2`, `step3` | `1`, `5`, `10` | Minutes of the three buttons |
| `rtttl_id` | `my_rtttl` | rtttl component used for the alarm |
| `alarm_song`, `alarm_repeats` | beeps, `6` | RTTTL string / repetitions |
| `entity_name` | `Küchenwecker` | Name prefix of the binary sensor |
| `header_font`, `time_font`, `button_font`, `icon_font` | `nunito_24`, `nunito_72`, `nunito_24`, `$icon_font` | Fonts; icon font needs `$mdi_timer_outline`, `$mdi_play`, `$mdi_pause`, `$mdi_restart` |
| `accent_color`, `alarm_color` | `0xFFB300`, `0xB3261E` | Running countdown / ringing tile |
| `bg_color`, `bg_grad_dir`, `bg_grad_color` | `$button_off_color`, `NONE`, `bg_color` | Tile background |

## Usage

```yaml
kitchen_timer: !include
  file: draft/ui/kitchen_timer/kitchen_timer.yaml
  vars:
    uid: ktimer
    row: 1
    column: 2
    column_span: 2
    row_span: 2
```

## Notes

- The alarm plays through the same rtttl/speaker as the SIP ringtones.
