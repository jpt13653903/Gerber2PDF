# .FlashText test suite

These are 14 small Gerber X3 files (format 3.6, mm) for testing how a reader handles the `.FlashText` aperture attribute. The first comment line of each file names the case, and the `G04 Expect:` comment says what result it should give. `expected.json` is the machine-readable oracle. For every top-level graphics object it lists the object kind, its polarity, the parsed `.FlashText` fields (a missing or empty field is `null`), and any other aperture attributes.

| File | What it tests |
|---|---|
| 01_flash_standard_aperture | Attribute on a circle aperture, flashed twice. Both flashes carry it |
| 02_flash_block_aperture | Block aperture (`AB`) whose image is glyph regions, flashed once |
| 03_flash_macro_aperture | Macro aperture (outline primitive) |
| 04_region_single | Attribute attached directly to one region |
| 05_region_multi_then_untagged | Two tagged regions, then `TD.FlashText`, then an untagged region |
| 06_region_multi_contour_one_statement | Two contours in one `G36`/`G37`. Each contour is its own region and is tagged |
| 07_region_barcode | Type `B`, with empty readability and size fields |
| 08_region_mirrored_bottom | `M` flag on `Legend,Bot`, with geometry mirrored left to right |
| 09_minimal_fields | Mandatory fields only, no trailing commas |
| 10_draws_not_tagged | Negative case: `D01` draws use an aperture defined before `TA`, so they are untagged. The region after them is tagged |
| 11_replace_and_selective_delete | Value replaced mid-file. `TD.FlashText` keeps `.AperFunction`, and `TD` clears everything |
| 12_region_clear_polarity | Text knocked out with `LPC` inside a dark rectangle |
| 13_step_repeat_flash | `SR` 3×2. All 6 instances are tagged |
| 14_text_spaces_punctuation | Spaces and parentheses in the text and comment fields |

Notes:
- In 02, the regions inside the block are also created while `.FlashText` is in the dictionary, so strictly speaking they carry it too. `expected.json` lists only top-level objects, which here is the flash.
- `expected.json` was produced by a small independent attribute tracker, not by a reference viewer. Check the files once in Ucamco's Reference Gerber Viewer before treating them as ground truth.
- The suite leaves out text containing `,`, `%` or `*`, because escaping rules for attribute fields depend on the spec revision.
