"""Remove credit lettering by fitting the clean CGs to each movie frame.

Fit darkening and cross-fades outside the text mask, then use the fitted
background under the lettering and codec fringe.
"""

import json
from functools import lru_cache
from itertools import combinations
from pathlib import Path

import numpy as np
from PIL import Image, ImageFilter

from tools.src.union.indexed_texture import read_original_pixels, unswizzle

CG_SEQUENCE = (
    1004,
    1006,
    1011,
    1021,
    1038,
    1048,
    1053,
    1058,
    1060,
    1063,
    1008,
    1016,
    1037,
    1043,
    1051,
    1055,
    1059,
    1062,
    1065,
    1069,
)


@lru_cache(maxsize=20)
def clean_cg(resource):
    meta = json.loads(Path("tools/src/union/cgs.json").read_text())[str(resource)][
        "content"
    ]
    original = Path("1_extracted/union/%05d.bin" % resource).read_bytes()
    palette, plane = meta["pallete"][0], meta["pixel"][0]
    if plane["width"] != 512 or plane["format"] != "-pspindex8":
        raise ValueError("Unexpected ending CG resource layout")
    colors = np.frombuffer(
        original[palette["offset"] : palette["offset"] + 1024], np.uint8
    ).reshape(256, 4)
    pixels = read_original_pixels(original, plane)
    if len(pixels) != 512 * 272:
        raise ValueError("Unexpected ending CG dimensions")
    indices = np.frombuffer(unswizzle(pixels, 512, 272), np.uint8).reshape(272, 512)
    return colors[indices[:, :480], :3].copy()


@lru_cache(maxsize=20)
def small_cg(resource):
    return np.asarray(
        Image.fromarray(clean_cg(resource)).resize((80, 46), Image.Resampling.BOX),
        np.float64,
    ).reshape(-1)


def fit_background(number, original):
    # The slide changes every 75 frames. Neighboring slides cover the native
    # dissolves; coefficients also retain the intro/end fades and darkening.
    index = min(len(CG_SEQUENCE) - 1, number // 75)
    ids = CG_SEQUENCE[max(0, index - 1) : min(len(CG_SEQUENCE), index + 2)]
    bright = Image.fromarray((original.max(axis=2) > 100).astype(np.uint8) * 255)
    valid = Image.eval(bright.filter(ImageFilter.MaxFilter(7)), lambda p: 255 - p)
    if number >= 1240:
        # Fading publisher logos can become darker than the ink threshold.
        # They are known foreground, not samples of the original CG.
        quiet = np.asarray(valid).copy()
        quiet[:, 145:350] = 0
        if number >= 1300:
            quiet[232:] = 0
        valid = Image.fromarray(quiet)
    valid = np.asarray(valid.resize((80, 46), Image.Resampling.BOX)) > 245
    mask = np.repeat(valid.reshape(-1), 3)
    target = np.asarray(
        Image.fromarray(original).resize((80, 46), Image.Resampling.BOX), np.float64
    ).reshape(-1)[mask]
    if len(target) < 300:
        raise ValueError("Not enough clean ending background samples")
    best = None
    for count in [1, 2]:
        for selected in combinations(ids, count):
            columns = np.array([small_cg(i)[mask] for i in selected]).T
            weights = np.linalg.lstsq(columns, target, rcond=None)[0]
            if (weights < 0).any() or weights.sum() > 0.45:
                continue
            error = float(np.mean((columns @ weights - target) ** 2))
            if best is None or error < best[0]:
                best = (error, selected, weights)
    if best is None or best[0] > 18:
        raise ValueError(
            "Ending CG reconstruction failed at frame %d: %r"
            % (number, best and best[0])
        )
    error, selected, weights = best
    background = sum(
        clean_cg(i).astype(np.float32) * w for i, w in zip(selected, weights)
    )
    if background.max() > 105:
        raise ValueError("Ending background exceeds the verified credit-ink threshold")
    return np.clip(np.rint(background), 0, 255).astype(np.uint8), dict(
        frame=number, resources=selected, weights=weights.tolist(), fit_mse=error
    )


def legal_reference(video, work):
    from tools.src.movie.credits_movie import decoded_frames

    reference = None
    for number, pixels in decoded_frames(video, work):
        if number == 1395:
            reference = pixels.copy()
    background, report = fit_background(1395, reference)
    core = reference[232:].max(axis=2) > 200
    mask = (
        np.asarray(
            Image.fromarray(
                (reference[232:].max(axis=2) > 105).astype(np.uint8) * 255
            ).filter(ImageFilter.MaxFilter(9))
        )
        > 0
    )
    delta = (reference[232:].astype(np.float64) - background[232:])[core]
    if core.sum() < 100 or float((delta * delta).sum()) < 100000:
        raise ValueError("Ending copyright reference has no complete lettering")
    return dict(mask=mask, core=core, delta=delta, fit_report=report)


def remove_old_letters(number, original, footer=None):
    background, report = fit_background(number, original)
    # Bright original ink is above every darkened CG pixel. Include the
    # original shadow, antialiasing and AVC ringing around the strokes.
    mask = (
        np.asarray(
            Image.fromarray((original.max(axis=2) > 105).astype(np.uint8) * 255).filter(
                ImageFilter.MaxFilter(9)
            )
        )
        > 0
    )
    if number >= 1240:
        # The native publisher logos remain untouched. Only a departing staff
        # line at the top and the later two-line copyright need replacement.
        allowed = np.zeros((272, 480), bool)
        if number < 1260:
            allowed[:80] = True
        mask &= allowed
        if number >= 1300 and footer is not None:
            mask[232:] |= footer["mask"]
    result = original.copy()
    result[mask] = background[mask]
    report["replaced_pixels"] = int(mask.sum())
    if number >= 1300 and footer is not None:
        delta = (original[232:].astype(np.float64) - background[232:])[footer["core"]]
        report["legal_alpha"] = float(
            np.clip(
                (delta * footer["delta"]).sum() / (footer["delta"] ** 2).sum(), 0, 1
            )
        )
    else:
        report["legal_alpha"] = 0.0
    return result, report
