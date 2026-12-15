"""Inventário de um pacote ZIP do MUGEN sem extrair ou executar arquivos."""
import hashlib
import json
import sys
from collections import Counter
from pathlib import PurePosixPath
from zipfile import ZipFile


def inspect_zip(path):
    with open(path, "rb") as stream:
        digest = hashlib.file_digest(stream, "sha256").hexdigest()
    with ZipFile(path) as archive:
        files = [f for f in archive.infolist() if not f.is_dir()]
        names = [PurePosixPath(f.filename.replace("\\", "/")) for f in files]
        counts = Counter(p.suffix.lower() for p in names)
        configs = [str(p) for p in names if p.name.lower() in
                   {"select.def", "system.def", "mugen.cfg", "fight.def"}]
        if not counts[".def"] or not counts[".sff"]:
            raise ValueError("Pacote incompleto. Esperados DEF e SFF.")
        return dict(sha256=digest, files=len(files), extensions=counts,
                    configs=configs, bytes_uncompressed=sum(f.file_size for f in files),
                    assets=[str(p) for p in names if p.suffix.lower() in
                            {".def", ".sff", ".air", ".cns", ".cmd", ".snd"}])


if __name__ == "__main__":
    print(json.dumps(inspect_zip(sys.argv[1]), indent=2))
