"""Compile the supported human ChangeState subset without mixing trigger groups."""
import re
from collections import defaultdict

# Stored in the retired edge table. Old caches contain guessed links.
VERSION = 0x434e5301


def branches(controller):
    """Repeated triggerN and triggerall lines are AND. Numbered groups are OR."""
    groups = defaultdict(list)
    for key, expr in re.findall(r'(?m)^\s*trigger(all|\d+)\s*=([^\n]*)', controller):
        groups[key].extend(term.strip() for term in expr.split('&&'))
    i = 1
    while str(i) in groups:
        yield groups['all'] + groups[str(i)]
        i += 1


def match(terms):
    button = None
    events = {'hit', 'guard'}
    contact = False
    for term in terms:
        term = term.strip()
        cmd = re.fullmatch(r'command\s*=\s*"([abc])"',term)
        if cmd:
            if button is not None and button != cmd[1]:
                return None
            button = cmd[1]
        elif term == '1' or re.fullmatch(r'ailevel\s*=\s*0|!\s*ailevel|roundstate\s*=\s*2',term):
            continue
        elif term in ('movehit','moveguarded','movecontact'):
            contact = True
            if term != 'movecontact':
                events &= {'hit' if term == 'movehit' else 'guard'}
        else:
            # Timing, variables, redirects and AI rules require runtime evaluation.
            return None
    if button and contact and events:
        return 'abc'.index(button),events


def links(source,states,picks):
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
            rule = match(terms)
            if not rule:
                continue
            key,events = rule
            for event in events:
                shift = 8 if event=='guard' else 0
                if not result[key] & (255<<shift):
                    result[key] |= (1+picks.index(target))<<shift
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
