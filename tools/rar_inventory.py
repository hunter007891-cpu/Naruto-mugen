"""Check RAR integrity and inventory MUGEN paths without extracting."""
from collections import Counter
import hashlib
import json
from pathlib import Path, PurePosixPath
import subprocess
import sys


def inventory(archive):
    unrar = "/workspace/scratch/deps/usr/bin/unrar-nonfree"
    subprocess.run([unrar, "t", "-inul", "-p-", str(archive)], check=True)
    paths = subprocess.check_output([unrar, "lb", "-p-", str(archive)], text=True)
    entries = [PurePosixPath(p.replace("\\", "/")) for p in paths.splitlines()]
    with archive.open("rb") as stream:
        digest = hashlib.file_digest(stream, "sha256").hexdigest()
    return dict(sha256=digest, size=archive.stat().st_size,
                extensions=Counter(p.suffix.lower() for p in entries if p.suffix),
                paths=[str(p) for p in entries])


if __name__ == "__main__":
    print(json.dumps(inventory(Path(sys.argv[1]).resolve()), indent=2))
