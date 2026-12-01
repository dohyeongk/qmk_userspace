#!/usr/bin/env python3
"""Generate myson keymap.svg and keymap.png from QMK config and keymap.c."""

import json
import re
import subprocess
from pathlib import Path

LAYER_KEYCODE_RE = re.compile(r"\b(LT|MO|TG|TO|DF|OSL|TT)\(\s*([A-Za-z_][A-Za-z0-9_]*)")


def parse_layer_names(keymap_c: Path) -> tuple[list[str], list[str]]:
    """Extract ordered enum layer identifiers and display names from keymap.c."""
    src = keymap_c.read_text(encoding="utf-8")
    match = re.search(r"enum\s+layers\s*\{([^}]*)\}", src)
    if not match:
        raise RuntimeError(f"Could not find `enum layers` in {keymap_c}")

    body = re.sub(r"//.*", "", match.group(1))
    raw_layers = [
        re.sub(r"=.*", "", entry).strip()
        for entry in body.split(",")
        if entry.strip()
    ]
    display_layers = [name.lstrip("_") or name for name in raw_layers]
    return raw_layers, display_layers


def replace_layer_enums(data: dict, raw_layers: list[str]) -> dict:
    """Replace enum layer names with numeric indices in QMK layer keycodes."""
    layer_index = {name: str(idx) for idx, name in enumerate(raw_layers)}

    def _sub(match: re.Match[str]) -> str:
        op, name = match.group(1), match.group(2)
        return f"{op}({layer_index.get(name, name)}"

    for layer in data.get("layers", []):
        for i, keycode in enumerate(layer):
            layer[i] = LAYER_KEYCODE_RE.sub(_sub, keycode)
    return data


def main() -> None:
    myson_dir = Path(__file__).resolve().parent
    repo_root = myson_dir.parents[1]
    keymap_c = myson_dir / "keymaps" / "default" / "keymap.c"
    keyboard_json = myson_dir / "keyboard.json"
    config_yaml = myson_dir / "keymap_drawer.config.yaml"
    svg_path = myson_dir / "keymap.svg"
    png_path = myson_dir / "keymap.png"

    raw_layers, display_layers = parse_layer_names(keymap_c)

    c2json = subprocess.run(
        ["qmk", "c2json", "-kb", "myson", "-km", "default", str(keymap_c)],
        cwd=repo_root,
        text=True,
        capture_output=True,
        check=True,
    )
    keymap_data = replace_layer_enums(json.loads(c2json.stdout), raw_layers)

    parsed = subprocess.run(
        ["keymap", "-c", str(config_yaml), "parse", "-l", *display_layers, "-q", "-"],
        cwd=repo_root,
        input=json.dumps(keymap_data),
        text=True,
        capture_output=True,
        check=True,
    )

    subprocess.run(
        [
            "keymap",
            "-c",
            str(config_yaml),
            "draw",
            "-j",
            str(keyboard_json),
            "-",
            "-o",
            str(svg_path),
        ],
        cwd=repo_root,
        input=parsed.stdout,
        text=True,
        check=True,
    )

    subprocess.run(
        [
            "inkscape",
            "--export-type=png",
            f"--export-filename={png_path}",
            "--export-dpi=192",
            "--export-background=#ffffff",
            "--export-background-opacity=1",
            str(svg_path),
        ],
        cwd=repo_root,
        check=True,
    )


if __name__ == "__main__":
    main()
