"""Index exact sets of source files for optional reuse of the installed banks."""
from pathlib import Path
import re,sys,zlib,struct
from cancels import definition,field
from form_rules import FORMS

root,out,tech=map(Path,sys.argv[1:])
slots=sys.stdin.read().splitlines()
techniques=[[] for _ in range(134+len(FORMS))]
for line in tech.read_text().splitlines():
    i,folder,state,key,name,cost,*_=line.split('\t')
    if cost.isdigit() and int(key)<=11:
        if 'shuriken henge' in name:key=str(int(key)+24)
        techniques[int(i)].append((int(state),int(key),name))
with (out/'guide.bin').open('wb') as f:
    for entries in techniques:
        assert len(entries)<=24
        for state,key,title in entries:
            f.write(struct.pack('>ii48s',state,key,title.encode('ascii','replace')[:47]))
        f.write(bytes(56*(24-len(entries))))
with (out/'profiles.bin').open('wb') as dest:
    for i in range(134):
        folder=root/'chars'/slots[i].split('\t')[1]
        files,d=definition(folder)
        src=files.get(folder.name.lower()+'.def',sorted(p for p in files.values() if p.suffix.lower()=='.def')[0])
        refs=[field(d,k).strip('"') for k in ('cmd','anim','sprite','sound')]
        refs+=list(dict.fromkeys(v.strip().strip('"') for v in re.findall(r'(?m)^\s*(?:cns|st\d*)\s*=([^\n]+)',d) if v.strip()))
        refs+=[field(d,k).strip('"') for k in ('stcommon','pal1')]
        crc=0
        paths=[files.get(r) for r in refs]
        # As in common_path(), a local state file takes priority over data/.
        if not paths[-2] and refs[-2].replace(chr(92),'/') in ('common1.cns','data/common1.cns'):
            paths[-2]=root/'data/common1.cns'
        for j,path in enumerate([src]+paths):
            if not path:
                crc=zlib.crc32(bytes(4),crc)
                continue
            crc=zlib.crc32(struct.pack('>I',path.stat().st_size),crc)
            with path.open('rb') as f:
                while data:=f.read(262144):crc=zlib.crc32(data,crc)
        dest.write(struct.pack('>II',zlib.crc32(src.read_bytes()),crc))
