"""Compile the supported human ChangeState subset without mixing trigger groups."""
import re
from collections import defaultdict

# Stored in the retired edge table. Old caches contain guessed links.
VERSION = 0x434e5302


def branches(controller):
    """Repeated triggerN and triggerall lines are AND. Numbered groups are OR."""
    groups = defaultdict(list)
    for key, expr in re.findall(r'(?m)^\s*trigger(all|\d+)\s*=([^\n]*)', controller):
        # In this human-only branch AILevel=0 is true, so drop a leading identity.
        expr=re.sub(r'^\s*ailevel\s*=\s*0\s*&&','',expr)
        # Ungrouped OR binds more loosely than AND. Reject ambiguous clauses.
        if '||' in expr and '&&' in expr and not re.fullmatch(r'[^|]+&&[ ]*\([^()]+\)[ ]*',expr):
            groups[key].append('unsupported')
            continue
        groups[key].extend(term.strip() for term in expr.split('&&'))
    i = 1
    while str(i) in groups:
        yield groups['all'] + groups[str(i)]
        i += 1


def human_ai_flag(folder):
    """Recognize the paired AILevel assignments in the character's own CMD."""
    cmd='\n'.join(p.read_text('latin1').lower() for p in folder.glob('*.[cC][mM][dD]'))
    cmd=re.sub(r';[^\n]*','',cmd)
    writes=re.findall(r'(?m)^\s*trigger1\s*=\s*ailevel\s*([<>]=?)\s*0([^\n]*)\n\s*trigger1\s*=\s*var\(59\)\s*:=\s*([01])\s*$',cmd)
    return (len(re.findall(r'var\(59\)\s*:=',cmd))==2
            and any(op=='>' and not extra.strip() and v=='1' for op,extra,v in writes)
            and any(op=='<=' and (not extra.strip() or extra.strip().startswith('||')) and v=='0' for op,extra,v in writes))


def match(terms,ai_flag=False):
    buttons = None
    earliest = 0
    events = {'hit', 'guard'}
    contact = False
    for term in terms:
        term = term.strip()
        if term.startswith('(') and term.endswith(')'):
            term=term[1:-1].strip()
        limit=re.fullmatch(r'time\s*(>=|>)\s*(\d+)',term)
        if limit:
            earliest=max(earliest,int(limit[2])+(limit[1]=='>'))
            if earliest>127: return None
            continue
        if ai_flag and re.fullmatch(r'var\(59\)\s*=\s*0',term):
            continue
        # Only expand a disjunction of command comparisons, never arbitrary ORs.
        options=[re.fullmatch(r'command\s*=\s*"([abc])"',part.strip())
                 for part in re.split(r'\|\|?',term)]
        if all(options):
            keys={'abc'.index(m[1]) for m in options}
            buttons=keys if buttons is None else buttons & keys
        elif term == '1' or re.fullmatch(r'ailevel\s*=\s*0|!\s*ailevel|roundstate\s*=\s*2',term):
            continue
        elif term in ('movehit','moveguarded','movecontact'):
            contact = True
            if term != 'movecontact':
                events &= {'hit' if term == 'movehit' else 'guard'}
        else:
            # Timing, variables, redirects and AI rules require runtime evaluation.
            return None
    if buttons and contact and events:
        return buttons,events,earliest


def links(source,states,picks,ai_flag=False):
    # Low byte for a hit, high byte for guard. First matching controller wins.
    result = [0]*3
    if not source:
        return result
    body = re.sub(';[^\n]*','',states.get(str(source),'').lower())
    for ctrl in re.split(r'(?m)^\s*\[state\b',body)[1:]:
        if not re.search(r'(?m)^\s*type\s*=\s*changestate\s*$',ctrl):
            continue
        values = re.findall(r'(?m)^\s*value\s*=([^\n]*)',ctrl)
        if len(values)!=1 or not values[0].strip().isdigit():
            continue
        target = int(values[0])
        if not target or target not in picks or str(target) not in states:
            continue
        for terms in branches(ctrl):
            rule = match(terms,ai_flag)
            if not rule:
                continue
            keys,events,earliest = rule
            # Destination bytes at offsets 0/8, minimum state times at 16/24.
            for key in keys:
                for event in events:
                    shift = 8 if event=='guard' else 0
                    if not result[key] & (255<<shift):
                        result[key] |= (1+picks.index(target))<<shift
                        result[key] |= earliest<<(16+shift)
    return result


if __name__ == '__main__':
    from pathlib import Path
    import struct
    import sys
    for index in range(135):
        path = Path(sys.argv[1])/f'm{index}.bin'
        raw = path.read_bytes()
        if len(raw)!=357*4 or struct.unpack_from('>I',raw,194*4)[0]!=VERSION:
            sys.exit(f'{path}: cache antigo. Reconverta a partir dos originais sem --reuse.')
