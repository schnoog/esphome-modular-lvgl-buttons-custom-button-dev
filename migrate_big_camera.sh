#!/usr/bin/env bash
# Überträgt die gemeinsame Kameraquelle (cam_eingang) aus newbig.yaml nach big.yaml:
#   - doorbell_cam_snapshot (online_image) + 1s-Intervall entfernen
#   - Paket cam_eingang (draft/ui/camera/camera_source.yaml) vor page_main einfügen
#   - Popup-Bild auf src: cam_eingang umstellen, Klingel-Update auf cam_eingang
#   - Popup-Bild per on_boot bei cam_eingang anmelden
# Legt vorher ein Backup big.yaml.bak an. Mehrfaches Ausführen ist unschädlich
# (bereits umgestellte Stellen werden übersprungen).
#
# Aufruf:  ./migrate_big_camera.sh [ziel.yaml]     (Standard: big.yaml)
#          CHECK=0 ./migrate_big_camera.sh         → ohne anschließendes "esphome config"
set -euo pipefail

cd "$(dirname "$(readlink -f "$0")")"
TARGET="${1:-big.yaml}"
VENV="${VENV:-../venv_mlb_12}"

[[ -f "$TARGET" ]] || { echo "Datei $TARGET nicht gefunden" >&2; exit 1; }
[[ -f draft/ui/camera/camera_source.yaml ]] || { echo "draft/ui/camera/camera_source.yaml fehlt" >&2; exit 1; }

# Backup nur beim ersten Lauf – ein zweiter Lauf soll das Original nicht überschreiben
if [[ -e "$TARGET.bak" ]]; then
    echo "Backup $TARGET.bak existiert bereits – bleibt unverändert"
else
    cp -p "$TARGET" "$TARGET.bak"
    echo "Backup: $TARGET.bak"
fi

python3 - "$TARGET" <<'PYEOF'
import sys

path = sys.argv[1]
s = open(path, encoding="utf-8").read()
errors = []

def step(name, old, new, done_marker):
    """Ersetzt old genau einmal durch new; überspringt, wenn done_marker schon da ist."""
    global s
    if done_marker in s:
        print(f"  = {name}: bereits umgestellt")
        return
    n = s.count(old)
    if n != 1:
        errors.append(f"{name}: Ausgangstext {n}x gefunden (erwartet 1x)")
        return
    s = s.replace(old, new)
    print(f"  + {name}")

# 1) on_boot: Popup-Bild bei der Kameraquelle anmelden
step("on_boot-Anmeldung Popup-Bild",
"""    - priority: 400
      then:
        - script.execute: update_loading_page
""",
"""    - priority: 400
      then:
        - script.execute: update_loading_page
    # Klingel-Popup-Bild bei der gemeinsamen Kameraquelle anmelden
    - priority: -100
      then:
        - lambda: 'id(cam_eingang_widgets).push_back(id(doorbell_cam_image));'
""",
"id(cam_eingang_widgets).push_back(id(doorbell_cam_image))")

# 2) eigenes online_image + Intervall des Popups entfernen
step("doorbell_cam_snapshot entfernen",
"""# Türklingel: kleines Kamerabild im Anruf-Popup (nur geladen, solange das Popup offen ist)
image:
  - platform: online_image
    id: doorbell_cam_snapshot
    url: http://192.168.178.27:180/rd/esp32s3camX_256.jpg
    format: JPEG
    type: RGB565
    resize: 256x192
    update_interval: never
    buffer_size: 2048   # kleine Häppchen → Hauptschleife/rtttl wird nicht blockiert
    on_download_finished:
      then:
        - lvgl.image.update:
            id: doorbell_cam_image
            src: doorbell_cam_snapshot
    on_error:
      then:
        - logger.log:
            level: WARN
            format: "Doorbell camera snapshot failed"

interval:
  - interval: 1s
    then:
      - if:
          condition:
            lambda: 'return !lv_obj_has_flag((lv_obj_t *) id(doorbell_cam_image), LV_OBJ_FLAG_HIDDEN) && !lv_obj_has_flag(id(incoming_call_popup), LV_OBJ_FLAG_HIDDEN);'
          then:
            - component.update: doorbell_cam_snapshot
""",
"""# Türklingel-Kamerabild: gemeinsame Quelle cam_eingang (packages → cam_eingang),
# genutzt von Hauptseite, Lichtseite und Anruf-Popup.
""",
"# Türklingel-Kamerabild: gemeinsame Quelle cam_eingang")

# 3) beim Klingeln die gemeinsame Quelle aktualisieren
step("Klingel-Update auf cam_eingang",
"""          - component.update: doorbell_cam_snapshot
""",
"""          # Bild ist schon aktuell, falls die Kachel gerade sichtbar war; trotzdem frisch holen
          - component.update: cam_eingang
""",
"          - component.update: cam_eingang\n")

# 4) Paket cam_eingang vor page_main
step("Paket cam_eingang",
"""  page_main:    !include pages/newbig/main_page.yaml
""",
"""  # Eingangskamera (256x192) – EIN Download/Puffer für alle Anzeigen
  # (Kacheln Haupt-/Lichtseite: page_cameratile.yaml mit source: cam_eingang; Klingel-Popup)
  cam_eingang:  !include
    file: draft/ui/camera/camera_source.yaml
    vars:
      uid: cam_eingang
      camera_url: http://192.168.178.27:180/rd/esp32s3camX_256.jpg
      update_interval: 1s
      image_width: 256
      image_height: 192
  page_main:    !include pages/newbig/main_page.yaml
""",
"file: draft/ui/camera/camera_source.yaml")

# 5) Popup-Bild zeigt die gemeinsame Quelle
step("Popup-Bild src: cam_eingang",
"""                id: doorbell_cam_image
                src: doorbell_cam_snapshot
""",
"""                id: doorbell_cam_image
                src: cam_eingang
""",
"""                id: doorbell_cam_image
                src: cam_eingang
""")

if "doorbell_cam_snapshot" in s:
    errors.append("doorbell_cam_snapshot wird noch referenziert")

if errors:
    print("FEHLER – Datei bleibt unverändert:", *errors, sep="\n  ! ", file=sys.stderr)
    sys.exit(1)

open(path, "w", encoding="utf-8").write(s)
print(f"{path} aktualisiert")
PYEOF

if [[ "${CHECK:-1}" == "1" ]]; then
    echo "Prüfe Konfiguration mit $VENV ..."
    LOG="$(mktemp)"
    if "$VENV/bin/esphome" config "$TARGET" > "$LOG" 2>&1; then
        echo "Konfiguration gültig."
        rm -f "$LOG"
    else
        tail -30 "$LOG" >&2
        rm -f "$LOG"
        echo "esphome config meldet Fehler – Backup liegt in $TARGET.bak" >&2
        exit 1
    fi
fi
