"""Compare a supplied ZIP to an extracted original without unpacking paths."""
import hashlib, sys, zipfile
from pathlib import Path
def digest(f):
    return hashlib.file_digest(f,'sha256').hexdigest()
for arg in sys.argv[2:]:
    root=Path(sys.argv[1]).resolve()
    with zipfile.ZipFile(arg) as z:
        entries=[i for i in z.infolist() if not i.is_dir()]
        print(entries[0].filename.split('/')[0],len(entries),digest(open(arg,'rb')))
        for i in entries:
            src=(root/i.filename).resolve()
            if not src.is_relative_to(root) or not src.is_file():
                print('missing',i.filename)
                continue
            with z.open(i) as f,src.open('rb') as original:
                if digest(original)!=digest(f): print('different',i.filename)
