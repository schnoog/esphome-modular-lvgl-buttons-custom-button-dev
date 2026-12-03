[← Back to draft overview](../../README.md)

# ui/page

Navigation tiles: a tap opens another LVGL page. Unlike the library's `ui/page/page_button.yaml`,
these tiles show a picture — compiled into the firmware, downloaded from a URL, or a live camera snapshot.

## Files

| File | Purpose |
|---|---|
| `page_button_localimage.yaml` | Picture from a local `image:` (part of the firmware) — shows right after boot, many tiles can share one image |
| `page_button_onlineimage.yaml` | Picture downloaded from a URL (`online_image`) |
| `page_cameratile.yaml` | Shows a shared [camera source](../camera/README.md); several tiles can show the same camera |
| `page_camerabutton.yaml` | Convenience wrapper: own camera source + camera tile in one include |

## Variables

Common:

| Variable | Required | Description |
|---|---|---|
| `uid` | ✅ | Unique identifier (also used as container ID) |
| `row`, `column` | ✅ | Grid position (0-based) |
| `row_span`, `column_span` | — | Cells to span (default: `1`) |
| `page_id` | — | Parent page (default: `main_page`) |
| `click_page` | — | Page shown on tap (default: `main_page`) |
| `text` | — | Label bottom left (hidden if omitted) |
| `bg_color`, `bg_grad_dir`, `bg_grad_color`, `bg_main_stop`, `bg_grad_stop` | — | Background colour / gradient |

`page_button_localimage.yaml`:

| Variable | Required | Description |
|---|---|---|
| `image` | ✅ | ID of a local image, e.g. `nav_media` |
| `icon` | — | MDI glyph top left (hidden if omitted) |
| `image_alignment`, `image_x`, `image_y`, `image_opa` | — | Image position and opacity |
| `bg_opa` | — | Background opacity (default: `COVER`) |

`page_button_onlineimage.yaml`:

| Variable | Required | Description |
|---|---|---|
| `icon` | — | MDI glyph top left (hidden if omitted) |
| `image_url` | — | Image URL (no image if omitted) |
| `image_width`, `image_height`, `image_format`, `image_alignment`, `image_x`, `image_y`, `image_opa`, `image_update_interval` | — | Image settings (default size `128` × `128`) |

`page_cameratile.yaml`:

| Variable | Required | Description |
|---|---|---|
| `source` | ✅ | `uid` of a [camera_source.yaml](../camera/README.md) |
| `label_color`, `label_bg_color`, `label_bg_opa` | — | Label on a dark backing (default: `0xFFFFFF`, `0x000000`, `55%`) |

`page_camerabutton.yaml` takes the camera variables (`camera_url`, `update_interval`, `image_width`,
`image_height`, `buffer_size`) plus the tile variables of `page_cameratile.yaml`; its source is `<uid>_snapshot`.

## Usage

```yaml
# Local image (compiled into the firmware)
image:
  - platform: file
    id: nav_media
    file: images/tile_media.png
    type: RGB565
    resize: 256x150

page_button_media: !include
  file: draft/ui/page/page_button_localimage.yaml
  vars:
    uid: page_button_media
    row: 3
    column: 0
    column_span: 2
    text: "Media"
    image: nav_media
    click_page: media_page

# Online image
page_button_solar: !include
  file: draft/ui/page/page_button_onlineimage.yaml
  vars:
    uid: page_button_solar
    row: 3
    column: 2
    column_span: 2
    text: "Solar"
    image_url: "http://homeassistant.local:8123/local/images/solar.png"
    image_width: 256
    image_height: 150
    click_page: solar_page

# Camera preview with its own source
cam_button: !include
  file: draft/ui/page/page_camerabutton.yaml
  vars:
    uid: cam_garden
    camera_url: "http://192.168.1.51/snapshot.jpg"
    row: 3
    column: 4
    column_span: 2
    text: "Garden"
    click_page: cam_page
```

## Notes

- Local image: size it in the `image:` definition (`resize:`); changing it needs a rebuild + flash.
- Online image: downloaded once the network is up and retried until it succeeds. RAM: width × height × 3 bytes.
- To show the same camera in several places, define one [camera source](../camera/README.md) and use `page_cameratile.yaml` with `source:` instead of several `page_camerabutton.yaml`.
