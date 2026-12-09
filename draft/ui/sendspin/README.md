[← Back to draft overview](../../README.md)

# ui/sendspin

Now-playing tile for the [Sendspin](https://www.music-assistant.io/) group this device belongs to
(e.g. Music Assistant): cover art, title, artist and album. The data comes from ESPHome's
`sendspin` platform on the device itself — no Home Assistant entity involved.

## Files

| File | Purpose |
|---|---|
| `now_playing.yaml` | Small cover next to title / artist / album |
| `now_playing_bg.yaml` | Cover fills the whole tile, the three lines sit on semi-transparent bands; crossfade between covers |
| `player_control.yaml` | Power button for the device's own Sendspin player (`sendspin` switch `type: enabled`) + volume slider / − / + for the local media player |

## Variables

Common:

| Variable | Required | Description |
|---|---|---|
| `uid` | ✅ | Unique prefix for all IDs of this tile |
| `row`, `column` | ✅ | Grid position (0-based) |
| `row_span`, `column_span` | — | Cells to span (default: `1`) |
| `page_id` | — | Parent page (default: `main_page`) |
| `image_width`, `image_height` | — | Cover size requested from the server (default: `60` / `256`) |
| `image_alignment`, `image_x`, `image_y` | — | Cover position |
| `title_alignment`, `artist_alignment`, `album_alignment` | — | Text positions |
| `title_x`, `title_y`, `artist_x`, `artist_y` (and `album_x`, `album_y` in `now_playing_bg.yaml`) | — | Text offsets |
| `text_max_width` | — | Width of all three text lines (or `text_max_width_title` / `_artist` / `_album`) |
| `label_font_title`, `label_font_artist`, `label_font_album` | — | Fonts (default: `$text_font`) |
| `bg_color`, `bg_grad_dir`, `bg_grad_color`, `bg_main_stop`, `bg_grad_stop` | — | Tile background |

Only `now_playing_bg.yaml`:

| Variable | Default | Description |
|---|---|---|
| `cover_opa` | `COVER` | Cover opacity, e.g. `70%` darkens it with the background |
| `fallback_image` | `playing.png` | Shown when nothing is playing (file or URL) |
| `fade_duration` | `2s` | Crossfade between covers |
| `title_color`, `artist_color`, `album_color` | `0xFFFFFF`, `0xFFB300`, `0xC7C7CC` | Text colours |
| `title_long_mode`, `artist_long_mode`, `album_long_mode` | `dot`, `SCROLL_CIRCULAR`, `SCROLL_CIRCULAR` | Overflow behaviour |
| `inset` | `8` | Distance of the bands from the tile edge |
| `text_bg_color`, `text_bg_opa` | `0x000000`, `60%` | Band colour and opacity |
| `text_radius`, `text_pad_x`, `text_pad_y` | `8`, `8`, `2` | Band shape |

## Usage

```yaml
now_playing: !include
  file: draft/ui/sendspin/now_playing_bg.yaml
  vars:
    uid: np
    page_id: main_page
    row: 0
    column: 4
    column_span: 2
    image_width: 256
    image_height: 256
```

## Notes

- Each instance creates its own Sendspin hub (uid prefix); several instances on different pages work side by side.
- Empty lines (e.g. no album) are hidden, including their band.
- RAM (`_bg`): two cover buffers of width × height × 2 bytes (256 × 256 ≈ 2 × 128 kB) plus the fallback image.
- Square covers in a wide tile: use the tile **width** for both `image_width` and `image_height`, the rounded tile clips the overflow.

## Player control (`player_control.yaml`)

Needs a `sendspin` switch with `type: enabled` and a media player that plays the
`sendspin` media source (e.g. `speaker_source` with `sendspin_media_source` in its
`media_pipeline`). Required vars: `uid`, `row`, `column`, `enabled_switch`, `media_player`;
optional: `text`, `text_on_playing`, `text_on_paused`, `text_on_idle`, `text_off`,
`stop_on_off` (default `true`), fonts and colours – see the header of the file.

```yaml
player_control: !include
  file: draft/ui/sendspin/player_control.yaml
  vars:
    uid: player_ctrl
    row: 2
    column: 4
    column_span: 2
    enabled_switch: sendspin_enabled
    media_player: my_media_player
    text: "Küche"
```

