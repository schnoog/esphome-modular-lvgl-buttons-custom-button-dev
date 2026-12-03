[← Back to draft overview](../../README.md)

# ui/button

Two kinds of button tiles with an online background image:

- **Image button** (`*_onlineimage.yaml`) — fires one action on tap, no state tracking.
- **Image-switch button** (`*_imageswitch_onlineimage.yaml`) — shows a state-dependent look like
  [ui/image_switch](../image_switch/README.md) and runs the action that belongs to the look
  **currently shown**, e.g. `auto` → switch to `day`, `day` → back to `auto`.

## Files

| File | Purpose |
|---|---|
| `remote_onlineimage.yaml` | Tap → `homeassistant.turn_on` (works for `script.*`, `scene.*`, `button.*`, `input_button.*`, `light.*` …) |
| `local_onlineimage.yaml` | Tap → `button.press` on a button component of this device |
| `remote_imageswitch_onlineimage.yaml` | Look from an HA entity, tap → HA action per look |
| `local_imageswitch_onlineimage.yaml` | Look from a local component, tap → local script per look |
| `_core_onlineimage.yaml` | Internal – image button tile |

## Variables — image button

| Variable | Required | Description |
|---|---|---|
| `uid` | ✅ | Unique identifier — prefixes all IDs, globals and scripts |
| `entity_id` | ✅ | HA entity to turn on (remote) or button component ID (local) |
| `row`, `column` | ✅ | Grid position (0-based) |
| `row_span`, `column_span` | — | Cells to span (default: `1`) |
| `page_id` | — | Parent page (default: `main_page`) |
| `text` | — | Label bottom left (hidden if omitted) |
| `icon` | — | MDI glyph top left (hidden if omitted) |
| `image_url`, `image_width`, `image_height`, `image_format`, `image_alignment`, `image_x`, `image_y`, `image_opa`, `image_update_interval` | — | Background image (default size `128` × `128`) |
| `bg_color`, `bg_grad_dir`, `bg_grad_color`, `bg_main_stop`, `bg_grad_stop` | — | Background colour / gradient |

## Variables — image-switch button

All variables of [ui/image_switch](../image_switch/README.md) (looks, `mode: text | numeric`, images, layout), plus:

| Variable | Variant | Description |
|---|---|---|
| `state_N_action` | remote | HA action for look N, e.g. `select.select_option`, `switch.turn_off`, `climate.set_hvac_mode` |
| `state_N_action_data` | remote | Extra data as a mapping, e.g. `{option: "day"}` |
| `state_N_action_entity` | remote | `entity_id` sent along (default: `entity_id`; `""` = none, e.g. for `script.my_script`) |
| `default_action`, `default_action_data`, `default_action_entity` | remote | Same for the default look |
| `state_N_script` | local | ID of a script run on tap in look N |
| `default_script` | local | Script for the default look |

Looks without an action do nothing on tap.

## Usage

```yaml
# Image button — run an HA script
good_night: !include
  file: draft/ui/button/remote_onlineimage.yaml
  vars:
    uid: good_night
    entity_id: "script.good_night"
    row: 0
    column: 0
    text: "Good night"
    image_url: "http://homeassistant.local:8123/local/images/night.png"

# Image button — local restart button
restart_tile: !include
  file: draft/ui/button/local_onlineimage.yaml
  vars:
    uid: restart_tile
    entity_id: restart_button
    row: 0
    column: 1
    text: "Restart"

# Image-switch button — heating mode toggles auto ↔ day
heating_mode_btn: !include
  file: draft/ui/button/remote_imageswitch_onlineimage.yaml
  vars:
    uid: heating_mode_btn
    entity_id: "select.thermostat_hc1_mode"
    row: 1
    column: 0
    state_1: "auto"
    state_1_label: "Auto"
    state_1_action: select.select_option
    state_1_action_data: {option: "day"}
    state_2: "day"
    state_2_label: "Manual"
    state_2_action: select.select_option
    state_2_action_data: {option: "auto"}

# Image-switch button — local relay, look follows a binary_sensor
pump_btn: !include
  file: draft/ui/button/local_imageswitch_onlineimage.yaml
  vars:
    uid: pump_btn
    entity_id: pump_running
    row: 1
    column: 1
    state_1: "on"
    state_1_label: "Running"
    state_1_script: pump_off
    state_2: "off"
    state_2_label: "Off"
    state_2_script: pump_on
```

## Notes

- Remote variants: enable **"Allow the device to perform Home Assistant actions"** in the HA ESPHome integration options, otherwise taps do nothing.
- Image-switch buttons change their look only when the new state arrives — not on the tap itself.
- Script contract of the image button core: `${uid}_press` (provided by the remote / local file).
