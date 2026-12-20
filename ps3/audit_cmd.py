"""Read-only inventory of commands from the PC tree or the GDF archive."""
import sys, zipfile, subprocess
from pathlib import Path

def rows(source):
    if source.is_dir():
        for p in sorted(source.rglob('*')):
            if p.suffix.lower()=='.cmd':
                yield str(p.relative_to(source)),p.read_bytes()
    else:
        with zipfile.ZipFile(source) as z:
            for p in z.infolist():
                if p.filename.lower().endswith(('.cmd','/systemai.cns')) and p.file_size<=8*1024**2:
                    yield p.filename,z.read(p)

if __name__=='__main__':
    print('path','commands','linked','multi','edges','evaluable','skipped',sep='\t')
    for source in sys.argv[2:]:
        for name,data in rows(Path(source)):
            result=subprocess.run([sys.argv[1]],input=data,capture_output=True,check=True)
            lines=result.stdout.decode('latin1').splitlines()
            summary=lines[-1].split('\t')
            assert summary[0]=='SUMMARY'
            print(name,*summary[1:],sep='\t')
