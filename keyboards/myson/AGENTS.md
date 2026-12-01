# Project Guidelines (`myson`)

## Scope
- Only edit configuration and keymap files inside `keyboards/myson/`.
- Never modify QMK core firmware files outside `keyboards/myson/`.

## Version Control (`jj`)
- This workspace uses Jujutsu (`jj`).
- Create focused commits with short, accurate descriptions (`jj commit -m "..."`), keeping each logical change in its own commit so diffs are easy to review.
- Keep diffs minimal and avoid editing unrelated code or formatting.
- Do not commit editor backup files (`*~`).

## Hardware Summary
- **Keyboard**: `myson` (custom split 40-key keyboard, `promicro_rp2040`, `EE_HANDS`).
- **Physical layout**: 20 keys per half — 3x5 column-staggered main grid, 2 extra outer pinky keys (home and bottom rows), and 3 thumb keys.

## Build
- Compile with `qmk compile -kb myson -km default` (not bare `make myson:default`, since `arm-none-eabi-gcc` is in `~/.local/share/qmk/bin` and added to `PATH` by `qmk`), producing gitignored `myson_default.uf2`.

## Layout Image
- Regenerate `keyboards/myson/keymap.svg` and `keyboards/myson/keymap.png` whenever `keymaps/default/keymap.c` or `keyboard.json` changes by running `./keyboards/myson/draw_keymap.py` from the repo root (uses `qmk c2json`, `keymap-drawer`, and `inkscape`).
- To customize display labels for new tap-dance, macro, or special keycodes, add entries to `parse_config.raw_binding_map` in `keyboards/myson/keymap_drawer.config.yaml` using the raw QMK keycode string (avoid `qmk_keycode_map`, which replaces built-in symbol defaults).
- Visually verify `keyboards/myson/keymap.png` after regenerating and commit both `keymap.svg` and `keymap.png`.

## Layout Conventions
- Based on the Miryoku layout, adapted with a dedicated Shift key on a thumb key.
- `_BASE` and `_TAP` mirror each other (with/without homerow mods); keep them in sync and update `get_quick_tap_term()` in `keymaps/default/keymap.c` whenever `_BASE` homerow mod-tap keys change.
- Includes `QK_BOOT` on a secondary layer (accessible on each half) with Tap Dance protection against accidental resets.
