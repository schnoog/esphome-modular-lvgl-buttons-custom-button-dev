[← Back to draft overview](../../README.md)

# ui/mealie

Recipe page for [Mealie](https://mealie.io/): pick a recipe from a list and show it full-screen.

- **List view** – two lists, switched by the buttons at the top:
  *Meal plan* (the next 7 days from Mealie's meal planner) and *All recipes* (alphabetical).
  12 buttons per page, `<` / `>` to page. Plan entries without a recipe (notes) are shown dimmed.
- **Category + search** – a dropdown (*All categories*, your Mealie categories, *Uncategorized*)
  and a search field. Tapping the search field opens an on-screen keyboard below the list; the
  list filters with every key. Search ignores case and umlauts (`kase` finds *Käse*), every word
  must appear in the name or the tags. `✕` clears the search. Both filter only the recipe list,
  on the display itself – no round trip to HA.
- **Recipe view** – name, servings and time at the top, ingredients on the left, numbered steps on
  the right (both scroll). `< List` goes back.

A single include provides everything (HA sensors, globals, scripts, widget). All IDs carry the
`${uid}_` prefix. The data is prepared by a small **Home Assistant package** — see
[Home Assistant setup](#home-assistant-setup).

## Files

| File | Purpose |
|---|---|
| `mealie.yaml` | List + recipe view and data handling; added to page `page_id` via `!extend` |
| [`../../example_code/ha_display_mealie.yaml`](../../example_code/ha_display_mealie.yaml) | Home Assistant package (2 sensors + input_text) |

## Variables

| Variable | Default | Description |
|---|---|---|
| `uid` | — (required) | Unique identifier — prefixes all IDs, globals and scripts |
| `page_id` | `main_page` | Page the widget is added to |
| `list_sensor` | `sensor.display_mealie_rezepte` | HA sensor with the attributes `recipes` / `plan` |
| `recipe_sensor` | `sensor.display_mealie_rezept` | HA sensor with the selected recipe |
| `select_entity` | `input_text.display_mealie_rezept` | `input_text` the display writes the selected slug to |
| `home_page` | `main_page` | Target of the home button |
| `start_mode` | `all` | List shown after boot: `plan` or `all` |
| `show_plan` | `true` | `false` hides the *Meal plan* / *All recipes* buttons → recipe list only (cookbook, no meal planning) |
| `text_title` | `""` | Title at the top left of the list, e.g. `"Kochbuch"` (hidden when empty – with category + search there is little room left) |
| `show_categories` | `true` | Category dropdown in the list header |
| `show_search` | `true` | Search field + on-screen keyboard |
| `dropdown_width`, `search_width` | `260`, `240` | Widths in the list header (px) |
| `keyboard_height` | `260` | Height of the on-screen keyboard (px) |
| `width`, `height`, `align` | `100%`, `100%`, `CENTER` | Size / position on the page |

Language (default: English): `text_plan`, `text_all`, `text_ingredients`, `text_steps`, `text_back`,
`text_home`, `text_loading`, `text_no_recipes`, `text_no_plan`, `text_today`, `text_tomorrow`,
`weekday_names` (7, starting Monday), `text_breakfast`, `text_lunch`, `text_dinner`, `text_side`
(other Mealie entry types are shown as-is), `text_servings` / `text_minutes` (`{n}` = number),
`text_all_categories`, `text_uncategorized`, `text_search` (placeholder), `text_no_match`.

Fonts: `title_font` (recipe name), `header_font` (mode buttons, panel headers), `list_font`
(recipe buttons), `text_font` (ingredients + steps), `info_font` (servings / time), `nav_font`
(`<` `>` back / home — needs LVGL symbol glyphs, keep it on Montserrat), `keyboard_font`
(keyboard keys, also symbols → Montserrat, default `montserrat_24`).
Defaults are Montserrat, which has no umlauts → pass Nunito with `glyphsets: GF_Latin_Core`.

Colours: `container_color`, `container_opa`, `panel_color`, `pressed_color`, `title_color`,
`text_color`, `info_color`, `accent_color` (panel headers, active mode button).

## Usage

```yaml
packages:
  mealie: !include
    file: draft/ui/mealie/mealie.yaml
    vars:
      uid: mealie
      page_id: meal_page
      start_mode: plan
      text_plan: "Wochenplan"
      text_all: "Alle Rezepte"
      text_ingredients: "Zutaten"
      text_steps: "Zubereitung"
      text_servings: "{n} Portionen"
      text_minutes: "{n} Min."
      # … see pages/newbig/meal_page.yaml for a complete German example
      header_font: nunito_24
      list_font: nunito_20
      text_font: nunito_24

lvgl:
  pages:
    - id: meal_page        # the page itself is yours; the widget is added to it
```

## Home Assistant setup

The display cannot read Mealie's action responses itself. Two trigger-based template sensors in
Home Assistant call the Mealie actions and hand the result over as plain text.

1. Install the **Mealie integration** (Settings → Devices & services).
2. Enable packages in `configuration.yaml` (skip if you already use them):

   ```yaml
   homeassistant:
     packages: !include_dir_named packages
   ```

3. Copy [`ha_display_mealie.yaml`](../../example_code/ha_display_mealie.yaml) to
   `/config/packages/display_mealie.yaml` and restart Home Assistant.
   The Mealie config entry is found automatically (first Mealie entity); with several Mealie
   instances put the id into `entry:` by hand.
4. Check under *Developer tools → States*: `sensor.display_mealie_rezepte` (state = number of
   recipes), `sensor.display_mealie_rezept`, `input_text.display_mealie_rezept`.
5. **Allow actions from the display:** *Settings → Devices & services → ESPHome → (your display) →
   Configure* → enable **"Allow the device to perform Home Assistant actions"**.

### How it works

| Entity | Content |
|---|---|
| `sensor.display_mealie_rezepte` | `recipes` = `slug\|name\|cat1;cat2\|tag1;tag2` per line; `categories` = used categories, one per line; `plan` = `slug\|days\|weekday\|type\|title` per line (days from today, weekday 0 = Monday). Refreshed at start, every 30 min and after midnight. |
| `input_text.display_mealie_rezept` | Slug of the recipe tapped on the display |
| `sensor.display_mealie_rezept` | State = slug; attributes `name`, `info` (`servings\|minutes`), `ingredients`, `instructions` (ready-to-show text) |

Ingredient lines use the imported original text (e.g. `250 g Linsen (rote)`), else Mealie's parsed
text. Step titles are only shown if a recipe has more than one section. The recipe description
is left out (imported descriptions are mostly ad text). Characters the font does not have
(`►`, emoji, …) are removed; `⅓ ⅔ ⅛ ⅕` become `1/3` etc.

New recipes appear on the display after the next refresh (max. 30 min) — or reload the template
entities in HA.
