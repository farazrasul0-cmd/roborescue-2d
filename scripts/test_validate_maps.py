"""Negative fixtures for the production validator."""
from tempfile import TemporaryDirectory
from pathlib import Path
from validate_maps import MAPS, LEVELS, validate

with TemporaryDirectory() as directory:
    for name, edits in [
        ("level1_laboratory.txt", [(".", ""), ("E","?"), ("R","."), ("M","P"),
                                 ("X","."), ("..P.",".#P#"), ("O.","O#")]),
        ("level2_factory.txt", [("Z","."), ("V","."), ("T","."), ("|","."), ("V.","V#")]),
        ("level3_control.txt", [("!","."), ("W","."), ("W.","W#"), ("G","."), ("U","?")])
    ]:
        data=(MAPS/name).read_text()
        path=Path(directory)/name
        for before,after in edits:
            assert before in data
            path.write_text(data.replace(before,after,1))
            try:
                validate(path,LEVELS[name])
            except ValueError:
                print("Rejected",name,repr(before),repr(after))
            else:
                raise AssertionError("accepted malformed map")
