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
- Regenerate `keyboards/myson/keymap.svg` and `keyboards/myson/keymap.png` from `keyboard.json` and `keymaps/default/keymap.c` by running `./keyboards/myson/draw_keymap.py`.

## Layout Conventions
- Based on the Miryoku layout, adapted with a dedicated Shift key on a thumb key.
- `_BASE` and `_TAP` mirror each other (with/without homerow mods); keep them in sync and update `get_quick_tap_term()` in `keymaps/default/keymap.c` whenever `_BASE` homerow mod-tap keys change.
- Includes `QK_BOOT` on a secondary layer (accessible on each half) with Tap Dance protection against accidental resets.
