"""Generate Gerber X3 test files exercising the .FlashText aperture attribute."""
import os, sys

OUT = sys.argv[1]
U = 1_000_000  # format 3.6, mm -> 1 mm = 1_000_000


def c(v):
    return int(round(v * U))


def header(title, func="Legend,Top", polarity="Positive"):
    return [
        f"G04 FlashText test: {title}*",
        "%TF.GenerationSoftware,FlashTextTestSuite,gen_tests,1.0*%",
        f"%TF.FileFunction,{func}*%",
        f"%TF.FilePolarity,{polarity}*%",
        "%FSLAX36Y36*%",
        "%MOMM*%",
        "%LPD*%",
        "G01*",
    ]


def poly(pts):
    """One closed contour inside a region statement (no G36/G37)."""
    out = [f"X{c(pts[0][0])}Y{c(pts[0][1])}D02*"]
    for x, y in pts[1:] + [pts[0]]:
        out.append(f"X{c(x)}Y{c(y)}D01*")
    return out


def rect(x, y, w, h):
    return poly([(x, y), (x + w, y), (x + w, y + h), (x, y + h)])


def glyph_L(x, y, s=1.0):
    # L: 0.6 x 1.0 em, stroke 0.15
    return poly([(x, y), (x + .6 * s, y), (x + .6 * s, y + .15 * s),
                 (x + .15 * s, y + .15 * s), (x + .15 * s, y + s), (x, y + s)])


def glyph_1(x, y, s=1.0):
    return rect(x + .2 * s, y, .15 * s, s)


def mirror_x(lines, axis):
    """Mirror X coordinates of contour lines about x=axis (for mirrored text)."""
    out = []
    for ln in lines:
        xs = ln[1:ln.index("Y")]
        x = int(xs)
        out.append(f"X{2 * c(axis) - x}" + ln[ln.index("Y"):])
    return out


def region(contours):
    return ["G36*"] + contours + ["G37*"]


def footer():
    return ["M02*"]


files = {}

# 01 — flash of a standard circle aperture; attribute on aperture, flashed twice
files["01_flash_standard_aperture.gbr"] = header("standard aperture flashed twice") + [
    "G04 Expect: both D03 flashes carry FlashText TP1*",
    "%TA.FlashText,TP1,C,R,,,Test point label*%",
    "%ADD10C,1.000000*%",
    "%TD*%",
    "D10*",
    f"X{c(5)}Y{c(5)}D03*",
    f"X{c(10)}Y{c(5)}D03*",
] + footer()

# 02 — block aperture containing the glyph regions
files["02_flash_block_aperture.gbr"] = header("block aperture with glyph regions") + [
    "G04 Expect: one flash of D11 carrying FlashText L1; regions inside the block are its image*",
    "%TA.FlashText,L1,C,R,Courier,1.0,Layer number (L1 is top)*%",
    "%ABD11*%",
] + region(glyph_L(0, 0)) + region(glyph_1(0.7, 0)) + [
    "%AB*%",
    "%TD*%",
    "D11*",
    f"X{c(5)}Y{c(5)}D03*",
] + footer()

# 03 — macro aperture (outline primitive) flashed
files["03_flash_macro_aperture.gbr"] = header("macro aperture") + [
    "G04 Expect: flash of D12 carrying FlashText V1.2*",
    "%AMTEXTBOX*",
    "4,1,4,0,0,2,0,2,0.5,0,0.5,0,0,0*%",
    "%TA.FlashText,V1.2,C,R,Arial,0.5,Version tag*%",
    "%ADD12TEXTBOX*%",
    "%TD*%",
    "D12*",
    f"X{c(5)}Y{c(5)}D03*",
] + footer()

# 04 — single region carrying the attribute directly
files["04_region_single.gbr"] = header("single region") + [
    "G04 Expect: one region object carrying FlashText L*",
    "%TA.FlashText,L,C,R,,,Single glyph region*%",
] + region(glyph_L(5, 5)) + [
    "%TD.FlashText*%",
] + footer()

# 05 — multi-contour string, then an untagged region after deletion
files["05_region_multi_then_untagged.gbr"] = header("multi-region string then untagged") + [
    "G04 Expect: two region objects (separate G36/G37) with FlashText L1, then one region with no FlashText*",
    "%TA.FlashText,L1,C,R,Courier,1.0,Layer ID*%",
] + region(glyph_L(5, 5)) + region(glyph_1(5.7, 5)) + [
    "%TD.FlashText*%",
] + region(rect(8, 5, 1, 1)) + footer()

# 06 — several contours in ONE region statement
files["06_region_multi_contour_one_statement.gbr"] = header("several contours in one G36/G37") + [
    "G04 Expect: two contours (two region objects per spec) in one G36/G37, both carrying FlashText L1*",
    "%TA.FlashText,L1,C,R,,,*%",
] + region(glyph_L(5, 5) + glyph_1(5.7, 5)) + [
    "%TD*%",
] + footer()

# 07 — barcode, empty R/M and size
bars = []
x = 5.0
for w in [0.2, 0.1, 0.1, 0.3, 0.1, 0.2, 0.1, 0.1, 0.3, 0.2]:
    bars += rect(x, 5, w, 3)
    x += w * 2
files["07_region_barcode.gbr"] = header("barcode as regions") + [
    "G04 Expect: all bar contours carry FlashText XZ12ADF type B; readability, size unspecified*",
    "%TA.FlashText,XZ12ADF,B,,Code128,,Project identifier*%",
] + region(bars) + [
    "%TD*%",
] + footer()

# 08 — mirrored text on bottom legend
files["08_region_mirrored_bottom.gbr"] = header("mirrored text on bottom legend", func="Legend,Bot") + [
    "G04 Expect: two regions with FlashText L4 flag M (mirrored); geometry is mirrored left-right*",
    "%TA.FlashText,L4,C,M,Courier,1.0,Bottom layer number*%",
] + region(mirror_x(glyph_L(5, 5), 6)) + region(mirror_x(glyph_1(5.7, 5), 6)) + [
    "%TD*%",
] + footer()

# 09 — minimal form: only mandatory fields, no trailing commas
files["09_minimal_fields.gbr"] = header("only mandatory fields") + [
    "G04 Expect: region with FlashText ABC, C; all optional fields absent (no trailing commas)*",
    "%TA.FlashText,ABC,C*%",
] + region(rect(5, 5, 2, 1)) + [
    "%TD*%",
] + footer()

# 10 — negative: draws with an aperture defined BEFORE the attribute
files["10_draws_not_tagged.gbr"] = header("draws are not tagged") + [
    "G04 Expect: D01 draws have NO FlashText (D10 defined before TA); the following region DOES*",
    "%ADD10C,0.150000*%",
    "%TA.FlashText,STROKE,C,R,,,Should not attach to draws*%",
    "D10*",
    f"X{c(5)}Y{c(5)}D02*",
    f"X{c(5)}Y{c(6)}D01*",
    f"X{c(5.6)}Y{c(6)}D01*",
] + region(rect(8, 5, 1, 1)) + [
    "%TD*%",
] + footer()

# 11 — value replaced mid-file; selective delete keeps other attributes
files["11_replace_and_selective_delete.gbr"] = header("replace value and selective delete") + [
    "G04 Expect: region1 FlashText A + AperFunction NonConductor; region2 FlashText B + NonConductor;*",
    "G04 region3 NonConductor only (FlashText deleted); region4 no attributes*",
    "%TA.AperFunction,NonConductor*%",
    "%TA.FlashText,A,C,R*%",
] + region(rect(5, 5, 1, 1)) + [
    "%TA.FlashText,B,C,R*%",
] + region(rect(7, 5, 1, 1)) + [
    "%TD.FlashText*%",
] + region(rect(9, 5, 1, 1)) + [
    "%TD*%",
] + region(rect(11, 5, 1, 1)) + footer()

# 12 — clear polarity: text knocked out of a dark rectangle
files["12_region_clear_polarity.gbr"] = header("knocked-out text, clear polarity") + [
    "G04 Expect: dark rectangle untagged; two LPC regions carry FlashText L2*",
] + region(rect(4, 4, 3, 2)) + [
    "%LPC*%",
    "%TA.FlashText,L2,C,R,Courier,1.0,Knocked-out layer ID*%",
] + region(glyph_L(4.8, 4.5)) + region(glyph_1(5.5, 4.5)) + [
    "%TD*%",
    "%LPD*%",
] + footer()

# 13 — step and repeat of a tagged flash
files["13_step_repeat_flash.gbr"] = header("step and repeat") + [
    "G04 Expect: 3x2 = 6 flash instances, each carrying FlashText P*",
    "%TA.FlashText,P,C,R,,,Panel marker*%",
    "%ADD13R,1.000000X0.500000*%",
    "%TD*%",
    "%SRX3Y2I5.000000J3.000000*%",
    "D13*",
    f"X{c(5)}Y{c(5)}D03*",
    "%SR*%",
] + footer()

# 14 — text with spaces and punctuation (no commas, % or *)
files["14_text_spaces_punctuation.gbr"] = header("spaces and punctuation in text") + [
    "G04 Expect: region with FlashText text 'REV A.2 (2026-12)'; comment field contains spaces*",
    "%TA.FlashText,REV A.2 (2026-12),C,R,Sans Serif,0.8,Revision mark on top legend*%",
] + region(rect(5, 5, 4, 0.8)) + [
    "%TD*%",
] + footer()

os.makedirs(OUT, exist_ok=True)
for name, lines in files.items():
    with open(os.path.join(OUT, name), "w", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
print(len(files), "files written")
