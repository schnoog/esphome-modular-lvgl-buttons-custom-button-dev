[← Back to draft overview](../README.md)

# common

Internal helpers used by the draft tiles. Not included directly in a device config.

## Files

| File | Purpose |
|---|---|
| `local_source.yaml` | Delivers the value of a local component to a script of a tile — the data source of all `local_*.yaml` tiles |

## local_source.yaml

| Variable | Required | Description |
|---|---|---|
| `src_entity` | ✅ | ID of a `sensor`, `text_sensor` or `binary_sensor` on the device |
| `src_script` | ✅ | Script with one parameter `x` |
| `src_param_type` | — | `float` / `string` (default: `float`) |

Conversion:

| Component | `float` | `string` |
|---|---|---|
| sensor | value | `"%g"` |
| text_sensor | number or `NAN` | unchanged |
| binary_sensor | `1.0` / `0.0` | `"on"` / `"off"` |

```yaml
# inside a local tile
packages:
  core: !include _core_onlineimage.yaml
  source: !include
    file: ../../common/local_source.yaml
    vars:
      src_entity: ${entity_id}
      src_script: ${uid}_set_value
```

### Why not `!extend`?

`!extend` would need a different top-level key per component type (`sensor:` / `text_sensor:` /
`binary_sensor:`), which a package cannot make variable. The callback is attached at boot
(`on_boot`, priority -100) and works with all three types; several tiles can use the same component.
