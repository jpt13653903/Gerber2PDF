# Writing a Job File

A job file is a YAML file that tells Gerber2PDF which Gerber files to draw,
how to colour them, and how to arrange them into pages.
It replaces the obsolete command-line switches.

Run a job file by passing it to Gerber2PDF:

```
gerber2pdf job.yaml
```

This guide starts with the smallest job file that works, then adds one feature
at a time, ending with a photo-realistic rendering of a board with blended
layers, textures and lighting. You can follow along with the Gerber files in
[`docs/examples/USB PIC`](../examples/USB%20PIC).
The file names in this guide match those files.

## Contents

- [Background information](#Background-information)
- [The smallest job file](#the-smallest-job-file)
- [More than one page](#more-than-one-page)
- [Program and output options](#program-and-output-options)
- [Document properties](#document-properties)
- [More than one file on a page](#more-than-one-file-on-a-page)
- [Colour](#colour)
- [Page size and background](#page-size-and-background)
- [Mirroring the bottom side](#mirroring-the-bottom-side)
- [CMYK output](#cmyk-output)
- [Named layers: combining Gerber files](#named-layers-combining-gerber-files)
- [Realistic rendering](#realistic-rendering)
- [A complete example](#a-complete-example)
- [Reference](#reference)

--------------------------------------------------------------------------------

## Background information

### File paths

Every file name in a job file is relative to the job file itself, not to the
folder you run Gerber2PDF from.  The simplest arrangement is to put
`job.yaml` in the same folder as your Gerber files.

### A little YAML

You only need a few pieces of YAML syntax:

```yaml
key: value              # a setting
list:                   # a list, one item per "-"
  - first
  - second
inline_list: [1, 2, 3]  # the same kind of list, written on one line
inline_map: { a: 1, b: 2 }
# Anything after a "#" is a comment.
```

Indentation matters: use spaces, never tabs,
and keep items of the same list lined up.

### Editor support

The schema in [`docs/schema/job.schema.yaml`](../schema/job.schema.yaml)
describes every valid key.  Editors that use the YAML language server (for
example VS Code with the Red Hat YAML extension) can check your job file and
offer completion as you type.  Add this line at the top of the job file,
adjusting the path to point to the schema:

```yaml
# yaml-language-server: $schema=path/to/job.schema.yaml
```

The annotated [`docs/schema/job.example.yaml`](../schema/job.example.yaml)
lists every key with its default.  It is a useful companion to this guide.

--------------------------------------------------------------------------------

## The smallest job file

The only required key is `pages`, which is a list of the pages in the PDF.
The simplest page is just the name of a Gerber file:

```yaml
pages:
  - top_copper.grb
```

This produces a one-page PDF named `top_copper.pdf`, with the top copper
drawn in black on a transparent background.  The page is exactly the size of
the image (with a small border).

![The smallest job: top copper in black](images/output/smallest.svg)

Running this job is equivalent to passing the Gerber file directly:

```
gerber2pdf top_copper.grb
```

Gerber2PDF understands drill files directly,
so you don't need to convert them to Gerber first:

```yaml
pages:
  - drill_file.drl
```

or

```
gerber2pdf drill_file.drl
```

--------------------------------------------------------------------------------

## More than one page

Add more files to the list to get more pages, one file per page, in order:

```yaml
pages:
  - top_silk.grb
  - top_copper.grb
  - top_solder_mask.grb
  - board_outline.grb
```

### Naming a page

To choose the bookmark title yourself, write the page as a small map with a
`name` and a `file`:

```yaml
pages:
  - name: Top Silk
    file: top_silk.grb

  # The same thing, on one line:
  - { name: Top Copper, file: top_copper.grb }

  # You can mix both forms in the same list:
  - board_outline.grb
```

### Inferred page names

The PDF bookmark of the page is inferred as follows:

1. The page `name` specified in the Yaml, if it exists
2. The name of the first layer

The name of each layer is inferred as follows:

1. The layer `name` specified in the Yaml, if it exists
2. If the `name_is_filename` option is used (example below),
   the filename of the first make step
3. The image name (`IN`) in the Gerber, if it exists
4. The level name (`LN`) in the Gerber, if it exists
5. The filename of the first make step

```yaml
name_is_filename: true

pages:
  - top_silk.grb
  - top_copper.grb
```

--------------------------------------------------------------------------------

## Program and output options

A few top-level keys control the program and the output file.  They can go
anywhere at the top level, but by convention they come first.

```yaml
silent_exit: true   # don't wait for Enter before exiting
warnings:    false  # don't warn about deprecated Gerber features
output:      USB_PIC_Fab_Drawings   # writes USB_PIC_Fab_Drawings.pdf

pages:
  - top_copper.grb
  - bottom_copper.grb
```

--------------------------------------------------------------------------------

## Document properties

PDF viewers show a document's title in the title bar, and its other properties
in the document properties dialog (usually under *File* &rarr; *Properties*).
Four optional top-level keys set these:

```yaml
title:    USB PIC Programmer
author:   Jane Doe
subject:  Fabrication drawings, revision B
keywords: PCB, fabrication, USB, PIC

pages:
  - top_copper.grb
  - bottom_copper.grb
```

| Key        | Default              | Meaning                                                              |
| :--        | :------              | :------                                                              |
| `title`    | the output file name | Document title                                                       |
| `author`   | none                 | Who made the document                                                |
| `subject`  | none                 | What the document is about: a short description                      |
| `keywords` | none                 | Search keywords, written as one piece of text, separated with commas |

Quote a value if it contains a colon followed by a space, or starts with a
character that YAML treats specially, such as `#`, `[` or `{`:

```yaml
subject: "Revision B: fabrication drawings"
```

--------------------------------------------------------------------------------

## More than one file on a page

To draw several Gerber files on top of one another on a single page, give the
page a `layers` list instead of a `file`.  Each item of `layers` names one
file, and typically includes a colour (see the next section):

```yaml
pages:
  - name: Top
    layers:
      - file: top_copper.grb
        colour: [0, 128, 0]       # dark green
      - file: board_outline.grb
        colour: [0, 0, 0]         # black
```

Layers are drawn in order: the first is at the bottom, the last on top.

A page has either `file` or `layers`, never both.

--------------------------------------------------------------------------------

## Colour

### RGB colours

Give a layer a `colour` as a list of red, green and blue values, each from
0 to 255:

```yaml
pages:
  - name: Top
    layers:
      - file: top_copper.grb
        colour: [0, 128, 0]       # dark green
      - file: board_outline.grb
        colour: [0, 0, 0]         # black
```

### Transparency

Add a fourth value, alpha, to make a layer see-through.  Alpha also runs from
0 (invisible) to 255 (opaque, the default):

```yaml
      - file: top_solder_mask.grb
        colour: [135, 157, 175, 200]   # about 78% opaque
```

A semi-transparent layer lets the layers below it show through, so you can
see, for example, which copper pads have solder mask openings.

### Built-in colours

You can use any of the named built-in colours:

| Group         | Name            | Colour                                             | R, G, B       | Opacity |
| :----         | :---            | :-----                                             | :------       | :------ |
| General       | `black`         | ![black](images/colours/black.svg)                 |   0,   0,   0 | 100%    |
|               | `white`         | ![white](images/colours/white.svg)                 | 255, 255, 255 | 100%    |
| Base material | `base_fr4`      | ![base_fr4](images/colours/base_fr4.svg)           | 196, 178, 112 | 100%    |
|               | `base_rogers`   | ![base_rogers](images/colours/base_rogers.svg)     | 222, 214, 190 | 100%    |
| Copper        | `copper`        | ![copper](images/colours/copper.svg)               | 150,  90,  50 | 100%    |
| Solder mask   | `mask_green`    | ![mask_green](images/colours/mask_green.svg)       |  16,  93,  47 | 80%     |
|               | `mask_purple`   | ![mask_purple](images/colours/mask_purple.svg)     |  64,  21, 122 | 80%     |
|               | `mask_red`      | ![mask_red](images/colours/mask_red.svg)           | 170,  18,  28 | 80%     |
|               | `mask_yellow`   | ![mask_yellow](images/colours/mask_yellow.svg)     | 232, 199,  22 | 80%     |
|               | `mask_blue`     | ![mask_blue](images/colours/mask_blue.svg)         |  20,  62, 172 | 80%     |
|               | `mask_white`    | ![mask_white](images/colours/mask_white.svg)       | 249, 248, 245 | 80%     |
|               | `mask_black`    | ![mask_black](images/colours/mask_black.svg)       |   4,   4,   9 | 80%     |
| Silk screen   | `silk_white`    | ![silk_white](images/colours/silk_white.svg)       | 245, 245, 240 | 80%     |
|               | `silk_black`    | ![silk_black](images/colours/silk_black.svg)       |  20,  20,  20 | 80%     |
|               | `silk_yellow`   | ![silk_yellow](images/colours/silk_yellow.svg)     | 240, 200,  30 | 80%     |
|               | `silk_red`      | ![silk_red](images/colours/silk_red.svg)           | 200,  30,  30 | 80%     |
|               | `silk_blue`     | ![silk_blue](images/colours/silk_blue.svg)         |  30,  80, 190 | 80%     |
|               | `silk_green`    | ![silk_green](images/colours/silk_green.svg)       |  40, 150,  60 | 80%     |
|               | `silk_grey`     | ![silk_grey](images/colours/silk_grey.svg)         | 140, 140, 140 | 80%     |
|               | `silk_metallic` | ![silk_metallic](images/colours/silk_metallic.svg) | 200, 200, 205 | 80%     |
| Surface finish| `finish_osp`    | ![finish_osp](images/colours/finish_osp.svg)       | 218, 138, 103 | 100%    |
|               | `finish_hasl`   | ![finish_hasl](images/colours/finish_hasl.svg)     | 192, 192, 192 | 100%    |
|               | `finish_silver` | ![finish_silver](images/colours/finish_silver.svg) | 200, 200, 205 | 100%    |
|               | `finish_enig`   | ![finish_enig](images/colours/finish_enig.svg)     | 212, 175,  55 | 100%    |

Example:

```yaml
      - file: top_copper.grb
        colour: copper
      - file: top_silk.grb
        colour: silk_white
```

### Reusing your own colours

When the same custom colour appears on several pages, define it once with a
YAML *anchor* (`&name`) and refer to it with an *alias* (`*name`).  The
top-level `colours` key is a convenient place to keep the anchors; Gerber2PDF
itself ignores it.

```yaml
colours:
  - &copper  [  0, 128,   0     ]
  - &mask    [135, 157, 175, 200]
  - &silk    [191, 191,   0, 200]
  - &drill   [255, 255, 255     ]
  - &outline [  0,   0,   0     ]

pages:
  - name: Top
    layers:
      - file: top_copper.grb
        colour: *copper
      - file: top_solder_mask.grb
        colour: *mask
      - file: top_silk.grb
        colour: *silk
      - file: drill_file.drl
        colour: *drill
      - file: board_outline.grb
        colour: *outline
```

![The Top page with custom colours](images/output/colour_top.svg)

--------------------------------------------------------------------------------

## Page size and background

### Page size

`page_size` sets the size of every page:

| Value               | Meaning                                                                                                                        |
| :----               | :------                                                                                                                        |
| `tight` *(default)* | Each page is exactly the size of its own content (plus a small border).                                                        |
| `extents`           | Every page is the size of the combined extents of all pages, so the board stays in the same place as you flip through the PDF. |
| `A3`, `A4`, `letter`| Standard paper, with the image centred.                                                                                        |

For standard paper sizes, two more keys apply:

| Key            | Default | Meaning                                       |
| :--            | :------ | :------                                       |
| `orientation`  | `auto`  | `auto`, `portrait` or `landscape`.            |
| `scale_to_fit` | `false` | Scale the image up or down to fill the paper. |

```yaml
page_size:    A4
orientation:  landscape
scale_to_fit: true

pages:
  - top_copper.grb
  - bottom_copper.grb
```

### Background

Pages have a transparent background by default.  Set `background` to an RGB
colour to fill it:

```yaml
background: [255, 255, 255]   # white
```

The background is either fully transparent or fully opaque: an alpha below
128 means no background at all.  A page background also accepts a built-in
colour name.

### Per-page overrides

All of these top-level keys are defaults.  Any page can override them:

```yaml
page_size:  extents
background: [255, 255, 255]

pages:
  - top_copper.grb
  - bottom_copper.grb

  - name: Assembly Drawing
    page_size:    A4            # this page only
    orientation:  portrait
    scale_to_fit: true
    background:   [255, 255, 224]
    layers:
      - file: top_silk.grb
      - file: board_outline.grb
```

--------------------------------------------------------------------------------

## Mirroring the bottom side

Gerber files show every layer as seen from the top of the board.  To see the
bottom side as you would when holding the board upside down, mirror it with
`mirror: true` on the page.  The examples in this section use the colour
anchors defined in [Reusing your own colours](#reusing-your-own-colours).

```yaml
pages:
  - name: Bottom
    mirror: true
    layers:
      - file: bottom_copper.grb
        colour: *copper
      - file: bottom_solder_mask.grb
        colour: *mask
      - file: bottom_silk.grb
        colour: *silk
      - file: board_outline.grb
        colour: *outline
```

![The Bottom page, mirrored](images/output/mirror_bottom.svg)

The page's `mirror` is the default for its layers.  Each layer can override
it, which lets you place both sides of the board on one page:

```yaml
  - name: Top and Bottom
    layers:
      - file: top_copper.grb
        colour: *copper
      - file: board_outline.grb
        colour: *outline

      - file: bottom_copper.grb
        colour: *copper
        mirror: true
      - file: board_outline.grb
        colour: *outline
        mirror: true
```

![Both sides of the board on one page](images/output/mirror_top_and_bottom.svg)

--------------------------------------------------------------------------------

## CMYK output

For print shops that want CMYK, set `cmyk: true`.  The whole PDF is then
written in the CMYK colour space.

```yaml
cmyk: true
```

RGB colours still work, but they are converted approximately.  For exact
control, use the `_cmyk` form of each colour key.  CMYK colours have four
values (cyan, magenta, yellow, black) and an optional alpha, each from **0 to
100**, alpha included:

```yaml
cmyk: true
background_cmyk: [0, 0, 0, 0]          # white paper

pages:
  - name: Top
    layers:
      - file: top_copper.grb
        colour_cmyk: [100, 0, 100, 50]    # dark green
      - file: top_solder_mask.grb
        colour_cmyk: [25, 10, 0, 30, 78]  # 78% opaque
```

| RGB key      | CMYK key          |
| :------      | :-------          |
| `background` | `background_cmyk` |
| `colour`     | `colour_cmyk`     |

Use one or the other on any page or layer, never both.  A CMYK background is
opaque when its alpha is 50 or more.  Built-in colour names are accepted by
the `_cmyk` keys.

--------------------------------------------------------------------------------

## Named layers: combining Gerber files

So far every layer has been a single Gerber file drawn as-is.  A realistic
picture of a board needs more than that.  Gerber files describe what to
*manufacture*, which is not always what you *see*:

- The board outline is usually just a line, not a filled board.
- The board has holes, from the drill file.
- The solder mask file shows the *openings* in the mask, not the mask itself.
- The exposed copper (the part that gets a surface finish) is the copper
  *inside* those openings.

Named layers solve this.  You define them in a top-level `layers` list, build
each one from several Gerber files, and then use them on pages by name.

### Defining a named layer

Each named layer has a `name` and a `make` list.  `make` is a sequence of
steps, applied in order:

1. The first step is always `from`: the Gerber file to start with.
2. Each following step combines another file into the result so far:

| Step        | Result                                                   |
| :---        | :-----                                                   |
| `union`     | Add this file to the result.                             |
| `intersect` | Keep only the parts of the result that this file covers. |
| `subtract`  | Remove the parts of the result that this file covers.    |

Any step can also have two modifiers, which apply to that step's file only:

| Modifier   | Default | Meaning                                                                                 |
| :-------   | :------ | :------                                                                                 |
| `fill`     | `false` | Convert closed outlines to filled areas before combining, e.g. to fill a board outline. |
| `negative` | `false` | Invert this file before combining it.                                                   |

### Example: the bare board

Start from the board outline, filled, then cut out the holes:

```yaml
layers:
  - name: PCB
    make:
      - from:     board_outline.grb
        fill:     true
      - subtract: drill_file.drl
```

If your drill file includes routed larger holes,
subtract the filled version as well:

```yaml
layers:
  - name: PCB
    make:
      - from:     board_outline.grb
        fill:     true
      - subtract: drill_file.drl
      - subtract: drill_file.drl
        fill:     true
```

![Named layer: PCB](images/output/layer_pcb.svg)

### Example: the solder mask

The mask covers the whole board except the openings and the holes:

```yaml
  - name: Top Mask
    make:
      - from:     board_outline.grb
        fill:     true
      - subtract: top_solder_mask.grb
      - subtract: drill_file.drl
```

![Named layer: Top Mask](images/output/layer_top_mask.svg)

### Example: the exposed copper

The surface finish only shows where copper is inside a mask opening, and not
where it has been drilled away:

```yaml
  - name: Top Finish
    make:
      - from:      top_copper.grb
      - intersect: top_solder_mask.grb
      - subtract:  drill_file.drl
```

![Named layer: Top Finish](images/output/layer_top_finish.svg)

### About `negative`

`negative` turns a file inside out before it is combined.  Intersecting with
a negative file is the same as subtracting it, so these two layers are
identical:

```yaml
  - name: PCB A
    make:
      - from:      board_outline.grb
        fill:      true
      - subtract:  drill_file.drl

  - name: PCB B
    make:
      - from:      board_outline.grb
        fill:      true
      - intersect: drill_file.drl
        negative:  true
```

`negative` is most useful for files that are already drawn in negative, such
as some plane layers.

### Using named layers on a page

On a page, refer to a named layer with `layer:` instead of `file:`.  Named
layers and plain files can be mixed freely, and a named layer can be used on
as many pages as you like:

```yaml
pages:
  - name: Top
    layers:
      - layer: PCB
        colour: base_fr4
      - file: top_copper.grb
        colour: copper
      - layer: Top Mask
        colour: mask_green
      - layer: Top Finish
        colour: finish_enig
```

Each page layer has either `layer` or `file`, never both.  The layer's name is
also its PDF layer title.

![Top: Combined Layers](images/output/combined_layers.svg)

--------------------------------------------------------------------------------

## Realistic rendering

With named layers in place, three more features turn a schematic picture into
something that looks like the real board: the order of the layers, textures,
and lighting.

### Stacking order

Draw the layers in the same order they are built up in the factory,
from the bottom up:

| Order | Layer                   | Suggested colour         | Effect                                             |
| :---- | :----                   | :---------------         | :-----                                             |
| 1     | Bare board (`PCB`)      | `base_fr4`               | Opaque base, with holes cut out                    |
| 2     | Copper                  | `copper`                 | Opaque copper                                      |
| 3     | Solder mask (`Top Mask`)| `mask_green` (or other)  | 80% opaque, so copper under the mask shows through |
| 4     | Finish (`Top Finish`)   | `finish_enig` (or other) | Opaque, only on exposed copper                     |
| 5     | Silk screen             | `silk_white` (or other)  | 80% opaque, so copper and mask shows through       |

![The realistic layer stack in flat colours](images/output/realistic_flat.svg)

### Textures

A flat colour looks like a drawing.  A `texture` adds the surface grain of the
material on top of the layer's colour:

```yaml
      - layer: PCB
        colour:  base_fr4
        texture: fr4
```

The built-in textures are:

| Texture  | Use with            |
| :------  | :-------            |
| `fr4`    | `base_fr4`          |
| `rogers` | `base_rogers`       |
| `copper` | `copper`            |
| `mask`   | any `mask_*` colour |
| `silk`   | any `silk_*` colour |
| `enig`   | `finish_enig`       |
| `hasl`   | `finish_hasl`       |
| `osp`    | `finish_osp`        |
| `silver` | `finish_silver`     |

The texture is generated for the material, and tinted by the layer's colour,
so `mask` works with any mask colour.

You can also supply your own texture as a 512 &times; 512 pixel PNG file.
Give its file name, relative to the job file:

```yaml
      - layer: PCB
        colour:  base_fr4
        texture: textures/my_fr4.png
```

### Lighting

Finally, `lighting: true` on a page blends the finished page with a soft
lighting gradient, for a more natural look:

```yaml
pages:
  - name: Realistic Top
    lighting: true
    layers:
      # ...
```

Lighting applies to the whole page, after all its layers have been drawn.

### Putting it together

```yaml
layers:
  - name: PCB
    make:
      - from:     board_outline.grb
        fill:     true
      - subtract: drill_file.drl

  - name: Top Mask
    make:
      - from:     board_outline.grb
        fill:     true
      - subtract: top_solder_mask.grb
      - subtract: drill_file.drl

  - name: Top Finish
    make:
      - from:      top_copper.grb
      - intersect: top_solder_mask.grb
      - subtract:  drill_file.drl

pages:
  - name: Realistic Top
    lighting: true
    layers:
      - layer: PCB
        colour:  base_fr4
        texture: fr4
      - file: top_copper.grb
        colour:  copper
        texture: copper
      - layer: Top Mask
        colour:  mask_green
        texture: mask
      - file: top_silk.grb
        colour:  silk_white
        texture: silk
      - layer: Top Finish
        colour:  finish_enig
        texture: enig
```

![The same stack with textures and lighting](images/output/realistic_top.svg)

--------------------------------------------------------------------------------

## A complete example

This job file produces realistic views of both sides, and one plain page per
Gerber file, all at the same page size so that they line up when you flip
through the PDF.

```yaml
# yaml-language-server: $schema=../../schema/job.schema.yaml

title:       USB PIC Programmer
subject:     Fabrication drawings
keywords:    PCB, fabrication, USB, PIC

silent_exit: true
output:      USB_PIC
page_size:   extents

#--- Named layers --------------------------------------------------------------

layers:
  - name: PCB
    make:
      - from:     board_outline.grb
        fill:     true
      - subtract: drill_file.drl

  - name: Top Mask
    make:
      - from:     board_outline.grb
        fill:     true
      - subtract: top_solder_mask.grb
      - subtract: drill_file.drl

  - name: Top Finish
    make:
      - from:      top_copper.grb
      - intersect: top_solder_mask.grb
      - subtract:  drill_file.drl

  - name: Bottom Mask
    make:
      - from:     board_outline.grb
        fill:     true
      - subtract: bottom_solder_mask.grb
      - subtract: drill_file.drl

  - name: Bottom Finish
    make:
      - from:      bottom_copper.grb
      - intersect: bottom_solder_mask.grb
      - subtract:  drill_file.drl

#--- Pages ---------------------------------------------------------------------

pages:

  # Realistic views

  - name: Realistic Top
    lighting: true
    layers:
      - { layer: PCB,            colour: base_fr4,    texture: fr4    }
      - { file:  top_copper.grb, colour: copper,      texture: copper }
      - { layer: Top Mask,       colour: mask_green,  texture: mask   }
      - { file:  top_silk.grb,   colour: silk_white,  texture: silk   }
      - { layer: Top Finish,     colour: finish_enig, texture: enig   }

  - name: Realistic Bottom
    lighting: true
    mirror:   true
    layers:
      - { layer: PCB,               colour: base_fr4,    texture: fr4    }
      - { file:  bottom_copper.grb, colour: copper,      texture: copper }
      - { layer: Bottom Mask,       colour: mask_green,  texture: mask   }
      - { file:  bottom_silk.grb,   colour: silk_white,  texture: silk   }
      - { layer: Bottom Finish,     colour: finish_enig, texture: enig   }

  # One page per file

  - top_silk.grb
  - bottom_silk.grb
  - top_copper.grb
  - bottom_copper.grb
  - top_solder_mask.grb
  - bottom_solder_mask.grb
  - drill_file.drl
  - board_outline.grb
```

| Realistic Top                                     | Realistic Bottom                                        |
| :------------                                     | :---------------                                        |
| ![Realistic Top](images/output/realistic_top.svg) | ![Realistic Bottom](images/output/realistic_bottom.svg) |

--------------------------------------------------------------------------------

## Reference

The schema, [`docs/schema/job.schema.yaml`](../schema/job.schema.yaml), is the
authoritative definition.  This is a summary.  The last column gives the
equivalent command-line option of earlier versions, where there is one.

### Top level

| Key                | Type                                 | Default          | Command line        |
| :--                | :---                                 | :------          | :-----------        |
| `title`            | text                                 | output file name |                     |
| `author`           | text                                 | none             |                     |
| `subject`          | text                                 | none             |                     |
| `keywords`         | text                                 | none             |                     |
| `silent_exit`      | `true` / `false`                     | `false`          | `-silentexit`       |
| `warnings`         | `true` / `false`                     | `true`           | `-nowarnings`       |
| `output`           | file name, no extension              | last file read   | `-output`           |
| `cmyk`             | `true` / `false`                     | `false`          | `-CMYK`             |
| `name_is_filename` | `true` / `false`                     | `false`          | `-name_is_filename` |
| `page_size`        | `tight` `extents` `A3` `A4` `letter` | `tight`          | `-page_size`        |
| `orientation`      | `auto` `portrait` `landscape`        | `auto`           | `-orientation`      |
| `scale_to_fit`     | `true` / `false`                     | `false`          | `-scale_to_fit`     |
| `background`       | `[R, G, B, A]` 0&ndash;255           | transparent      | `-background`       |
| `background_cmyk`  | `[C, M, Y, K, A]` 0&ndash;100        | transparent      | `-backgroundCMYK`   |
| `colours`          | anything (ignored)                   |                  |                     |
| `layers`           | list of named layers                 | none             |                     |
| `pages`            | list of pages *(required)*           |                  |                     |

### Named layer (item of top-level `layers`)

| Key    | Type                       |
| :--    | :---                       |
| `name` | text *(required)*          |
| `make` | list of steps *(required)* |

### Make step (item of `make`)

| Key         | Type             | Default | Command line     |
| :--         | :---             | :------ | :-----------     |
| `from`      | file name        |         |                  |
| `union`     | file name        |         |                  |
| `intersect` | file name        |         |                  |
| `subtract`  | file name        |         |                  |
| `fill`      | `true` / `false` | `false` | `-strokes2fills` |
| `negative`  | `true` / `false` | `false` |                  |

Exactly one of `from`, `union`, `intersect` and `subtract` per step.
The first step is `from`.

### Page (item of `pages`)

A page is either a file name, or a map with these keys:

| Key               | Type                        | Default                 |
| :--               | :---                        | :------                 |
| `name`            | text                        | name of the first layer |
| `file`            | file name                   |                         |
| `lighting`        | `true` / `false`            | `false`                 |
| `mirror`          | `true` / `false`            | `false`                 |
| `page_size`       | as top level                | top-level value         |
| `orientation`     | as top level                | top-level value         |
| `scale_to_fit`    | as top level                | top-level value         |
| `background`      | RGB colour or colour name   | top-level value         |
| `background_cmyk` | CMYK colour or colour name  | top-level value         |
| `layers`          | list of page layers         |                         |

Exactly one of `file` and `layers`.

### Page layer (item of a page's `layers`)

| Key           | Type                                          | Default             | Command line           |
| :--           | :---                                          | :------             | :-----------           |
| `layer`       | name of a named layer                         |                     |                        |
| `file`        | file name                                     |                     |                        |
| `colour`      | `[R, G, B, A]` 0&ndash;255, or colour name    | `[0, 0, 0, 255]`    | `-colour`              |
| `colour_cmyk` | `[C, M, Y, K, A]` 0&ndash;100, or colour name |                     | `-colourCMYK`          |
| `mirror`      | `true` / `false`                              | the page's `mirror` | `-mirror`, `-nomirror` |
| `texture`     | built-in texture name, or `.png` file         | none                |                        |

Exactly one of `layer` and `file`.

--------------------------------------------------------------------------------
