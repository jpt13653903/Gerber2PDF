"""Minimal attribute tracker: derives which graphics objects carry .FlashText.
Writes expected.json (the oracle for the test suite)."""
import json, os, re, sys

D = sys.argv[1]


def statements(text):
    i, n = 0, len(text)
    while i < n:
        ch = text[i]
        if ch.isspace():
            i += 1
            continue
        if ch == "%":
            j = text.index("%", i + 1)
            for s in text[i + 1:j].split("*"):
                if s.strip():
                    yield ("ext", s.strip())
            i = j + 1
        else:
            j = text.index("*", i)
            yield ("word", text[i:j].strip())
            i = j + 1


def flashtext(attrs):
    v = attrs.get(".FlashText")
    if v is None:
        return None
    keys = ["text", "type", "readability", "font", "size", "comment"]
    return {k: (v[i] if i < len(v) and v[i] != "" else None) for i, k in enumerate(keys)}


def run(path):
    dct, aper, objs = {}, {}, []
    cur = None
    in_region = False
    region_attrs = None
    block_depth = 0
    sr = (1, 1)
    x = y = 0
    polarity = "dark"
    contour_open = False
    for kind, s in statements(open(path).read()):
        if kind == "ext":
            if s.startswith("TA"):
                parts = s[2:].split(",")
                dct[parts[0]] = parts[1:]
            elif s.startswith("TD"):
                name = s[2:]
                if name:
                    dct.pop(name, None)
                else:
                    dct.clear()
            elif s.startswith("AD"):
                m = re.match(r"ADD(\d+)", s)
                aper[int(m.group(1))] = dict(dct)
            elif s.startswith("AB"):
                if s == "AB":
                    block_depth -= 1
                else:
                    aper[int(s[3:])] = dict(dct)
                    block_depth += 1
            elif s.startswith("SR"):
                m = re.match(r"SRX(\d+)Y(\d+)", s)
                sr = (int(m.group(1)), int(m.group(2))) if m else (1, 1)
            elif s.startswith("LP"):
                polarity = "clear" if s == "LPC" else "dark"
            continue
        if s.startswith("G04") or s in ("M02", "G01"):
            continue
        if s == "G36":
            in_region, region_attrs = True, dict(dct)
            continue
        if s == "G37":
            in_region = False
            continue
        m = re.fullmatch(r"D(\d+)", s)
        if m and int(m.group(1)) >= 10:
            cur = int(m.group(1))
            continue
        m = re.fullmatch(r"(?:X(-?\d+))?(?:Y(-?\d+))?D0([123])", s)
        if not m:
            raise ValueError(f"{path}: unhandled statement {s!r}")
        nx = int(m.group(1)) if m.group(1) else x
        ny = int(m.group(2)) if m.group(2) else y
        op = m.group(3)
        rec = None
        if in_region:
            if op == "2":
                contour_open = False
            elif op == "1" and not contour_open:
                contour_open = True
                rec = {"object": "region", "attrs": region_attrs}
        elif op == "3":
            rec = {"object": "flash", "aperture": f"D{cur}", "attrs": aper[cur]}
        elif op == "1":
            rec = {"object": "draw", "aperture": f"D{cur}", "attrs": aper[cur]}
        x, y = nx, ny
        if rec and block_depth == 0:
            out = {"object": rec["object"], "polarity": polarity}
            if "aperture" in rec:
                out["aperture"] = rec["aperture"]
            if rec["object"] != "region":
                out["at_mm"] = [x / 1e6, y / 1e6]
            out["FlashText"] = flashtext(rec["attrs"])
            other = {k: v for k, v in rec["attrs"].items() if k != ".FlashText"}
            if other:
                out["other_aperture_attributes"] = other
            for _ in range(sr[0] * sr[1]):
                objs.append(out)
    if block_depth or in_region:
        raise ValueError(f"{path}: unterminated block or region")
    return objs


result = {}
for name in sorted(os.listdir(D)):
    if name.endswith(".gbr"):
        result[name] = run(os.path.join(D, name))
with open(os.path.join(D, "expected.json"), "w") as f:
    json.dump(result, f, indent=1)
for name, objs in result.items():
    tags = [o["FlashText"]["text"] if o["FlashText"] else "-" for o in objs]
    print(f"{name:45s} {len(objs):2d} objs  {tags}")
