"""Prepare isolated PS3 caches. Inputs are read only. No roster editing."""
import argparse, contextlib, gzip, hashlib, io, re, shutil, struct, subprocess, sys
from pathlib import Path
from tempfile import TemporaryDirectory
from PIL import Image, ImageDraw, ImageOps
import camera_assets, combat_assets, entrances, events, hud, motion, projectiles


def resolve(folder, ref):
    path = folder.resolve()
    for part in ref.replace('\\', '/').split('/'):
        if part in ('', '.'):
            continue
        if part == '..' or ':' in part:
            raise ValueError(ref)
        matches = [p for p in path.iterdir() if p.name.casefold() == part.casefold()]
        if len(matches) != 1 or matches[0].is_symlink():
            raise ValueError(f'referência ausente ou ambígua: {ref}')
        path = matches[0]
    if not path.is_file():
        raise ValueError(ref)
    return path


def fields(path):
    text = re.sub(';[^\n]*', '', path.read_text('latin1'))
    return {k.lower(): v.strip().strip('"') for k,v in
            re.findall(r'(?m)^[ \t]*([\w.]+)[ \t]*=([^\n]*)', text)}


def fighter(path, work, out, common, dest, root):
    cfg = fields(path)
    folder = work/'player'
    folder.mkdir()
    for key,ext in [('sprite','sff'),('anim','air'),('cmd','cmd'),('sound','snd')]:
        if key == 'sound' and not cfg.get(key):
            continue
        shutil.copyfile(resolve(path.parent,cfg[key]),folder/f'player.{ext}')
    refs = dict.fromkeys([cfg['cns']] + [v for k,v in cfg.items() if re.fullmatch('st[0-9]*|stcommon',k) and v])
    for i,ref in enumerate(refs):
        # MUGEN searches data/ for a shared common state file only.
        if ref == cfg.get('stcommon') and ref.lower() == 'common1.cns' and not any(
                f.name.casefold()==ref.casefold() for f in path.parent.iterdir()):
            source = resolve(root,'data/common1.cns')
        else:
            source = resolve(path.parent,ref)
        shutil.copyfile(source,folder/f'{i:04}.cns')
    meta, sprites = combat_assets.fighter(folder,folder)
    from controllers import export as export_rules
    (out/'controllers.bin').write_bytes(export_rules(folder,meta))
    (out/'m.bin').write_bytes(meta)
    (out/'p.gz').write_bytes(gzip.compress(sprites,mtime=0))
    ids = struct.unpack_from('>13i',meta,63*4)
    raw,_,_ = projectiles.export(folder,ids)
    (out/'q0.gz').write_bytes(gzip.compress(raw,mtime=0))
    projectiles.write_bank(out,1)
    log = io.StringIO()
    with contextlib.redirect_stdout(log):
        blob = entrances.pack(folder,100)
    intro = int(log.getvalue().split()[-11])
    (out/'entries.bin').write_bytes(struct.pack('>II',8,len(blob))+blob)

    sff = hud.SFF(folder/'player.sff')
    def portrait(number, fallback):
        try:
            return sff.sprite((9000,number))[0].convert('RGBA')
        except (IndexError,KeyError):
            return fallback
    small = portrait(0,Image.new('RGBA',(43,21)))
    small.convert('RGB').resize((43,21)).save(out/'icon.jpg',quality=92)
    large = portrait(1,small)
    grid = Image.new('RGBA',(1280,720))
    if (dest/'t12.gz').is_file():
        raw = gzip.decompress((dest/'t12.gz').read_bytes())
        grid = Image.frombytes('RGB',(1280,720),raw,'raw','XRGB').convert('RGBA')
    for name,start,origin in [('left',0,1),('right',906,1279)]:
        panel = grid.crop((start,54,start+374,690))
        if large.width >= 748:
            _,x,y = sff.sprite((9000,1))
            panel.alpha_composite(large,(origin-start-x,-y))
        else:
            panel.alpha_composite(ImageOps.pad(large if not start else ImageOps.mirror(large),panel.size))
        panel.convert('RGB').save(out/(name+'.jpg'),quality=92)
    hud_image = portrait(95,None)
    if hud_image and hud_image.size == (1280,168):
        pair = hud_image.crop((402,0,882,138))
    else:
        face = ImageOps.pad(small,(240,138))
        pair = Image.new('RGBA',(480,138))
        pair.paste(face)
        pair.paste(ImageOps.mirror(face),(240,0))
    (out/'h.gz').write_bytes(gzip.compress(pair.tobytes(),mtime=0))
    panel = Image.new('RGBA',(292,14))
    ImageDraw.Draw(panel).text((0,0),cfg.get('displayname',path.stem)[:44],fill='white')
    snd = hud.bank(folder/'player.snd') if cfg.get('sound') else {}
    _,states = motion.cns(folder)
    def sounds(key):
        return hud.sounds(states.get(str(key),'') if key else '',snd,common)
    with gzip.open(out/'a.gz','wb') as index, (out/'voices.pcm').open('wb') as bank:
        index.write(panel.tobytes())
        for key in ids:
            gain = re.search(r'(?m)^\s*poweradd\s*=\s*(\d+)',states.get(str(key),'')) if key else None
            index.write(struct.pack('>I',min(1000,int(gain[1])) if gain else 0))
            for sample in sounds(key):
                data = hud.pcm(sample) if sample else b''
                index.write(struct.pack('>II',len(data)//2,bank.tell()))
                bank.write(data)
    cast,helper = struct.unpack_from('>ii',raw)
    clips = [sounds(intro)[0], sounds(40)[0], sounds(cast)[0] or sounds(helper)[0],
             sounds(helper)[1], sounds(500)[0], sounds(ids[4])[0], sounds(ids[5])[0]]
    events.cache.clear()
    events.data.clear()
    table = b''.join(struct.pack('>II',*events.pack(c)) for c in clips)
    shake = 'envshake' in states.get(str(intro),'')
    (out/'events.bin').write_bytes(table+struct.pack('>I',shake)+events.data)


def stage(path,work,out,root):
    cfg = fields(path)
    filename = cfg['spr'].replace('\\','/').split('/')[-1]
    shutil.copyfile(resolve(path.parent,filename),work/filename)
    shutil.copyfile(path,work/'map.def')
    row = 'S\tmap.def'
    camera_assets.export(work,out,[row])
    subprocess.run([sys.executable,'-B',Path(__file__).with_name('stage_motion.py'),work,out],
                   input=row+'\n',text=True,check=True)
    for src,dest in [('s0.jpg','stage.jpg'),('y0','camera.bin'),('bg0.gz','motion.gz')]:
        (out/src).rename(out/dest)
    if cfg.get('bgmusic'):
        ref = cfg['bgmusic'].replace('\\','/')
        try:
            music = resolve(root if ref.lower().startswith('sound/') else path.parent,ref)
        except ValueError as err:
            print('BGM:',err,file=sys.stderr)
            return
        subprocess.run(['ffmpeg','-nostdin','-loglevel','error','-protocol_whitelist','file',
                        '-i',music,'-ar','24000','-ac','1','-c:a','libvorbis','-q:a','0',out/'music.ogg'],check=True)


def builtins(root):
    # Only the original distribution has selectHD.def and all base folders.
    cfg = root/'data/selectHD.def'
    if not cfg.is_file() or cfg.is_symlink():
        return set()
    with TemporaryDirectory() as tmp:
        cli = Path(tmp)/'roster'
        subprocess.run(['gcc','-DROSTER_CLI',Path(__file__).resolve().parents[1]/'src/roster.c','-o',cli],check=True)
        rows = subprocess.check_output([cli],input=resolve(root,'data/selectHD.def').read_bytes()).decode('latin1').splitlines()
    chars = [line[2:] for line in rows if line.startswith('C\t')][:134]
    if len(chars)!=134 or not all((root/'chars'/n).is_dir() for n in chars):
        return set()
    return {('chars/'+n).casefold() for n in chars} | {line[2:].casefold() for line in rows if line.startswith('S\t') and 'Reconstruction' not in line}


def prepare(root,dest,chars_only=False):
    base = builtins(root)
    common = hud.bank(resolve(root,'data/common.snd')) if (root/'data/common.snd').is_file() else {}
    failures = 0
    for group in (('chars',) if chars_only else ('chars','stages')):
        folder = root/group
        for path in sorted(folder.rglob('*')):
            if path.suffix.lower() != '.def' or not path.is_file():
                continue
            try:
                relative = path.relative_to(root).as_posix()
                if relative.casefold() in base or any(p.relative_to(root).as_posix().casefold() in base for p in path.parents if p.is_relative_to(root)):
                    continue
                if resolve(root,relative) != path:
                    raise ValueError(relative)
                cfg = fields(path)
                char = group == 'chars'
                if ('sprite' if char else 'spr') not in cfg:
                    continue
                name = cfg.get('name') or path.stem
                key = hashlib.sha256(relative.encode()).hexdigest()[:24]
                target = dest/'mods'/group/key
                target.parent.mkdir(parents=True,exist_ok=True)
                if target.exists():
                    print('Já existe',relative,key)
                    continue
                with TemporaryDirectory(dir=target.parent,prefix='.prepare') as tmp:
                    work = Path(tmp)
                    out = work/'result'
                    out.mkdir()
                    if char:
                        fighter(path,work,out,common,dest,root)
                    else:
                        stage(path,work,out,root)
                    (out/'info.bin').write_bytes((b'CHR1' if char else b'MAP1')+struct.pack('64s',name.encode('ascii','replace')[:63]))
                    out.rename(target)
                print(relative,key)
            except Exception as err:
                failures += 1
                print(path,type(err).__name__,err,file=sys.stderr)
    return failures


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('input',type=Path)
    parser.add_argument('output',type=Path)
    parser.add_argument("--chars-only",action="store_true")
    args = parser.parse_args()
    if not any((args.input/d).is_dir() for d in ('chars','stages')):
        parser.error('Esperado chars/ ou stages/')
    sys.exit(bool(prepare(args.input.resolve(),args.output.resolve(),args.chars_only)))
