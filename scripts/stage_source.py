"""Stage the exact committed tree, excluding all untracked build and IDE files."""
import hashlib
from pathlib import Path
import subprocess
import xml.etree.ElementTree as ET


def git(*args):
    return subprocess.check_output(["git", *args])


def main():
    sha = git("rev-parse", "HEAD").decode().strip()
    destination = Path("package/RoboRescue-v1.0.0-Source")
    destination.mkdir(parents=True, exist_ok=False)
    for name in git("ls-tree", "-r", "--name-only", "-z", sha).decode().split("\0"):
        if not name:
            continue
        path = destination / name
        if path.suffix.lower() in {".obj", ".dll", ".exe", ".pdb", ".pyc", ".key", ".pem"}:
            raise ValueError(f"Unexpected binary or key in source tree: {name}")
        path.parent.mkdir(parents=True, exist_ok=True)
        # Read blobs directly so Windows checkout settings cannot rewrite line endings.
        path.write_bytes(git("show", f"{sha}:{name}"))

    (destination / "BUILD-COMMIT.txt").write_text(sha + "\n", encoding="ascii")
    evidence = ["RoboRescue v1.0.0 | Windows x64 | " + sha]
    for config in ("Debug", "Release"):
        cases = ET.parse(Path("build") / (config + ".xml")).findall(".//testcase")
        if len(cases) < 195 or any(c.find(t) is not None for c in cases for t in ("failure", "error", "skipped")):
            raise ValueError(f"Regression suite incomplete for {config}")
        evidence.append(f"{config} | {len(cases)} passed")
        evidence.extend(f"  {case.attrib['name']}" for case in cases)
    (destination / "TEST-RESULTS.txt").write_text("\n".join(evidence)+"\n", encoding="utf-8")
    hashes = []
    for path in sorted(destination.rglob("*")):
        if path.is_file():
            digest = hashlib.sha256(path.read_bytes()).hexdigest()
            hashes.append(f"{digest}  {path.relative_to(destination).as_posix()}")
    (destination / "SHA256SUMS.txt").write_text("\n".join(hashes)+"\n", encoding="utf-8")
    print("Source files checked", len(hashes), sha)


if __name__ == "__main__":
    main()
