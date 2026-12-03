[← Back to draft overview](../../README.md)

# ui/camera

Shared camera snapshot source: one `online_image` that any number of LVGL image widgets can show —
one download, one buffer, no matter how many tiles or popups display the camera.

The snapshot is only downloaded while at least one registered widget is visible (on the active page
or on the top layer, e.g. a popup). A widget becoming visible triggers an immediate refresh.

## Files

| File | Purpose |
|---|---|
| `camera_source.yaml` | The snapshot source (no widgets) |

To show it, use [page/page_cameratile.yaml](../page/README.md) (`source: <uid>`) or register your own image widget.

## Variables

| Variable | Required | Description |
|---|---|---|
| `uid` | ✅ | ID of the `online_image` — use it as `source:` / `src:` |
| `camera_url` | ✅ | URL returning a JPEG snapshot |
| `update_interval` | — | Refresh interval while visible (default: `10s`) |
| `image_width`, `image_height` | — | Max. size, the image is scaled to fit (default: `256` × `150`) |
| `buffer_size` | — | Download chunk per loop in bytes (default: `2048`) — keeps the main loop responsive (audio / rtttl) |

## Usage

```yaml
packages:
  cam_door: !include
    file: draft/ui/camera/camera_source.yaml
    vars:
      uid: cam_door
      camera_url: "http://192.168.1.50/snapshot.jpg"

  # a tile showing it (registers itself)
  cam_door_tile: !include
    file: draft/ui/page/page_cameratile.yaml
    vars:
      uid: cam_door_tile
      source: cam_door
      row: 1
      column: 6
      text: "Door"
      click_page: cam_page
```

Your own widget (e.g. in a doorbell popup) must be registered once at boot, because LVGL drops the
`src` while the image is still empty:

```yaml
esphome:
  on_boot:
    - priority: -100
      then:
        - lambda: 'id(cam_door_widgets).push_back(id(my_popup_image));'
```

## Notes

- Requires a global `http_request:` component.
- `component.update: <uid>` forces a refresh, e.g. when the doorbell rings.
