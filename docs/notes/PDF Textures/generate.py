#!/usr/bin/env python3
"""
Procedural, seamlessly tileable PCB material textures.

Every texture function returns a float field in [-1, 1] (0 = neutral).
That field is then mapped to one of two greyscale encodings:

  overlay   centred on 50% grey; mid-grey leaves the colour unchanged.
            Use with PDF /SoftLight or /Overlay.
  multiply  white is the lightest value; white leaves the colour unchanged.
            Use with PDF /Multiply. It can only darken.

Parameters common to all texture functions:

  scale     feature-size multiplier. 1.0 matches the reference textures
            (a 512 px tile is roughly 16 mm). 2.0 makes every feature twice
            as large.
  strength  contrast, 0..1. In overlay mode this is the maximum deviation
            from mid-grey (1.0 spans black..white); in multiply mode it is
            the maximum darkening (1.0 reaches black).

All noise is built by filtering white noise in the frequency domain, which is
periodic by construction, so every texture tiles without seams.

Usage:
  py generate.py                                  # every material preset
  py generate.py weave --scale 1.5 --strength 0.2 -o my_fr4.png
  py generate.py brushed --mode multiply -o copper.png
  py generate.py weave -c 196,178,112 -c 222,214,190
  py generate.py cloudy -c mask -c 0,80,40        # all mask_* colours + one
  py generate.py --list

Textures go in "generated" beside this script (or -o). Each texture also gets a
preview sheet, in a "preview" folder beside "generated", showing it applied to
the matching COLOURS entries: mask_* -> every mask_* colour, enig -> enig,
etc. Overlay previews use /SoftLight, multiply previews use /Multiply.
"""

import argparse
import os
import re

import numpy as np
from PIL import Image, ImageDraw, ImageFont

#-------------------------------------------------------------------------------
# Noise primitives
#-------------------------------------------------------------------------------

def _normalise(field):
    """Zero mean, unit standard deviation."""
    field = field - field.mean()
    std = field.std()
    return field / std if std > 0 else field

def gaussian_noise(rng, size, sigma_x, sigma_y = None):
    """
    Tileable, Gaussian-blurred white noise with unit variance.
    sigma_x / sigma_y are the blur radii in pixels; unequal values give
    directional (anisotropic) noise.
    """
    if sigma_y is None: sigma_y = sigma_x
    white = rng.standard_normal((size, size))
    fy = np.fft.fftfreq(size)[:, None]
    fx = np.fft.fftfreq(size)[None, :]
    # Fourier transform of a Gaussian blur kernel
    response = np.exp(-2 * np.pi**2 * ((sigma_x * fx)**2 + (sigma_y * fy)**2))
    field = np.real(np.fft.ifft2(np.fft.fft2(white) * response))
    return _normalise(field)

def fbm(rng, size, sigma, octaves = 4, gain = 0.5, aspect = 1.0):
    """
    Fractal (multi-octave) noise. Each octave halves the feature size and
    multiplies the amplitude by `gain`. `aspect` stretches features along x.
    """
    result    = np.zeros((size, size))
    amplitude = 1.0
    for _ in range(octaves):
        result    += amplitude * gaussian_noise(rng, size, sigma * aspect, sigma)
        sigma     /= 2
        amplitude *= gain
    return _normalise(result)

def smoothstep(edge0, edge1, x):
    t = np.clip((x - edge0) / (edge1 - edge0), 0, 1)
    return t * t * (3 - 2 * t)

def finish(field):
    """Scale a field to [-1, 1], ignoring the extreme 0.5% of outliers."""
    field = field - field.mean()
    peak  = np.percentile(np.abs(field), 99.5)
    if peak > 0: field = field / peak
    return np.clip(field, -1, 1)

#-------------------------------------------------------------------------------
# Texture types
#-------------------------------------------------------------------------------

def weave(rng, size, scale = 1.0):
    """Woven glass cloth (FR4): alternating warp / weft yarn bundles."""
    cells = max(2, int(round(size / (16 * scale))))
    cells += cells % 2  # Even count so the checkerboard wraps seamlessly
    cell  = size / cells

    y, x = np.mgrid[0:size, 0:size].astype(float)
    i, u = np.divmod(x / cell, 1)
    j, v = np.divmod(y / cell, 1)
    horizontal = ((i + j) % 2) == 0

    # Rounded bundle cross-section: bright crown, dark edges between yarns
    across  = np.where(horizontal, v, u)
    profile = np.sqrt(np.sin(np.pi * across))

    # Individual glass filaments, running along each yarn
    filament_h = gaussian_noise(rng, size, 6 * scale, 0.6 * scale)
    filament_v = gaussian_noise(rng, size, 0.6 * scale, 6 * scale)
    filaments  = np.where(horizontal, filament_h, filament_v)

    # Uneven resin coverage
    blotch = fbm(rng, size, 40 * scale, octaves = 2)

    return finish(_normalise(profile) + 0.35 * filaments + 0.6 * blotch)

def brushed(rng, size, scale = 1.0):
    """Rolled / brushed metal (copper foil): fine horizontal streaks."""
    streaks = fbm(rng, size, 1.2 * scale, octaves = 2, aspect = 40)
    bands   = gaussian_noise(rng, size, 200 * scale, 6 * scale)
    grain   = gaussian_noise(rng, size, 0.6 * scale)
    return finish(streaks + 0.5 * bands + 0.2 * grain)

def cloudy(rng, size, scale = 1.0):
    """Soft, cloudy variation (solder mask): uneven coating thickness."""
    clouds = fbm(rng, size, 24 * scale, octaves = 3, gain = 0.45)
    grain  = gaussian_noise(rng, size, 0.8 * scale)
    return finish(clouds + 0.25 * grain)

def mottled(rng, size, scale = 1.0):
    """Blotchy patches (HASL): solder that has set unevenly."""
    base    = fbm(rng, size, 12 * scale, octaves = 3, gain = 0.45)
    patches = smoothstep(-0.8, 0.8, base)
    grain   = gaussian_noise(rng, size, 0.8 * scale)
    return finish(patches + 0.15 * grain)

def grain(rng, size, scale = 1.0):
    """Fine grain with a faint low-frequency wash (silk, plated finishes)."""
    fine = gaussian_noise(rng, size, 0.8 * scale)
    wash = fbm(rng, size, 48 * scale, octaves = 2)
    return finish(fine + 0.6 * wash)

TEXTURES = {
    "weave"  : weave,
    "brushed": brushed,
    "cloudy" : cloudy,
    "mottled": mottled,
    "grain"  : grain,
}

#-------------------------------------------------------------------------------
# Material presets: (texture type, scale, overlay strength)
#-------------------------------------------------------------------------------

PRESETS = {
    # Strengths match the peak-to-peak range of the reference PNGs
    "fr4"      : ("weave"  , 1.0, 0.15),
    "rogers"   : ("grain"  , 1.0, 0.09),
    "copper"   : ("brushed", 1.0, 0.08),
    "mask"     : ("cloudy" , 1.0, 0.06),
    "silk"     : ("grain"  , 1.0, 0.13),
    "enig"     : ("grain"  , 1.0, 0.09),
    "hasl"     : ("mottled", 1.0, 0.19),
    "osp"      : ("brushed", 1.0, 0.06),
    "silver"   : ("grain"  , 2.0, 0.06),
}

#-------------------------------------------------------------------------------
# Preview colours (R, G, B), from docs/notes/job.yaml.
# A preset previews with every colour named after it: "mask" -> mask_*.
#-------------------------------------------------------------------------------

COLOURS = {
    "fr4"          : [196, 178, 112],
    "rogers"       : [222, 214, 190],

    "copper"       : [150,  90,  50],

    "mask_green"   : [ 16,  93,  47],
    "mask_purple"  : [ 64,  21, 122],
    "mask_red"     : [170,  18,  28],
    "mask_yellow"  : [232, 199,  22],
    "mask_blue"    : [ 20,  62, 172],
    "mask_white"   : [249, 248, 245],
    "mask_black"   : [  4,   4,   9],

    "silk_white"   : [245, 245, 240],
    "silk_black"   : [ 20,  20,  20],
    "silk_yellow"  : [240, 200,  30],
    "silk_red"     : [200,  30,  30],
    "silk_blue"    : [ 30,  80, 190],
    "silk_green"   : [ 40, 150,  60],
    "silk_grey"    : [140, 140, 140],
    "silk_metallic": [200, 200, 205],

    "osp"          : [218, 138, 103],
    "hasl"         : [192, 192, 192],
    "enig"         : [212, 175,  55],
    "silver"       : [200, 200, 205],
}

#-------------------------------------------------------------------------------
# Encoding and output
#-------------------------------------------------------------------------------

def encode(field, mode, strength):
    """Map a [-1, 1] field to 8-bit grey for the given blend mode."""
    if mode == "overlay":
        grey = 0.5 + 0.5 * strength * field
    elif mode == "multiply":
        grey = 1.0 - strength * (1.0 - field) / 2  # field = +1 -> white
    else:
        raise ValueError(f"Unknown mode: {mode}")
    return np.round(np.clip(grey, 0, 1) * 255).astype(np.uint8)

def generate(texture, scale = 1.0, strength = 0.1, mode = "overlay",
             size = 512, seed = 0):
    """Generate one texture and return it as an 8-bit greyscale PIL image."""
    rng   = np.random.default_rng(seed)
    field = TEXTURES[texture](rng, size, scale)
    return Image.fromarray(encode(field, mode, strength), mode = "L")

def save(image, path):
    os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok = True)
    image.save(path, optimize = True)
    print(f"Saved {path}")

#-------------------------------------------------------------------------------
# Colours and previews
#-------------------------------------------------------------------------------

def colours_for(name, colours = COLOURS):
    """Colours named `name` or `name_*`, e.g. "mask" -> mask_green, mask_red..."""
    return {key: value for key, value in colours.items()
            if key == name or key.startswith(name + "_")}

def parse_colour(text):
    """
    A command-line colour: "R,G,B" (0..255), or a COLOURS name or
    prefix ("mask_green", "mask"). Returns a dict of name -> [R, G, B].
    """
    parts = [p for p in re.split(r"[,\s]+", text.strip()) if p]
    if len(parts) == 3 and all(p.isdigit() for p in parts):
        values = [int(p) for p in parts]
        if any(v > 255 for v in values):
            raise argparse.ArgumentTypeError(f"RGB values must be 0..255: {text}")
        return {"rgb_" + "_".join(parts): values}
    found = colours_for(text)
    if not found:
        raise argparse.ArgumentTypeError(
            f"Not an R,G,B triple or a known colour name: {text}")
    return found

def blend(colour, texture, mode):
    """Apply a texture to a flat colour with the PDF blend-mode formulae."""
    b = np.asarray(colour, float)[None, None, :] / 255
    t = texture.astype(float)[..., None] / 255
    if mode == "multiply":
        result = b * t
    else:  # PDF /SoftLight
        d = np.where(b <= 0.25, ((16 * b - 12) * b + 4) * b, np.sqrt(b))
        result = np.where(t <= 0.5, b - (1 - 2 * t) * b * (1 - b),
                                    b + (2 * t - 1) * (d - b))
    return np.round(np.clip(result, 0, 1) * 255).astype(np.uint8)

def preview(image, mode, colours, swatch = 256):
    """
    One swatch per colour, side by side. Top: the tile repeated 2x2 at half
    size, so seams would show. Bottom: a 1:1 crop. Label underneath.
    """
    texture = np.asarray(image)
    tiled   = Image.fromarray(np.tile(texture, (2, 2))).resize(
                  (swatch, swatch), Image.Resampling.LANCZOS)
    crop    = Image.fromarray(texture).crop((0, 0, swatch, swatch))
    label_h = 22

    sheet = Image.new("RGB", (swatch * len(colours), 2 * swatch + label_h), "white")
    draw  = ImageDraw.Draw(sheet)
    try:    font = ImageFont.load_default(size = 13)
    except: font = ImageFont.load_default()
    for n, (name, colour) in enumerate(colours.items()):
        x = n * swatch
        sheet.paste(Image.fromarray(blend(colour, np.asarray(tiled), mode)), (x, 0))
        sheet.paste(Image.fromarray(blend(colour, np.asarray(crop ), mode)), (x, swatch))
        rgb = ",".join(str(v) for v in colour)
        draw.text((x + 4, 2 * swatch + 4), f"{name} [{rgb}]", fill = "black", font = font)
    return sheet

def main():
    here = os.path.dirname(os.path.abspath(__file__))

    parser = argparse.ArgumentParser(
        description = "Generate tileable PCB material textures as greyscale PNGs, "
                      "plus colour previews in a \"preview\" folder beside them.")
    parser.add_argument("texture", nargs = "?", choices = sorted(TEXTURES),
        help = "texture type; omit to generate every material preset")
    parser.add_argument("--scale"   , type = float, default = 1.0,
        help = "feature-size multiplier (default 1.0)")
    parser.add_argument("--strength", type = float, default = 0.1,
        help = "contrast, 0..1 (default 0.1)")
    parser.add_argument("--mode", choices = ["overlay", "multiply", "both"],
        default = "both", help = "greyscale encoding (default both)")
    parser.add_argument("--size", type = int, default = 512,
        help = "tile size in pixels (default 512)")
    parser.add_argument("--seed", type = int, default = 0,
        help = "random seed; the same seed always gives the same image")
    parser.add_argument("-c", "--colour", action = "append", metavar = "COLOUR",
        help = "preview colour: R,G,B (0..255) or a colour name or "
               "prefix, e.g. 196,178,112 or mask_green or mask. Repeatable. "
               "Replaces the preset colours for every preview.")
    parser.add_argument("-o", "--output",
        help = "output file (single texture) or folder (presets)")
    parser.add_argument("--no-preview", action = "store_true",
        help = "only write the textures")
    parser.add_argument("--list", action = "store_true",
        help = "list texture types, presets and colours, then exit")
    args = parser.parse_args()

    if args.list:
        print("Texture types: " + ", ".join(sorted(TEXTURES)))
        print("Presets:")
        for name, (texture, scale, strength) in PRESETS.items():
            names = ", ".join(colours_for(name))
            print(f"  {name:10} {texture:8} scale={scale:<4} strength={strength:<5}"
                  f" colours: {names or '-'}")
        print("Colours:")
        for name, rgb in COLOURS.items():
            print(f"  {name:14} {rgb}")
        return

    user_colours = {}
    for text in args.colour or []:
        try:
            user_colours.update(parse_colour(text))
        except argparse.ArgumentTypeError as error:
            parser.error(str(error))

    def preview_colours(name):
        if user_colours: return user_colours
        return colours_for(name) or {"grey": [128, 128, 128]}

    def write(image, path, mode, colours):
        save(image, path)
        if args.no_preview: return
        # Beside a "generated" folder; otherwise inside the output's folder
        folder = os.path.dirname(os.path.abspath(path))
        if os.path.basename(folder) == "generated": folder = os.path.dirname(folder)
        folder = os.path.join(folder, "preview")
        save(preview(image, mode, colours), os.path.join(folder, os.path.basename(path)))

    modes = ["overlay", "multiply"] if args.mode == "both" else [args.mode]

    if args.texture:
        for mode in modes:
            if args.output and len(modes) == 1:
                path = args.output
            else:
                stem, ext = os.path.splitext(args.output or
                                os.path.join(here, "generated", args.texture + ".png"))
                path = f"{stem}_{mode}{ext or '.png'}"
            write(generate(args.texture, args.scale, args.strength, mode,
                           args.size, args.seed), path, mode,
                  preview_colours(args.texture))
        return

    # No texture given: every preset, into "generated" beside this script,
    # with previews in "preview" beside that
    folder = args.output or os.path.join(here, "generated")
    for name, (texture, scale, strength) in PRESETS.items():
        for mode in modes:
            write(generate(texture, scale, strength, mode, args.size, args.seed),
                  os.path.join(folder, f"{name}_{mode}.png"), mode,
                  preview_colours(name))

if __name__ == "__main__":
    main()
