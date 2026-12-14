# Claude.ai Ideas on Bookmark Structure

## Where things stand

- Gerber::Attribute() (src/components/Gerber.cpp:1459) reads up to the * and throws the attribute away. TF, TA, TO and TD are all ignored, so none of this works until attributes are parsed and tracked.
- Bookmarks are a flat list with one entry per layer, each set to /Fit on its page (src/components/Engine.cpp:793). The good news is that OutlineItems already supports dest_fit_r, colour, bold and italic, so most of the PDF side is already there.
- The KiCad X3 sample (li-ion_charger) shows what real data looks like:
    - .C, .CVal, .CFtp, .CMnt and .CRot on ComponentMain flashes.
    - .P,P1,1,P1 on pins.
    - Net names that follow the schematic sheet hierarchy, such as /controle/XTAL and Net-(U120-CLP).

Proposed bookmark tree

```
li-ion_charger  (rev 04)                 ← from .ProjectId
├─ Pages
│  ├─ Top Assembly                       → /Fit page
│  │   ├─ Copper L1 Top                  ← title from .FileFunction if no name was given
│  │   └─ Legend Top
│  └─ Bottom …
├─ Components (87)
│  ├─ Top (61)
│  │  ├─ Capacitors — C (23)             ← grouped by refdes prefix
│  │  │  ├─ C1   100nF · 0402 · SMD      → FitR on the component
│  │  │  │   ├─ 1 · GND                  → FitR on the pin
│  │  │  │   └─ 2 · VDD
│  │  │  └─ C10 …                        ← natural sort (C2 before C10)
│  │  └─ U — ICs …
│  └─ Bottom (26)                        ← could use a different colour or italics
├─ Nets (142)
│  ├─ GND  (45 pins)                     → FitR on the net's extent
│  │   ├─ U120.12 · GND                  → FitR on that pad
│  ├─ /controle/                         ← split on '/' to follow the sheet hierarchy
│  │   ├─ XTAL
│  │   └─ EXTAL
│  └─ Unnamed — Net-(…)                  ← auto-named nets in their own group
├─ Special features                      ← from .AperFunction
│  ├─ Fiducials · Test points · Mounting holes (MechanicalDrill)
│  └─ Drill tools: ⌀0.30 (412) · ⌀1.00 (8) …
└─ (all closed by default: negative /Count)
```

## Design questions

1. Which page should a component bookmark open? U1 may appear on the Top page, the silk page and the copper page. Three options:
    - (a) Use the first page it appears on.
    - (b) Add a child per page under each component: "U1 → on Top, on Top Silk".
    - (c) Let the YAML choose, e.g. components: { page: Top }.

I'd go with (c), falling back to (a), so the default needs no setup. Option (b) clutters a tree that's already large.

2. Where component data comes from, in order of quality:
    - X3 component layers (ComponentMain, ComponentOutline Courtyard/Body, and .Cxxx).
    - Otherwise, the bounding box of the .P pads on copper.
    - Otherwise, .C on legend objects.
    - With no attributes at all (legacy files), keep today's per-layer bookmarks.

This way older X2 copper data still gets component bookmarks.

3. Zoom rectangle. Use the courtyard if there is one, otherwise the pads. Pad
   it (for example 1.5× and at least 5 mm) so that an 0201 doesn't open at
   6400%. FitR works in page space, so it handles mirrored pages without
   special cases.

