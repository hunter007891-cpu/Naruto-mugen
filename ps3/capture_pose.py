"""Read the victim animation and the helper's first-contact TargetBind."""
import re
from PIL import Image
from combat_assets import select_form


def sequence(states, ids, controls, compact):
    for state in sorted(ids):
        for hit in controls(states.get(state, '')):
            if hit.get('type') != 'hitdef':
                continue
            p1, p2 = hit.get('p1stateno',''), hit.get('p2stateno','')
            if not (p1.isdigit() and p2.isdigit() and int(p1) in ids):
                continue
            victim = controls(states.get(int(p2), ''))
            def at(c):
                return compact(c.get('trigger1',''))
            turns = [at(c) for c in victim if c.get('type')=='angledraw' and c.get('value')=='-90']
            ends = [at(c) for c in victim if c.get('type')=='selfstate' and c.get('value')=='5050']
            if len(ends)!=1 or not re.fullmatch('time>=[0-9]+',ends[0]):
                continue
            for change in victim:
                if change.get('type')!='changeanim' or change.get('elem')!='1' or at(change) not in turns:
                    continue
                expr = compact(change.get('value',''))
                if expr != '5051+ifelse(authorname="cobrag6",var(10),0)' or not re.fullmatch('time>=[0-9]+',at(change)):
                    continue
                start,end = int(at(change)[6:]),int(ends[0][6:])
                for child in controls(states[int(p1)]):
                    helper = child.get('stateno','')
                    if child.get('type')!='helper' or not helper.isdigit() or int(helper) not in ids:
                        continue
                    for bind in controls(states.get(int(helper),'')):
                        if bind.get('type')!='targetbind' or at(bind)!='movehit=1' or 'triggerall' in bind:
                            continue
                        pos = compact(bind.get('pos',''))
                        if re.fullmatch('-?[0-9]+,-?[0-9]+',pos):
                            return [int(p1),start,end,int(helper),*map(int,pos.split(','))]
    return [0]*6


def victim_frame(folder,profile,clips,sff,data):
    """Pre-rotate pixels about the AIR axis. AngleDraw does not rotate Clsn2."""
    empty = [0]*70
    if profile >= 134:
        return empty
    local = dict(clips)
    select_form(folder.name,local)
    # Resolve var(10) only where the base mapping identifies the hit animation.
    keys = [n for n in (5000,16000,14000,12000) if n in clips and local.get(5000) is clips[n]]
    if len(keys)!=1 or not clips.get(keys[0]+51):
        return empty
    key,x,y,_,flip,_,boxes = clips[keys[0]+51][0]
    if key[0]<0 or not 0<len(boxes)<=16:
        return empty
    try:
        im,ax,ay = sff.sprite(key)
    except (KeyError,IndexError,ValueError,OSError):
        return empty
    bounds = im.getbbox()
    if not bounds:
        return empty
    im = im.crop(bounds)
    left,top = x+bounds[0]-ax,y+bounds[1]-ay
    if flip:
        im = im.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
        left = -left-im.width
    im = im.transpose(Image.Transpose.ROTATE_270)
    if max(im.size)>512 or len(data)+4*im.width*im.height>2097152:
        return empty
    frame = [len(data),*im.size,-top-im.width,left,len(boxes)]
    for l,t,r,b in boxes:
        frame.extend((min(l,r),min(t,b),max(l,r),max(t,b)))
    data.extend(im.tobytes())
    return frame+[0]*(70-len(frame))
