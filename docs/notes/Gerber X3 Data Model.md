# Gerber X3 In-Memory Data Model

A language-neutral scheme for reading Gerber X3 files into a local data structure for manipulation.

> **Version note:** This design follows the X2/X3 model of the Gerber Layer Format Specification (2023–2024 revisions). Check it against Revision 2026.05 for any new commands or standard attributes. Unknown attributes are kept as they are (see §7), so they'll survive even if the model hasn't caught up.

---

## 1. Guiding principles

1. **Resolve the state machine while parsing.** Gerber is a stream of commands that change state. The model stores *graphics objects* with their state already applied, not the commands.
2. **Order is semantic.** Clear polarity erases what came before it, so objects live in ordered lists, never in sets.
3. **Share definitions and reference instances.** Apertures, macros and blocks are defined once and pointed to.
4. **Keep one source of truth.** Component views, net groupings and similar are *derived indexes* that can be rebuilt at any time.
5. **Use exact coordinates.** Store integers in a fixed base unit and convert only at output.

---

## 2. Top-level structure

```
GerberJob                         // optional: the set of files for one board
  layers:  Map<FileFunction, GerberImage>
  jobFile: GerberJobFile?         // .gbrjob, if supplied

GerberImage                       // one Gerber file
  fileAttributes: AttrDict        // TF: .FileFunction, .FilePolarity, .Part, .GenerationSoftware, …
  unit, coordFormat               // kept for diagnostics and write-back
  apertures: Map<DCode, Aperture> // includes block apertures
  macros:    Map<Name, MacroTemplate>
  objects:   List<GraphicsObject> // top-level body; ORDER IS SEMANTIC
  comments:  List<(position, text)>  // optional, for write-back

  // derived (lazy, discard after any change to the structure)
  bbox
  attrIndex
  componentIndex
```

---

## 3. Coordinates

- Store coordinates as **int64 in a fixed base unit** (e.g. nanometres).
- Convert from the file's `FS`/`MO` (format and unit) while parsing. The source format is already exact decimal, and floats cause drift in arc endpoints and contour closure checks.
- Keep the original `coordFormat` and `unit` for error messages and for writing Gerber back out.

---

## 4. Graphics objects

```
GraphicsObject =
  // leaves
  | Draw       { start, end, aperture: ApertureRef }
  | Arc        { start, end, center, dir: CW | CCW, aperture: ApertureRef }
  | Flash      { at, aperture: ApertureRef }
  | Region     { contours: List<Contour> }
  // structural groups (see §6)
  | BlockFlash { block: BlockRef, at }
  | StepRepeat { nx, ny, dx, dy, body: List<GraphicsObject> }

Contour = { start: Point, segments: List<LineSeg | ArcSeg> }

Common fields on every object:
  polarity:  Dark | Clear            // LP in force when the object was created
  transform: { mirror: None|X|Y|XY,  // LM
               rotation,             // LR
               scale }               // LS
  attrs:     AttrDictRef             // snapshot of TO object attributes
  source:    { line, col }           // for diagnostics
```

Notes:

- State that changes rarely (polarity, transform, attributes) should be **shared by reference** or interned, so large files don't hold a million copies.
- **Normalize legacy constructs while parsing**: G74 single-quadrant arcs, `IP`/`MI`/`SF`/`OF`/`IN`, G70/G71, G54. The model holds only modern semantics.

---

## 5. Apertures and macros

```
Aperture =
  | Circle    { d, hole? }
  | Rect      { w, h, hole? }
  | Obround   { w, h, hole? }
  | Polygon   { od, vertices, rotation, hole? }
  | MacroInst { macro: MacroTemplate, params: List<Decimal>,
                resolved: List<Primitive> }        // evaluated once at AD
  | Block     (BlockDef, see §6)

Every aperture also has:
  attrs: AttrDictRef               // TA aperture attributes (e.g. .AperFunction) at definition time

MacroTemplate {
  name
  body: List<MacroStatement>       // primitives + variable definitions, as expression ASTs
}

Primitive { kind, exposure: On | Off, params: List<Decimal>, rotation }
```

- Keep the macro *template* as an expression syntax tree, so you have the original form.
- Evaluate the template once per `AD` instantiation and cache the `resolved` primitives.
- Exposure-off primitives act as local clears inside the aperture.

---

## 6. Structural groups: blocks (`AB`) and step-and-repeat (`SR`)

### 6.1 Representation

```
BlockDef {                        // stored in the aperture table under its D-code
  dcode
  body:  List<GraphicsObject>     // block-local coordinates; origin = flash point
  attrs: AttrDictRef              // TA attributes in force at AB
}

BlockFlash { block: BlockRef, at, polarity, transform, attrs }

StepRepeat { nx, ny, dx, dy, body: List<GraphicsObject> }
```

### 6.2 Rules

- **Definitions are shared and immutable. Instances only point to them.** Don't expand blocks or SR while parsing.
- **Block definitions form a DAG.** Blocks can nest, and a D-code has to be defined before it's used, so there are no cycles. Validate this while parsing.
- **Block bodies are in local coordinates.** Each instance carries its own placement point, polarity and transform. Don't bake them into the body.
- **Polarity is relative inside a block.** Flashing a block with clear polarity flips the polarity of every object in it. A leaf's effective polarity is the XOR down its instance path. Store the polarity each object had where it was defined.
- **Transforms compose down the path.** A leaf's world transform = outer instance transform ∘ … ∘ inner instance transform ∘ the leaf's own transform. Write this once in a shared utility.
- **SR is a node, not a list of copies.** SR blocks can't nest, though a body can contain block flashes. Keep `nx/ny/dx/dy` so the panel structure stays visible.
- **Parse with a state stack.** On `AB` open, push a new body to collect into. The aperture table stays global. Follow the spec's exact rules for which graphics state (current point, polarity, transforms) carries over the `AB` and `AB`-close boundaries.

### 6.3 Instance paths

"An object" can mean a definition or one placed copy of it. Name placed copies by path:

```
InstancePath = List<Step>
Step = Index(i)          // i-th object in a body
     | Copy(ix, iy)      // which SR copy
```

### 6.4 Views

- **`flatten()`**: walks the tree and yields
  `(path, leaf, worldTransform, effectivePolarity, effectiveAttrs)`.
  Most read-only code (bounding boxes, queries, export) only needs this.
- **Editing** works on definitions. To change a single instance, run an explicit **"make unique"** step: copy the definition into a new block, re-point the instance at the copy, then edit the copy. An edit to one instance must never quietly change every flash of the block.

### 6.5 Attributes across group boundaries

Attributes come in at two levels. Keep them separate:

1. object attributes on each object inside the body (snapshotted at definition time)
2. object attributes on the `BlockFlash` itself, plus the block's own TA aperture attributes

Work out a leaf's effective attributes by walking its path, using a documented rule for which level wins when the same key appears in both. Some tools put a component's `.C` on the flash and pin data inside the block, so both levels matter.

---

## 7. Attributes

```
AttrDict: Map<String, List<String>>    // key -> field values
```

- Provide typed accessors for the standard attributes (`.FileFunction`, `.AperFunction`, `.N`, `.P`, `.C`, `.CRot`, …).
- Keep unknown and user-defined attributes exactly as they are.
- Intern dictionaries and share them by reference. They change rarely compared with how many objects there are.

| Kind | Command | Attached to |
|---|---|---|
| File attributes | `TF` | `GerberImage.fileAttributes` |
| Aperture attributes | `TA` | each `Aperture` / `BlockDef`, snapshot at definition |
| Object attributes | `TO` | each `GraphicsObject`, snapshot at creation |
| Delete | `TD` | changes the *current* attribute state while parsing; affects only later snapshots |

---

## 8. Logical groups: derived indexes

Attribute-based groupings (nets, components, pins, aperture functions) don't change the geometry, so they aren't stored in the core model.

```
AttrIndex: Map<(key, value), List<InstancePath>>
  e.g. (".N", "GND")              -> [...]
       (".C", "U7")               -> [...]
       (".AperFunction", "ViaPad") -> [...]
```

- Build from the **flattened view**, so objects inside blocks and SR copies are included. Optionally also index definitions ("which block definitions contain a GND pad").
- **Attributes with several values**: `.N` can list more than one net, so index each value separately.
- Lazy, and discarded after any change to the structure.

### 8.1 X3 component index

In X3, components appear on layers with `.FileFunction` = `Component,L1,Top` / `Component,Lx,Bot`, as ordinary objects carrying attributes:

| Role | How it appears |
|---|---|
| Reference point | Flash with `.C`, plus `.CRot`, `.CMfr`, `.CMPN`, `.CVal`, `.CMnt`, `.CFtp`, `.CPgN`, `.CPgD`, `.CHgt`, `.CLbN`, `.CLbD`, `.CSup` |
| Pins | Flashes with `.P` (refdes, pin number, optional function) |
| Outlines | Draws and regions whose aperture has `.AperFunction` = `ComponentOutline,Body` / `Lead2Lead` / `Footprint` / `Courtyard` |

```
ComponentIndex: Map<RefDes, {
  reference: InstancePath,
  attrs:     AttrDict,
  pins:      Map<PinNumber, InstancePath>,
  outlines:  List<InstancePath>
}>
```

This index points into the object tree. It is never a second copy of the data, so edits to the objects show up when the index is rebuilt.

---

## 9. Validation and diagnostics

Validate while parsing, and report errors with `source` positions:

- D-codes used before they're defined, or defined twice
- unclosed region contours; G36/G37 nesting errors
- apertures that aren't allowed for draws and arcs
- illegal nesting (SR inside SR), unbalanced `AB`
- coordinates outside the declared format
- graphics state that leaks across `AB` boundaries in ways the spec doesn't allow

---

## 10. Write-back (optional)

If Gerber may be written back out:

- keep `coordFormat`, `unit` and comments
- serialize from the resolved model by emitting state changes only where consecutive objects differ
- don't expect a byte-for-byte round trip, only one with the same meaning

---

## 11. Summary

- **Geometry**: ordered lists of self-contained objects, with exact integer coordinates.
- **Definitions**: apertures, macros and blocks are shared and immutable.
- **Structural groups**: a tree with SR and block-flash nodes, addressed by instance paths.
- **Effective state**: polarity, transform and attributes are computed by walking the path, never stored on the leaf.
- **Logical groups**: attribute and component indexes over flattened paths, rebuilt on demand.
