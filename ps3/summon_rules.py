"""Compile the idle, walk, attack and release states of autonomous helpers.

The optional entry policy belongs to this move. No lookup by character name.
Unrecognized transitions are rejected instead of silently fabricating a branch.
"""
import re


def compact(s):
    return re.sub(r'\s+', '', s)


def compile_summon(group, head, part, seeds, time, pair):
    def animation(n):
        literal = head(n).get('anim', '')
        if literal.isdigit():
            return int(literal)
        for c in group(n, 'changeanim'):
            expr = compact(c['value'])
            if expr.isdigit():
                return int(expr)
            if expr == 'ifelse(parent,var(13)=1||parent,var(15)=1||parent,var(17)=1,0+parent,var(11),0)':
                return 0
        raise ValueError(('animation', n))

    entry = next(c for c in group(15002, 'changeanim')
                 if compact(c.get('triggerall', '')) in ('', 'parent,var(13)=0'))
    first = int(entry.get('elem', 1))
    if first < 1:
        raise ValueError('bad entry element')
    change, = group(15002, 'changestate')
    branch = compact(change['value'])
    span = 0
    window = (-1, 0)
    if branch != '15000':
        m = re.fullmatch(r'ifelse\(random<(\d+),15190,ifelse\(random<(\d+),15000,15020\)\)', branch)
        span = time(change['trigger1'], [])
        if not m or not span:
            raise ValueError('entry branch')
        window = tuple(map(int, m.groups()))
    elif compact(change['trigger1']) != 'animtime=0':
        raise ValueError('entry timing')
    hp = 0
    for c in group(15002, 'parentvarset'):
        if c.get('v') == '16' and time(c.get('trigger1', ''), []) == 0:
            hp = int(c['value'])
    result = []
    for h in seeds:
        gate = compact(h.get('triggerall', ''))
        if gate == 'var(2)=1':
            continue
        if gate or h.get('postype', 'p1') != 'p1' or h.get('facing', '1') != '1':
            raise ValueError('conditional spawn')
        times = [time(expr.strip(), []) for expr in h['trigger1'].split('||')]
        if not all(t and 0 < t <= 480 for t in times):
            raise ValueError('spawn time')
        for t in sorted(set(times)):
            result.append(part(15002, int(entry['value']), 65, t, pair(h['pos']), first,
                               window=window, life=hp, span=span))
    if not result:
        raise ValueError('no base spawn')
    # Preserve the actual departure animation if present, otherwise use the
    # helper's own Explod. Action 9999 is deliberately invisible.
    end = head(15001).get('anim', '')
    if end.isdigit() and end != '9999':
        result.append(part(15001, int(end), 66))
    else:
        fx = group(15001, 'explod')[0]
        result.append(part(15001, int(fx['anim']), 66, pos=pair(fx['pos']),
                           scale=float(fx['scale'].split(',')[0])))
    if hp:
        for state in (15220, 15221):
            result.append(part(state, animation(state)))
    choices = group(15000, 'changestate')
    walk = next(c for c in choices if c['value'] == '15020')
    gate = re.fullmatch(r'p2bodydistx>(\d+)&&random<(\d+)', compact(walk['trigger1']))
    if not gate:
        raise ValueError('walk gate')
    distance, odds = map(int, gate.groups())
    brake = next(c for c in group(15000, 'velset') if c.get('x')=='0' and
                 compact(c.get('trigger1',''))=='abs(velx)<2')
    stop = time(brake['trigger2'], [])
    if not stop or stop>100:
        raise ValueError('idle velocity')
    result.append(part(15000, animation(15000), policy=(distance, odds, stop)))
    for state in (15020, 15040, 15105, 15106):
        if group(state, 'velset') or group(state, 'changestate'):
            result.append(part(state, animation(state)))
    for c in choices:
        state = int(c['value'])
        if state < 15190 or not group(state, 'hitdef'):
            continue
        gate = compact(c['trigger1'])
        chance = re.fullmatch(r'random=\[(\d+),(\d+)\]', gate)
        below = re.fullmatch(r'random<(\d+)', gate)
        reach = re.fullmatch(r'p2bodydistx<=(\d+)', compact(c['triggerall']))
        if not reach or not (chance or below):
            raise ValueError(('attack gate', c))
        limits = tuple(map(int, chance.groups())) if chance else (0, int(below[1])-1)
        result.append(part(state, animation(state), 67, window=limits,
                           policy=(0, 0, int(reach[1]))))
    return result
