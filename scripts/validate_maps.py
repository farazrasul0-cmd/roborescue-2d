"""Structural checks only. CTest plays the routes."""
from pathlib import Path
import sys

MAPS = Path(__file__).resolve().parents[1] / "assets" / "maps"
LEVELS = {"level1_laboratory.txt": 2, "level2_factory.txt": 3, "level3_control.txt": 4}


def validate(path, required):
    rows = path.read_text(encoding="utf-8").splitlines()
    if not rows or not rows[0] or any(len(row) != len(rows[0]) for row in rows):
        raise ValueError("empty or uneven rows")
    width = len(rows[0])
    points = {key: [] for key in "PRXMEH!ZBOLVWTDASU|G"}
    for y, row in enumerate(rows):
        for x, key in enumerate(row):
            if key in points:
                points[key].append((x, y))
            elif key not in ".#":
                raise ValueError(f"unknown {key!r} at {x},{y}")
    for key, n in (("P", 1), ("X", 1), ("R", required)):
        if len(points[key]) != n:
            raise ValueError(f"expected {n} {key}, found {len(points[key])}")
    if not any(points[k] for k in "MDAU"):
        raise ValueError("no patrol")
    for key in "BOLS|G":
        if len(points[key]) > 1:
            raise ValueError(f"duplicate {key}")
    for key in "PRXMEHZBODAUTS|G":
        for x, y in points[key]:
            if y+1 >= len(rows) or rows[y+1][x] != "#":
                raise ValueError(f"unsupported {key} at {x},{y}")
            if key in "PRXEHT":
                # Either adjacent column can accommodate the second half of a player.
                starts = [x] if key == "P" else [x-1, x]
                if y < 2 or not any(0 <= start < width-1 and
                                   all("#" not in row[start:start+2] for row in rows[y-2:y+1])
                                   for start in starts):
                    raise ValueError(f"insufficient clearance at {key} {x},{y}")
    for key, span, height in (("Z", 1, 3), ("B", 1, 3), ("D", 1, 5), ("U", 1, 2), ("A", 1, 2), ("S", 1, 3), ("|", 1, 4), ("W", 3, 9), ("V", 3, 8), ("L", 5, 1), ("O", 3, 1)):
        for x, y in points[key]:
            if x+span > width or y+1 < height or any(
                    "#" in row[x:x+span] for row in rows[y+1-height:y+1]):
                raise ValueError(f"blocked {key} sweep at {x},{y}")
    counts = {"level1_laboratory.txt": (0,0,0), "level2_factory.txt": (1,1,0),
              "level3_control.txt": (2,2,1)}
    if tuple(len(points[k]) for k in "VTG") != counts[path.name]:
        raise ValueError("incorrect lifts, terminals or core")
    if len(points["W"]) != (2 if points["T"] else 0):
        raise ValueError("missing return lift")
    for x,y in points["W"]:
        landing=x-1 if x+3==width else x+3
        if not 0<=landing<width or rows[y-5][landing]!="#" or rows[y-6][landing]=="#" or y+1>=len(rows) or rows[y+1][x:x+3]!="###":
            raise ValueError("invalid return lift landing")
    for x,y in points["V"]:
        if x+3>=width or rows[y-4][x+3]=="#" or rows[y-3][x+3]!="#" or any(
                rows[y+1][col]!="#" for col in range(x,x+3)):
            raise ValueError("lift must meet lower floor and upper landing")
    if points["T"]:
        roof=points["X"][0][1]
        for row in (roof,roof+6):
            if rows[row].count("!") < 2 or "Z" not in rows[row]:
                raise ValueError("missing upper-deck obstacles")
        if not points["|"] or not points["B"] or max(x for x,y in points["T"])>=points["|"][0][0]:
            raise ValueError("missing gate or unreachable control")
    for x,y in points["D"]:
        if x<2 or x+2>=width or any("#" in row[x-2:x+3] for row in rows[y-4:y+1]):
            raise ValueError("blocked flight corridor")
    print(f"{path.name} {width}x{len(rows)}", *(f"{k}={v}" for k, v in points.items() if v))


if __name__ == "__main__":
    for filename, count in LEVELS.items():
        try:
            validate(MAPS / filename, count)
        except (OSError, ValueError) as error:
            sys.exit(f"{filename}: {error}")
    for asset in ("backgrounds/factory.png", "backgrounds/control.png",
                  "sprites/enemies/security.png","sprites/enemies/SECURITY.txt",
                  "backgrounds/laboratory_plate.png","shaders/laboratory_composite.frag"):
        if not (MAPS.parent / asset).is_file():
            sys.exit("Missing campaign resource "+asset)
    print("PASS: structure only. Run CTest for input routes.")
