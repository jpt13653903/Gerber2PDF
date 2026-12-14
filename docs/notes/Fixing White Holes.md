# Claude.ai Ideas on Properly Handling Clear Polarity

A soft mask is the right tool here. I've read how src/components/Engine.cpp renders
polarity at the moment, and the change fits the existing structure well.

How it works now

- Each layer is a Form XObject (G1, G2, …). Its dark levels have no colour of
  their own, so they use the layer colour that is set just before the Do.
- A clear level sets the light colour and paints over the dark ones
  (Engine.cpp:351). light defaults to opaque white.
- The layer's alpha is then applied to the whole form. The forms are already
  transparency groups (Form.cpp:28), so overlapping shapes don't double up in
  opacity.

The result is that a clear region becomes a white patch, and that patch covers
any layers drawn underneath it.

The idea: turn polarity into a mask

A luminosity soft mask controls where paint is allowed through: white lets it
through, black blocks it, and greys partially block it. That matches Gerber's
polarity rules exactly:

- Render the layer's levels into a mask, in Gerber order, with dark = white (1)
  and clear = black (0), on a black backdrop.
- Later drawing overwrites earlier drawing, so each clear level removes earlier
  dark shapes and later dark shapes cover it again. This reproduces Gerber's
  sequential behaviour without any geometric boolean operations.
- To paint the layer, fill one rectangle the size of the layer's bounding box
  with the layer colour, using that soft mask.

In the PDF it looks like this:

```
% Mask group: the existing layer form, painted in grey
5 0 obj  << /Type /XObject /Subtype /Form /BBox [...]
            /Group << /S /Transparency /CS /DeviceGray >>
            /Resources << /XObject << /G1 4 0 R >> >> >>
stream
  1 g 1 G        % dark = white
  /G1 Do         % clear levels inside G1 set 0 g / 0 G = black
endstream

% Graphics state for painting the layer
6 0 obj  << /Type /ExtGState
            /SMask << /Type /Mask /S /Luminosity /G 5 0 R /BC [0] >>
            /ca 0.78 /CA 0.78 >>        % layer alpha, if not 1

% Page content
q
  -1 0 0 1 0 0 cm        % mirror (if needed) BEFORE gs
  /SM1 gs
  0.75 0.75 0 rg
  x y w h re f           % the layer bounding box
Q
```

Changes to the code

1. Clear levels paint 0 g / 0 G (black in DeviceGray) instead of the light
   colour. Black has zero luminosity in any colour space, so this also works
   for CMYK documents.
2. Dark levels have to set 1 g / 1 G themselves. At the moment they use the
   colour set outside the form, but a soft-mask group is rendered from the
   default graphics state, where the fill colour is black. Without this, the
   dark areas would be masked out too. The small wrapper form above sets white
   and then calls the existing G1 unchanged.
3. Each layer gets a new ExtGState holding /SMask, plus ca/CA when alpha is
   below 1. This replaces the OpaqueStack used to apply alpha to the layer. The
   existing Opaque class could be extended for it, or a sibling class added.
4. The page draws a filled rectangle under that ExtGState instead of /G1 Do.
5. Negative files (layer->negative) at present paint a huge dark rectangle,
   ±1e6 (Engine.cpp:861). With the mask, the mask group starts with a white
   rectangle over the image area and the colours inside are swapped. Keep that
   rectangle to the image or page extent rather than 1e6: everything outside it
   is masked out anyway, and a huge rectangle makes the mask more expensive to
   render.
6. Only use the mask when a layer actually contains clear levels. Most layers
   have none, and they can be drawn as they are today. That keeps file size and
   rendering cost the same for those layers.

Pitfalls

- Coordinate system. The mask is placed using the transform in effect when gs
  runs, not when the fill happens. Any mirroring or translation has to be
  applied before /SM1 gs, or the mask and the fill won't line up.
- The mask group's BBox. Outside the BBox the mask uses the backdrop (/BC [0]),
  which is transparent, so the bounding box has to include stroke widths. The
  current code already sets it from the level extents.
- Reuse. When the same file appears on several pages (the reusing flag), the
  mask group and the ExtGState can be shared, and each page's resources just
  refer to them.
- Step and repeat. Those levels are already nested forms, so they just go
  inside the mask group unchanged.
- PDF version. Soft masks need PDF 1.4 or later. I couldn't find a %PDF- header
  string in src/, so check which version the writer emits.

Costs

- Rendering speed. The viewer has to rasterise the mask whenever it redraws at
  a new zoom level. That's fine for normal boards, but pdf.js and Chrome can be
  slow on large copper pours with thousands of clear shapes.
- Printing. Print paths that don't support transparency (older PostScript
  drivers, some RIPs) flatten the page, which may rasterise parts of it.
  Fabrication drawings are sometimes printed, so I'd make this a setting, e.g.
  clear: transparent | background in the YAML, with transparent as the default.
- Edge quality. Mask edges are anti-aliased at device resolution, so they look
  as clean as ordinary vector edges on screen.

Alternatives I'd reject

- Clipping paths with even-odd. A clip can only intersect, so subtracting means
  building inverse paths. That falls apart once clear shapes overlap, once dark
  shapes come back after a clear level, or with stroked draws, which would need
  converting to outlines.
- Knockout groups (/K true). These only stop shapes within a group from
  blending with each other. A clear object would still paint something rather
  than leave a hole.
- Real geometric boolean operations (e.g. the Clipper library). This gives
  exact vector output that prints well everywhere. But arcs would have to be
  broken into line segments and polygons subtracted level by level, which is a
  lot of work. It could be added later as an optional high-quality mode.

>>>
I'm planning a rewrite, so don't take the existing code too seriously.
My plan is to buffer layers as XObjects, which can then be rendered later, with whatever colour.
It should properly nest.  Apertures, Groups and normal features should all be nested XObject calls.
The idea is to render everything onto the soft mask, and then the page contents calls the mask, then renders the correct coloured rectange over it.

Will that work?
>>>

Yes, the plan works. A layer becomes a grey "mask program" that doesn't depend
on colour. The page then sets the mask and fills a rectangle in whatever colour
and alpha it wants, so the same buffered layer can be reused anywhere. But
there are three places where "clear = paint black" on the mask is wrong, and
the design needs to handle them from the start.

The basic structure

```
Layer form  (/Group << /S /Transparency /CS /DeviceGray >>, used as /SMask /G)
  1 g 1 G                     % dark
  /F1 Do  /F2 Do …            % features: flashes = cm + /Dnn Do, draws, regions
  0 g 0 G                     % LPC: clear = opaque black, which overwrites
  /F7 Do …
  1 g 1 G                     % LPD
  /B12 Do                     % block / SR group, nested
```

- Nested forms inherit the caller's colour, transform and line width. So a form
  for an aperture, a feature or a group should never set a colour unless it has
  to. It then simply draws in whatever polarity is current.
- LM, LR and LS (mirror, rotate, scale) become a cm before Do, applied around
  the flash point. Mirroring comes before rotation, as the spec requires.
  Regions ignore LM, LR and LS but still follow LP.
- Only the top-level mask form gets a /Group. At the moment Form.cpp adds
  /Group /Transparency to every form. Many viewers render each group to an
  off-screen buffer, so thousands of grouped aperture flashes become very slow.
  Inner forms should be plain XObjects.
- The ExtGState holds only /SMask, and alpha goes in a second gs. ExtGState
  entries add up, so /M1 gs /A78 gs works. That gives one mask ExtGState per
  layer and one shared ExtGState per alpha value, and lets you reuse a layer
  with any colour and alpha.
- Never set ca below 1 inside the mask. The mask has to stay fully opaque, and
  a lower alpha there would produce partial holes.
- Mirroring or offsetting a whole page goes in a cm before the mask's gs. The
  mask's coordinates are fixed by the transform in effect when gs runs.

Problem 1: holes in apertures don't clear the plane

This is the one that would break things. A standard aperture's hole
(%ADD10C,1.0X0.4*%) and a macro primitive with exposure off (exposure 0) both
make holes in the aperture only. Objects underneath must still show through.
Painting those holes black on the mask would erase copper that's already there.

So each aperture form has to be one shape with real holes, never "dark, then
paint black over it":

- Standard apertures with holes become a single path containing the outer shape
  and the hole, filled with even-odd (f*). That's easy.
- Macro apertures with exposure-off primitives need more thought. There are
  three options: a. Polygon boolean operations, done once per aperture
  definition (e.g. Clipper2): flatten the arcs to a tight tolerance, subtract,
  and output one path. Apertures are defined once and flashed many times, so
  the cost is negligible. The result is plain vector output and prints
  everywhere. This is my recommendation. b. A knockout group (/Group << /S
  /Transparency /I true /K true >>), drawing the exposure-off primitives with
  ca 0. This is cheap and stays vector, but support is patchy: pdf.js and some
  print pipelines ignore knockout groups. c. A soft mask inside the aperture
  form. This is correct everywhere, but the viewer has to rasterise a mask for
  every flash. Copper pours with thermal reliefs, which are exactly the macros
  that use exposure off, would become very slow.

Problem 2: flashing a block with clear polarity inverts it

Spec §4.11: when a block aperture (AB) is flashed under LPC, every object in it
toggles polarity, through every level of nesting. A block containing only dark
objects is fine, because it inherits 0 g from the caller. But a block with
mixed polarity has to set colours itself, and inheritance can't express "the
opposite of my caller".

The fix is to create up to two versions of each block form, normal and
inverted, on demand:

- The inverted version swaps 1 g and 0 g.
- It calls the inverted versions of its child blocks.
- Blocks with a single polarity need no inverted version.

The worst case doubles the size of block forms, and usually nothing is doubled.

Problem 3: step-and-repeat order matters

When repeated SR blocks with mixed polarity overlap, the image depends on the
step order, and the spec says step all of Y first, then X (§4.12). The current
code loops over X in the inner loop, which is the wrong way round. Make sure
the rewrite emits the Do calls with Y in the inner loop.

Smaller points

- Hairline seams. Where a clear edge lands exactly on a dark edge,
  anti-aliasing can leave a faint grey line in the mask. Normal vector
  rendering has the same issue, so it's not new, but it's more visible when a
  clear object outlines a dark one.
- Negative image polarity (IPNEG, deprecated). Start the mask with a white
  rectangle covering the image extent, then use the inverted version of the
  top-level content. This is the same mechanism as problem 2, so it comes
  almost for free.
- Cost. Each layer's mask is rasterised once per redraw, at roughly the cost of
  drawing the layer twice. That's fine for normal boards. Printing on pipelines
  that can't handle transparency will flatten the page, so a fallback mode
  (clear areas painted in the background colour, as today) is still worth
  keeping as an option.
- Attributes and bookmarks are separate. Component and net bounding boxes still
  have to be collected while parsing. The XObject structure doesn't provide
  them, but it doesn't get in the way either.

In short, everything works as nested Do calls if you follow three rules:
aperture holes are part of the aperture's own geometry, never black paint on
the mask; blocks with mixed polarity get an inverted version; and
step-and-repeat steps through Y before X.

