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
  py generate.py --list
"""

import argparse
import os

import numpy as np
from PIL import Image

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
    "immersion": ("grain"  , 2.0, 0.06),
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

def main():
    parser = argparse.ArgumentParser(
        description = "Generate tileable PCB material textures as greyscale PNGs.")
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
    parser.add_argument("-o", "--output",
        help = "output file (single texture) or folder (presets)")
    parser.add_argument("--list", action = "store_true",
        help = "list texture types and presets, then exit")
    args = parser.parse_args()

    if args.list:
        print("Texture types: " + ", ".join(sorted(TEXTURES)))
        print("Presets:")
        for name, (texture, scale, strength) in PRESETS.items():
            print(f"  {name:10} {texture:8} scale={scale} strength={strength}")
        return

    modes = ["overlay", "multiply"] if args.mode == "both" else [args.mode]

    if args.texture:
        for mode in modes:
            if args.output and len(modes) == 1:
                path = args.output
            else:
                stem, ext = os.path.splitext(args.output or args.texture + ".png")
                path = f"{stem}_{mode}{ext or '.png'}"
            save(generate(args.texture, args.scale, args.strength, mode,
                          args.size, args.seed), path)
        return

    # No texture given: every preset, written beside this script in "generated"
    folder = args.output or os.path.join(
        os.path.dirname(os.path.abspath(__file__)), "generated")
    for name, (texture, scale, strength) in PRESETS.items():
        for mode in modes:
            save(generate(texture, scale, strength, mode, args.size,
                          args.seed), os.path.join(folder, f"{name}_{mode}.png"))

if __name__ == "__main__":
    main()
