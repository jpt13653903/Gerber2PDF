# Gerber X3 In-Memory Data Model

A language-neutral scheme for reading Gerber files into a local data structure for manipulation. This version follows the **Gerber Layer Format Specification, Revision 2026.05**. Section numbers in brackets, such as [§4.11], refer to that document.

> Revision 2026.05 is an editorial update: typo fixes and text improvements [§11.1]. The most recent changes that affect the model come from 2024.05 (`.CMnt` value `Pressfit`, comment attributes, graphics state after `AB`) and 2023.08 (the aperture for non-key component pins, and the rule that mirroring comes before rotation) [§11.2–11.3].

---

## 1. Guiding principles

1. **Resolve the state machine while parsing.** The model stores graphical objects with their state already applied, not the commands. The object stream itself has no state [§2.9].
2. **Order is semantic.** Objects are superimposed in the order they were created, and clear objects erase everything beneath them [§2.3]. Lists, never sets.
3. **Share definitions and reference instances.** Apertures, macros and blocks are defined once. Aperture numbers can never be reassigned [§4.3].
4. **Keep one source of truth.** Component, net and attribute groupings are derived indexes.
5. **Store each number in the form the spec uses.** Coordinate data is exact integers. Parameters are IEEE doubles [§3.4].
6. **Be liberal on input.** An unknown command must produce a warning, be skipped, and processing must continue. That is mandatory reader behaviour [§2.12]. Legacy constructs are normalized as they're read (§10).

---

## 2. Top-level structure

```
GerberJob                          // optional: the files of one board
  layers:  List<GerberImage>       // keyed by parsed .FileFunction
  jobFile: GerberJobFile?

GerberImage                        // one file = one image [§2.1]
  unit:          MM | INCH         // MO, exactly once, in the header [§4.2.1]
  intDigits:     1..6              // from FS; decimals are always 6 [§4.2.2]
  fileAttributes: AttrDict         // TF, immutable [§5.2]
  apertures:     Map<ApertureId, Aperture>   // ONE global table, incl. those defined inside AB/SR
  macros:        Map<Name, MacroTemplate>
  objects:       List<GraphicsObject>        // top-level stream; ORDER IS SEMANTIC
  md5:           { declared: Hex?, computed: Hex? }   // .MD5 [§5.6.9]
  comments:      List<(position, text)>      // optional, for write-back
  diagnostics:   List<Diagnostic>            // skipped commands, legacy usage, validation

  // derived (lazy, discard after any change to the structure)
  bbox, attrIndex, componentIndex, netIndex
```

---

## 3. Numbers and coordinates

| Quantity | Spec type | Model type |
|---|---|---|
| X, Y, I, J coordinate data | integer, must fit int32 [§3.4.1] | **int64**, raw value in units of 10⁻⁶ of the file unit |
| Aperture and macro parameters, LR angle, LS scale | decimal, must fit an IEEE double [§3.4.2] | double (optionally keep the source text for exact write-back) |
| SR step distances I/J | **decimal in MO units, not coordinate data** [§4.12] | double |
| Attribute numbers (`.CRot`, `.CHgt`, `.DrillTolerance`) | decimal in a field | double, parsed by typed accessors |

- FS now always has 6 decimals, so a raw coordinate is nanometres (mm files) or micro-inches (inch files). Store it as int64. Raw values fit in int32, but derived values (SR offsets, transforms) may not.
- **Mixing files in a job**: convert to a common integer base of **0.1 nm**. A nanometre is 10 of these and a micro-inch is exactly 254, so the conversion stays exact.
- **Arc centers**: I/J are signed offsets from the arc's start point [§4.7.2]. Store the absolute center as an integer point.
- **Modal coordinates**: an X or Y left out takes the current point's value. Resolve this while parsing. I and J are never modal: both are mandatory in circular D01 [§4.8.2].

---

## 4. Apertures

```
ApertureId = int, 10 ≤ id ≤ 2^31−1, unique, never reassigned   [§4.3]

Aperture =
  | Circle   { d ≥ 0, hole: Hole? }            // only C may have size zero [§4.3.3]
  | Rect     { x > 0, y > 0, hole: Hole? }
  | Obround  { x > 0, y > 0, hole: Hole? }
  | Polygon  { od > 0, n: 3..12, rotation, hole: Hole? }   // vertex on +X at rotation 0
  | Macro    { template: MacroTemplate, args: List<double>,
               primitives: List<ResolvedPrimitive> }       // evaluated once at AD
  | Block    { body: List<GraphicsObject> }                // AB, see §6

  every aperture: attrs: AttrDictRef   // aperture attributes, snapshot at AD / closing AB

Hole = Round { d > 0 }                 // centered, must fit strictly inside
     | LegacyRect { x, y }             // deprecated; does NOT rotate with the aperture [§8.2.2]
```

- **Holes are transparent.** Objects underneath show through, and a hole doesn't clear anything [§4.4.6]. The renderer must not treat a hole as a clear object.
- An aperture's origin is its geometric center for standard apertures, the macro's (0,0) for macros, and the file's (0,0) for blocks [§2.2].

### 4.1 Macro templates

```
MacroTemplate {
  name                                  // unique; not C, R, O, P [§4.5]
  body: List<MacroStatement>
}

MacroStatement =
  | Comment   { text }                  // primitive 0
  | VarDef    { n, expr: Expr }         // $n = expr
  | Primitive { code, params: List<Expr> }

Expr = Const(double) | Var(n) | Neg(Expr) | Add | Sub | Mul | Div   // 'x' is multiply
```

**Evaluation at AD** [§4.5.4]:

- Set `$1..$k` from the AD arguments. Then walk the body **in order**. A `VarDef` binds a new variable. Undefined variables are 0. Redefining a variable makes the file invalid.
- Each primitive is evaluated with the variables bound at that point in the walk.

```
ResolvedPrimitive =                     // all rotations are about the MACRO origin, not the primitive center
  | Circle     { exposure, d, cx, cy, rot }          // code 1 (rot optional, default 0)
  | VectorLine { exposure, w, x1, y1, x2, y2, rot }  // code 20 (and legacy 2)
  | CenterLine { exposure, w, h, cx, cy, rot }       // code 21 (and legacy 22, converted)
  | Outline    { exposure, points (closed), rot }    // code 4: linear only, ≤ 5000 vertices
  | Polygon    { exposure, n: 3..12, cx, cy, d, rot }// code 5
  | Thermal    { cx, cy, od, id, gap, rot }          // code 7: exposure always ON
  | LegacyMoire{ … }                                 // code 6, deprecated
```

- The list is ordered. Exposure off erases only primitives that came **earlier in the same macro**. The result is always a strictly positive shape and never clears anything in the image [§4.5.2].
- Legacy primitive 22 (lower-left line) can be converted exactly to `CenterLine` by moving the reference point to the center. This works because rotation is about the macro origin either way.

---

## 5. Graphical objects

```
GraphicsObject =
  | Draw       { start, end, aperture: ApertureId }        // stroked line segment
  | Arc        { start, end, center, dir: CW | CCW, aperture: ApertureId }
  | Flash      { at, aperture: ApertureId }                // standard or macro aperture
  | BlockFlash { at, block: ApertureId }                   // flash of a Block aperture, see §6
  | Region     { contours: List<Contour>, aperAttrs: AttrDictRef }
  | StepRepeat { nx ≥ 1, ny ≥ 1, dx ≥ 0, dy ≥ 0, body: List<GraphicsObject> }

Contour = { start: Point, segments: List<LineTo(end) | ArcTo(end, center, dir)> }  // explicitly closed

Common fields (meaning depends on the kind; see the table):
  polarity:  Dark | Clear
  transform: { mirror: N | X | Y | XY, rotation: deg, scale: > 0 }   // mirror first, then rotate [§4.9]
  objAttrs:  AttrDictRef        // object attributes, snapshot at creation
  source:    { line, col }
```

| Kind | Polarity | Transform (LM/LR/LS) | Attributes |
|---|---|---|---|
| Draw / Arc | yes | yes. Scale changes the stroke width. Mirror and rotate do nothing to a circle, but keep them (legacy rectangle draws) | aperture's (inherited) + own object attributes |
| Flash | yes | yes, about the flash point | aperture's + own |
| BlockFlash | yes (**toggles** the block contents, §6) | yes, applied to the whole block | block aperture's + own (§6.4) |
| Region | yes | **no**: transforms don't affect creating a region [§4.9.1] | own `aperAttrs` + own object attributes |
| StepRepeat | none | none | none of its own |

Rules from the spec that the model must keep:

- **Draws and arcs use only the solid circle standard aperture**, including diameter 0 [§2.3]. Legacy files may draw with a rectangle (deprecated [§8.2.3]). Allow it, with a warning.
- **Zero-size objects are real objects.** They aren't visible but carry information such as outlines or fiducials [§4.3.3]. Never drop them.
- **A zero-length draw is a Draw, not a Flash.** The image is the same but the meaning isn't [§4.8.1].
- **Arcs**: when start equals end, the arc is a full 360° circle [§4.7.2]. The two radii may differ slightly ("arc deviation"). Keep the center exactly as given and never "repair" it. Any monotonic curve inside the deviation ring is a valid rendering.
- **Regions**: one G36/G37 statement becomes one `Region` with several contours. The spec deliberately leaves open how many region objects a statement creates, so one per statement is valid [§4.10.1]. Each contour is filled separately and the filled area is their union. Contour direction doesn't matter. All contours in a statement share the same object attributes, because attribute commands aren't allowed inside a region statement.
- **Effective attributes** of an object = its aperture's attributes (or a region's own `aperAttrs`) ∪ its object attributes. Attribute names are unique across domains, so the two sets can't clash [§5.1].

---

## 6. Blocks (`AB`) and step-and-repeat (`SR`)

### 6.1 Coordinates and origin

- A block's origin is **the (0,0) point of the file** [§2.4, §4.11.1]. Store the body exactly as parsed, in file coordinates. A flash at P puts the block's (0,0) at P.
- Once a block is added to the stream, its objects act like any others. A clear object inside a block clears everything beneath it, not only other objects in the block [§2.4].

### 6.2 Flashing a block

- The flash transform (LM, then LR, then LS, about the flash point) applies to **the whole block**: the positions and shapes of every inner object. That **includes regions** inside the block, even though transforms don't affect creating a region directly.
- **Polarity**: flashed with LPD, the block goes in unchanged. Flashed with LPC, every object in it flips polarity, at every nesting level [§4.11.1]. A leaf's effective polarity = its own polarity XOR (number of clear-polarity BlockFlashes on its path, mod 2).
- **Composing transforms**: represent each transform as an affine matrix, with mirror as part of the 2×2 matrix and scale uniform. A leaf's world transform = (outer flash) ∘ … ∘ (inner flash) ∘ (the leaf's own aperture transform about its own flash point).
- Flashing a block moves the current point but leaves the rest of the graphics state alone.

### 6.3 Structural rules

| Rule | Source |
|---|---|
| AB can nest. AB **cannot** contain SR. | [§4.11.2] |
| SR cannot nest. An SR body **can** contain AB definitions and block flashes. | [§3.5, §4.12] |
| Apertures and macros defined inside AB or SR are **global** from then on | [§4.11.2] |
| A block aperture is added to the table by the **closing** `AB` | [§4.11.1] |
| An SR body is the collected **objects**, not commands: every copy is identical, whatever state changes happen inside it | [§4.12] |
| **SR copy order: all Y steps first, then X.** That is column 0 for y = 0..ny−1, then column 1, and so on. The order matters when polarities are mixed. | [§4.12] |
| SR has no transform and no polarity of its own. dx and dy are decimals in MO units. | [§4.12] |
| M02 can't appear inside a block or region statement | [§4.13] |

### 6.4 Attributes at group boundaries

- Objects inside a body keep the snapshots taken when they were created.
- A `BlockFlash` carries the block aperture's attributes (snapshot at the closing `AB`) plus the object attributes of the D03 that flashed it.
- **The spec doesn't say** how these combine with the inner objects' attributes. Keep both levels separate and choose a documented rule for which one wins. `.FlashText` [§5.6.12] suggests reading the block-level attributes as describing the flashed group as a whole.

### 6.5 Parser state (corrects the earlier version of this document)

- **Gerber has no stack of graphics states** [§4.11.2]. After `AB` closes, the graphics state is whatever it was at the end of the block body, except that the current point becomes undefined. After `SR` closes, the current point is also undefined [§4.12].
- So the parser keeps **one** graphics state. The only thing it stacks is the *output target*: which body new objects are appended to.

### 6.6 Instance paths and views

```
InstancePath = List<Step>
Step = Index(i)          // i-th object in a body
     | Copy(ix, iy)      // SR copy; iterate in Y-then-X order
```

- **`flatten()`** yields `(path, leaf, worldTransform, effectivePolarity, effectiveAttrs)` in the exact order the objects go into the stream: SR copies in Y-then-X order, block bodies in order.
- **Editing** works on definitions. To change one instance, first "make unique": copy the definition to a new aperture number and point the instance at the copy.

---

## 7. Attributes

### 7.1 Storage

```
AttrDict  = Map<Name, List<String>>   // field values, Unicode escapes decoded
AttrDictRef = interned, shared reference
```

- Split a value on **unescaped** commas, then decode `\uXXXX` and `\UXXXXXXXX` escapes [§3.4.3]. When writing back, re-escape `%`, `*`, `\` and commas.
- Names beginning with a dot are standard. Keep unknown and user attributes exactly as they are.

### 7.2 The attribute dictionary while parsing [§5.1–5.5]

- There's **one** dictionary, and a name is unique across all domains.
- `TF` adds a file attribute. File attributes are immutable: they can't be redefined or deleted.
- `TA` and `TO` add or overwrite. `TD <name>` deletes one attribute. `TD` with no name deletes **all aperture and object attributes**, never file attributes.
- **Comment attributes**: `G04 #@! TA…`, `G04 #@! TO…` and so on mean exactly the same as the bare commands [§5.1.1]. The parser must recognize them.
- Attribute commands aren't allowed inside a region statement.

### 7.3 When snapshots are taken

| Event | Gets |
|---|---|
| `AD` | aperture attributes → the new aperture |
| closing `AB` | aperture attributes → the block aperture |
| `G36…G37` | aperture attributes → `Region.aperAttrs` (taken **from the dictionary, not the current aperture**) and object attributes → the region |
| `D01` outside a region | object attributes → the Draw/Arc |
| `D03` | object attributes → the Flash/BlockFlash |

### 7.4 Typed accessors for standard attributes

| Domain | Attribute | Parsed form |
|---|---|---|
| File | `.FileFunction` | sum type, see below |
| File | `.FilePolarity` | `Positive \| Negative`: changes how the image is interpreted, not the image itself |
| File | `.Part` | `Single \| Array \| FabricationPanel \| Coupon \| Other(text)` |
| File | `.SameCoordinates` | `ident?` |
| File | `.CreationDate` | ISO 8601 with time zone |
| File | `.GenerationSoftware` | `vendor, application, version` (version mandatory since 2023.03) |
| File | `.ProjectId` | `name, guid, revision` |
| File | `.MD5` | 32 hex digits. Must come just before M02. Computed over the file with CR/LF removed, up to but not including the `.MD5` command |
| Aperture | `.AperFunction` | function + specifiers (e.g. `SMDPad,CuDef`, `ComponentOutline,Courtyard`) |
| Aperture | `.DrillTolerance` | `plus, minus` |
| Aperture | `.FlashText` | `text, B\|C, R\|M?, font?, size?, comment?` |
| Object | `.N` | `List<netName>`. Reserved: `""` = no net, `"N/C"` = single-pad net |
| Object | `.P` | `refdes, number (may be empty), function?` |
| Object | `.C` | `refdes` |
| Object | `.CRot`, `.CHgt` | decimal (`.CHgt` in the file unit) |
| Object | `.CMnt` | `TH \| SMD \| Pressfit \| Other` (map the legacy value `Fiducial` with a warning) |
| Object | `.CMfr .CMPN .CVal .CFtp .CPgN .CPgD .CLbN .CLbD` | text |
| Object | `.CSup` | list of `(supplier, partName)` pairs |

```
FileFunction =
  | Copper     { layer ≥ 1, side: Top|Inr|Bot, type?: Plane|Signal|Mixed|Hatched }
  | Plated     { from, to, kind: PTH|Blind|Buried, label?: Drill|Rout|Mixed }
  | NonPlated  { from, to, kind: NPTH|Blind|Buried, label? }
  | Profile    { plated: bool }
  | Component  { layer ≥ 1, side: Top|Bot }            // X3
  | Mask       { kind: Solder|Carbon|Gold|Heatsink|Peelable|Silver|Tin, side, index? }
  | Legend     { side, index? }
  | Paste | Glue | Depthrout | Pads  { side }
  | Vcut       { side? } | Viafill
  | Drawing    { kind: Drillmap|FabricationDrawing|Vcutmap|AssemblyDrawing(side)|ArrayDrawing|Other(text) }
  | Other      { text }
```

Deprecated `.AperFunction` values (`Drawing`, `CutOut`, `Slot`, `Cavity`) are accepted with a warning [§8.4].

---

## 8. Derived indexes

### 8.1 Attribute index

```
AttrIndex: Map<(name, value), List<InstancePath>>
```

Build it from `flatten()` using **effective** attributes, so aperture-inherited values are included. Index each value of a multi-valued attribute such as `.N` separately.

### 8.2 X3 component index (layers with `FileFunction = Component`)

```
Component {
  refdes
  main:            InstancePath            // flash, AperFunction ComponentMain, carries .C
  characteristics: AttrDict                // .Cxxx, read ONLY from the main flash (ignored elsewhere)
  outlines:        Map<Body|Lead2Lead|Footprint|Courtyard, List<OutlinePath>>
  pins:            Map<PinNumber, List<InstancePath>>   // ComponentPin flashes with .P; may carry .N
  keyPin:          PinNumber?              // the pin flashed with the diamond aperture P,0.36X4X0
  fiducials:       List<InstancePath>      // zero-size C flashes, FiducialPad,Local + .C
}

OutlinePath = consecutive draws/arcs, same .C and outline type, each starting where the
              previous ended, closed, not self-intersecting
```

- Outlines are **draws and arcs**, not regions. They join only when they are **consecutive in the stream**, which is one more reason to keep the order.
- A component can have several outlines and outline types. One pin can be made of several flashes.
- Mandated apertures (C 0.3 mm for main, C 0.1 mm for outlines and non-key pins, a P 0.36 mm diamond for the key pin) are validation checks, not part of the structure [§5.6.10].

### 8.3 Net index (CAD netlist [§6.8])

```
NetIndex: Map<netName, List<(refdes, pin, InstancePath)>>
          + Map<(refdes, pin), List<netName>>
```

- Built from pads that carry both `.P` and `.N`, on copper and component layers.
- Treat each `N/C` as its own unique net. An empty `.N` means "not connected to any net".

---

## 9. Validation (while parsing, with `source` positions)

**File structure**

- MO and FS each appear exactly once, in the header, before the first operation.
- M02 is the last command, with nothing after it, and never inside a block or region.
- An unknown command produces a warning, is skipped, and processing **continues** (mandatory).

**Apertures and macros**

- Number ≥ 10, defined before use, never reassigned.
- A macro is defined before the AD that uses it. Its name is unique and isn't a standard template name. Macro variables aren't redefined.
- Only C apertures may have size zero. A hole fits strictly inside the aperture. Polygon n is 3..12. An outline primitive is closed and has ≤ 5000 vertices.

**Operations**

- The graphics-state values an operation needs are defined [§2.7].
- G75 comes before the first arc. A circular D01 has explicit I and J.
- Draws and arcs use a solid circle aperture (legacy rectangle: warning).
- An arc center isn't on or outside the segment joining start and end (nonsensical center).

**Regions**

- Only D01, D02, G01, G02 and G03 appear inside. There's no D03 and no attribute command.
- Every contour is explicitly closed.
- *Optional, and expensive*: contour validity (simple, or cut-in rules: horizontal or vertical, fully coincident, one direction per contour) and the 1 µm robustness margin [§4.10.3, §4.14].

**Blocks**

- No SR inside AB. No SR inside SR. Balanced open/close.

**Attributes**

- `.MD5` matches, if present.
- `.Cxxx` on anything other than ComponentMain is ignored, with a warning.
- `.P` appears only on pads.

---

## 10. Normalizing legacy input [§8]

| Legacy construct | Normalized to |
|---|---|
| G54, G55 | nothing (no effect) |
| G70 / G71 | unit (if MO is absent) |
| G90 / G91, FS `I` (incremental) | absolute coordinates |
| FS `T` (trailing-zero omission), fewer than 6 decimals | exact rescale to 6 decimals |
| G74 single-quadrant arcs | G75 form: pick the center from the 4 candidates (≤ 90°, correct direction, least deviation). start == end becomes a zero-length **Draw** (G74 meant a 0° arc, not a full circle) |
| Combined `G01X…D01`, modal D01 coordinates, `G1` style | ordinary Draw/Arc objects |
| M00 | M02. M01: ignored |
| IN, LN | comments |
| IP POS / AS, IR, MI, OF, SF at their defaults | ignored. Any other value: warning (IPNEG) or error, as the spec advises |
| Rectangular holes | `Hole.LegacyRect` |
| Macro primitives 2, 22 | `VectorLine`, `CenterLine` |
| Macro primitive 6 (moiré) | `LegacyMoire` |
| `%SRX1Y1I0J0*%` used as a closer or in the header; SR opened inside SR; SR left open at M02 | well-formed `StepRepeat` nodes |

Record each normalization as a diagnostic, so you can tell later that the file used legacy constructs.

---

## 11. Write-back (optional)

- Emit `FSLAX?6Y?6` with 6 decimals, metric where possible, and attribute fields with escapes.
- Emit state changes (LP/LM/LR/LS, Dnn, G01/G02/G03, TA/TO/TD) only where consecutive objects differ.
- Write `.MD5` last, just before M02, computed as §5.6.9 describes.
- Expect a round trip with the same meaning, not the same bytes.

---

## 12. Summary

- **Geometry**: an ordered list of self-contained objects. Coordinates are exact integers. Parameters are doubles.
- **Definitions**: one global aperture table (standard, macro, block) and macro templates kept as syntax trees.
- **Groups**: block-flash and SR nodes over shared bodies stored in file coordinates. Polarity XOR and composed transforms are worked out along instance paths. SR copies run Y-then-X.
- **Attributes**: snapshots taken at well-defined moments. Effective set = aperture (or region) attributes ∪ object attributes.
- **Indexes**: attributes, X3 components (main, outlines as chains of consecutive draws, pins, fiducials) and nets, all rebuilt on demand.

---

## Appendix: changes from the previous version of this document

1. **No graphics-state stack around `AB`.** The state carries over. Only the current point becomes undefined (§6.5).
2. **Block origin is the file's (0,0).** Bodies are stored as parsed (§6.1).
3. **Block flash transforms affect regions inside the block** (§6.2).
4. **SR copy order is Y first, then X.** SR distances are decimals, not coordinate data (§3, §6.3).
5. **Regions own their aperture attributes**, taken from the dictionary (§5, §7.3).
6. **Draws and arcs use only a solid circle.** Zero-size objects are kept (§5).
7. **Numbers**: int64 for coordinates (10⁻⁶ unit, 0.1 nm for a job-wide base), doubles for parameters (§3).
8. **X3 outlines are chains of consecutive draws and arcs** (not regions). Key pin, fiducials and `.Cxxx`-only-on-main added (§8.2).
9. **Comment attributes** (`G04 #@!`), escape decoding, and the `TD` scope (§7).
10. **Legacy normalization** spelled out, including the G74 zero-length arc case (§10).
