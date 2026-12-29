"""Validate static teaching SVGs and inventory weekly Mermaid blocks."""
from pathlib import Path
import re
import sys
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parents[1]
DOCS = ROOT / "docs"
IMAGES = DOCS / "assets/images"
NS = "{http://www.w3.org/2000/svg}"
ALLOWED = {"svg", "title", "desc", "defs", "marker", "path", "rect",
           "g", "text", "circle", "line", "polyline", "polygon", "ellipse", "tspan"}
errors = []

def check_svg(path):
    raw = path.read_text(encoding="utf-8")
    if re.search(r"<!DOCTYPE|<!ENTITY|<\\?xml-stylesheet", raw, re.I):
        raise ValueError("DTD, entity or stylesheet declaration")
    root = ET.fromstring(raw)
    if root.tag != NS + "svg":
        raise ValueError("invalid SVG root")
    bounds = [float(x) for x in root.attrib.get("viewBox", "").split()]
    import math
    if len(bounds) != 4 or not all(map(math.isfinite, bounds)) or min(bounds[2:]) <= 0:
        raise ValueError("invalid viewBox")
    ids, refs = set(), []
    for element in root.iter():
        if element.tag not in {NS + tag for tag in ALLOWED}:
            raise ValueError(f"disallowed element: {element.tag}")
        ident = element.get("id")
        if ident:
            if ident in ids:
                raise ValueError(f"duplicate id: {ident}")
            ids.add(ident)
        for key, value in element.attrib.items():
            local = key.rsplit("}", 1)[-1].lower()
            if local.startswith("on") or local in {"href", "style", "src", "base"}:
                raise ValueError(f"disallowed attribute: {key}")
            if "url(" in value.lower():
                match = re.fullmatch(r"url\(#([\w.-]+)\)", value)
                if not match:
                    raise ValueError("nonlocal URL")
                refs.append(match.group(1))
    for tag in ("title", "desc"):
        element = root.find(NS + tag)
        if element is None or not (element.text or "").strip():
            raise ValueError(f"missing {tag}")
    if root.get("role") != "img" or not root.get("aria-labelledby"):
        raise ValueError("missing accessible image labeling")
    refs.extend(root.get("aria-labelledby").split())
    if set(refs) - ids:
        raise ValueError(f"unresolved references: {set(refs) - ids}")

svgs = sorted(IMAGES.rglob("*.svg"))
for path in svgs:
    try:
        check_svg(path)
    except (ValueError, ET.ParseError, OSError) as exc:
        errors.append(f"{path.relative_to(ROOT)}: {exc}")

mermaid_count = 0
used = set()
for semester in ("aed-i", "aed-ii"):
    for week in range(1, 16):
        for category in ("aulas", "notas-de-aula"):
            path = DOCS / semester / category / f"semana-{week:02}.md"
            try:
                content = path.read_text(encoding="utf-8")
                links = re.findall(r"!\[[^\]]*\]\(([^\s)]+\.svg)\)", content)
                if len(links) != 1:
                    raise ValueError("expected one SVG illustration")
                target = (path.parent / links[0]).resolve()
                if not target.is_relative_to(IMAGES) or not target.is_file():
                    raise ValueError(f"invalid SVG link: {links[0]}")
                used.add(target)
                if category == "aulas":
                    blocks = re.findall(r"^\x60\x60\x60mermaid\s*\n(.*?)^\x60\x60\x60\s*$", content, re.M | re.S)
                    if len(blocks) != 1 or not re.match(r"flowchart\s+(TD|LR|TB|RL|BT)\b", blocks[0]):
                        raise ValueError("expected one flowchart Mermaid block")
                    mermaid_count += 1
            except (ValueError, OSError) as exc:
                errors.append(f"{path.relative_to(ROOT)}: {exc}")
if len(svgs) != 30 or mermaid_count != 30 or used != set(svgs):
    errors.append("expected 30 SVGs, all referenced, and 30 weekly Mermaid blocks")
for error in errors:
    print(error, file=sys.stderr)
print(f"{len(svgs)} SVGs; {mermaid_count} Mermaid blocks inventoried; {len(errors)} errors")
sys.exit(bool(errors))
