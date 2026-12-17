"""Compile shared button captions from the UI additions translation sheet."""

import json
from pathlib import Path

from PIL import Image

from tools.src.pr.capture_ui import control_bitmap
from tools.src.text import catalog

# Bank 0 sprites 51, 27, 26, 53, 54. Button icons have separate source cells.
CELLS = [
    ("window", 118, 16, 66, 20),
    ("hide", 184, 16, 36, 20),
    ("show", 220, 16, 36, 20),
    ("skip", 154, 36, 60, 20),
    ("next", 214, 36, 34, 20),
]


def compile_shared_prompts(pixels, palette, preview="4_build/shared-prompts"):
    if pixels.shape != (192, 256) or palette.shape != (256, 4):
        raise ValueError("Unsupported shared button-prompt atlas")
    text = catalog()
    result = pixels.copy()
    layout = []
    for name, x, y, w, h in CELLS:
        label = text["ui_prompt_" + name]
        cell = control_bitmap(label, w, h, palette, 10, 14)
        result[y : y + h, x : x + w] = cell
        layout.append(
            dict(
                key="ui_prompt_" + name,
                text=label,
                rect=[x, y, w, h],
                ink_bounds=Image.fromarray(cell).getbbox(),
            )
        )
    if preview:
        folder = Path(preview)
        folder.mkdir(parents=True, exist_ok=True)
        Image.fromarray(palette[result]).save(folder / "atlas.png")
        for name, x, y, w, h in CELLS:
            Image.fromarray(palette[result[y : y + h, x : x + w]]).resize(
                (w * 4, h * 4), Image.Resampling.NEAREST
            ).save(folder / (name + ".png"))
        (folder / "layout.json").write_text(json.dumps(layout, indent=2) + "\n")
    return result
