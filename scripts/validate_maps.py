"""Structural checks only. CTest plays the routes."""
from pathlib import Path
import sys

MAPS = Path(__file__).resolve().parents[1] / "assets" / "maps"
LEVELS = {"level1_laboratory.txt": 2, "level2_factory.txt": 2, "level3_control.txt": 3}


def validate(path, required):
    rows = path.read_text(encoding="utf-8").splitlines()
    if not rows or not rows[0] or any(len(row) != len(rows[0]) for row in rows):
        raise ValueError("empty or uneven rows")
    width = len(rows[0])
    points = {key: [] for key in "PRXMEH!BOL"}
    for y, row in enumerate(rows):
        for x, key in enumerate(row):
            if key in points:
                points[key].append((x, y))
            elif key not in ".#":
                raise ValueError(f"unknown {key!r} at {x},{y}")
    for key, n in (("P", 1), ("X", 1), ("R", required)):
        if len(points[key]) != n:
            raise ValueError(f"expected {n} {key}, found {len(points[key])}")
    if not points["M"]:
        raise ValueError("no patrol")
    for key in "BOL":
        if len(points[key]) > 1:
            raise ValueError(f"duplicate {key}")
    for key in "PRXMEHBO":
        for x, y in points[key]:
            if y+1 >= len(rows) or rows[y+1][x] != "#":
                raise ValueError(f"unsupported {key} at {x},{y}")
            if key in "PRXEH":
                # Either adjacent column can accommodate the second half of a player.
                starts = [x] if key == "P" else [x-1, x]
                if y < 2 or not any(0 <= start < width-1 and
                                   all("#" not in row[start:start+2] for row in rows[y-2:y+1])
                                   for start in starts):
                    raise ValueError(f"insufficient clearance at {key} {x},{y}")
    for key, span, height in (("B", 1, 3), ("L", 5, 1), ("O", 3, 1)):
        for x, y in points[key]:
            if x+span > width or y+1 < height or any(
                    "#" in row[x:x+span] for row in rows[y+1-height:y+1]):
                raise ValueError(f"blocked {key} sweep at {x},{y}")
    print(f"{path.name} {width}x{len(rows)}", *(f"{k}={v}" for k, v in points.items() if v))


if __name__ == "__main__":
    for filename, count in LEVELS.items():
        try:
            validate(MAPS / filename, count)
        except (OSError, ValueError) as error:
            sys.exit(f"{filename}: {error}")
    print("PASS: structure only. Run CTest for input routes.")
