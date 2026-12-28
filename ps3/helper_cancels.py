"""Emit only complete Helper(…),MoveHit/MoveContact groups for the base game."""
import re
import sys
from pathlib import Path
from cancels import sources, blocks, field
from form_rules import form_matches
from contact_rules import branches


def compact(s):
    return re.sub(r'\s+', '', s)


def condition(terms, name):
    state = helper = events = after = helper_after = clock = 0
    for raw in terms:
        term = compact(raw)
        # branches() can split an outer pair of parentheses across AND terms.
        if '||' in term or '|' in term:
            return
        term = term.lstrip('(').rstrip(')')
        if term == 'numhelper(700)=0':
            continue
        if re.fullmatch(r'var\(2\)=[01]', term) and form_matches(name, term, 0):
            continue
        if not state and (m := re.fullmatch(r'stateno=(\d+)', term)):
            state = int(m[1])
        elif not helper and (m := re.fullmatch(r'helper\((\d+)\),(movecontact|movehit)', term)):
            helper = int(m[1])
            events = 1 if m[2] == 'movehit' else 3
        elif m := re.fullmatch(r'time>(\d+)', term):
            after = max(after, int(m[1])+1)
        elif m := re.fullmatch(r'helper\((\d+)\),time>(\d+)', term):
            if clock and clock != int(m[1]):
                return
            clock = int(m[1])
            helper_after = max(helper_after, int(m[2])+1)
        else:
            return
    if state and helper and (not clock or clock == helper):
        return state, helper, events, after, helper_after


def helper_state(cns, helper, owner):
    # A helper's ID survives ChangeState. Resolve only a literal destination
    # with a single trigger tied to this particular root state.
    body = re.split(r'(?m)^\s*\[statedef\s+'+str(helper)+r'\s*\]', cns)
    if len(body) != 2:
        return helper
    for ctrl in blocks(body[1].split('[statedef')[0]):
        if field(ctrl, 'type') != 'changestate':
            continue
        triggers = re.findall(r'(?m)^\s*trigger(\d+|all)\s*=(.*)', ctrl)
        if [(k, compact(t)) for k,t in triggers] == [('1', f'root,stateno={owner}')]:
            value = field(ctrl, 'value')
            if value.isdigit():
                return int(value)
    return helper


def targets(cmd, name):
    for block in blocks(cmd):
        target = field(block, 'value')
        if field(block, 'type') != 'changestate' or not target.isdigit():
            continue
        if not form_matches(name, block, 0):
            continue
        groups = re.findall(r'(?m)^\s*trigger(\d+)\s*=([^\n]*)', block)
        if not any(compact(expr)=='numhelper(700)>0' and sum(n==k for n,_ in groups)==1
                   for k,expr in groups):
            continue
        missing = var3 = power = command = 0
        for s in re.findall(r'(?m)^\s*triggerall\s*=([^\n]*)', block):
            term = compact(s)
            if term == 'statetype!=a' or re.fullmatch(r'var\(2\)=[01]', term):
                continue
            # This port has one active actor per side.
            if term.startswith('!numpartner||numpartner&&'):
                continue
            if re.fullmatch(r'command="[^"]+"', term):
                command = 1
            elif m := re.fullmatch(r'power>=(\d+)', term):
                power = max(power,int(m[1]))
            elif term == 'var(3)=0':
                var3 = 1
            elif not missing and (m := re.fullmatch(r'numhelper\((\d+)\)=0', term)):
                missing = int(m[1])
            else:
                break
        else:
            if command and power:
                yield int(target), missing, var3, power


def single(ctrl):
    triggers = re.findall(r'(?m)^\s*trigger(\d+|all)\s*=(.*)', ctrl)
    if len(triggers) == 1 and triggers[0][0] == '1':
        return compact(triggers[0][1])
    return ''


def timing(owner, child, helper, states):
    # Literal ChangeAnim loops only. Helper(id),StateNo ends on transfer,
    # whereas NumHelper(id) also counts the subsequent state.
    shift = start = elem = follow = floor = 0
    ctrls = blocks(child)
    if any(field(b,'type')=='posset' and single(b)=='time=0' and
           field(b,'y')=='0' for b in ctrls):
        for b in ctrls:
            if field(b,'type')=='posadd' and single(b)=='time=0':
                m = re.fullmatch(r'p2bodydistx\+(\d+)',compact(field(b,'x')))
                if m:
                    shift = int(m[1])
    for b in blocks(owner):
        if field(b,'type')!='changeanim' or field(b,'value')!=field(owner,'anim'):
            continue
        m = re.fullmatch(rf'time>(\d+)&&(numhelper\({helper}\)>0|helper\({helper}\),stateno={helper})',single(b))
        if not m or not field(b,'elem').isdigit():
            continue
        for end in ctrls:
            if field(end,'type')!='changestate' or not field(end,'value').isdigit():
                continue
            dest = field(end,'value')
            if re.fullmatch(r'time=\d+',single(end)):
                if m[2].startswith('numhelper'):
                    if not any(field(x,'type')=='destroyself' and re.fullmatch(r'time=\d+',single(x))
                               for x in blocks(states.get(dest,''))):
                        continue
                    follow = int(dest)
            elif field(child,'physics')=='a' and re.fullmatch(r'posy>=-\d+',single(end)):
                floor = int(single(end).split('-')[1])
            else:
                continue
            start, elem = int(m[1])+1, int(field(b,'elem'))
            return start, elem, follow, floor, shift
    return 0, 0, 0, 0, shift


def generate(root, slots):
    folders = [s.split('\t')[1] for s in slots.read_text().splitlines()
               if s.startswith('C\t') and s != 'C\trandomselect']
    assert len(folders) == 134
    rows, moves = [], []
    print("slot\tfolder\troot\thelper\tpart\treason", file=sys.stderr)
    for index, name in enumerate(folders):
        cmd, cns = sources(root/'chars'/name)
        if not re.search(r'\[statedef\s+700\s*\]', cns):
            continue
        conditions = set()
        for block in blocks(cns):
            if (field(block, 'type') != 'helper' or field(block, 'id') != '700'
                    or field(block, 'stateno') != '700'):
                continue
            for group in branches(block):
                entry = condition(group, name)
                if entry:
                    conditions.add(entry)
        if not conditions:
            continue
        ids = sorted(set(targets(cmd, name)))
        if not ids:
            continue
        pieces = re.split(r'(?m)^\s*\[statedef\s+(-?\d+)[^\]]*\]',cns)
        states = dict(zip(pieces[1::2],pieces[2::2]))
        first = len(rows)
        for entry in sorted(conditions):
            state, helper = entry[:2]
            part = helper_state(cns,helper,state)
            owner, child = states.get(str(state),''), states.get(str(part),'')
            origins = [owner] if part == helper else states.values()
            spawned = any(field(b,'type')=='helper' and field(b,'id')==str(helper)
                          and field(b,'stateno')==str(helper) for src in origins for b in blocks(src))
            if not spawned or not any(field(b,'type')=='hitdef' for b in blocks(child)):
                print(index,name,state,helper,part,'missing state' if not child else
                      'no spawn in root' if not spawned else 'no HitDef',sep='\t',file=sys.stderr)
                continue
            rows.append((index,*entry,part,len(moves),len(ids),*timing(owner,child,helper,states)))
        if len(rows)>first:
            moves.extend(ids)
    print('// Generated from CNS and CMD by helper_cancels.py')
    print('#pragma once')
    for kind,fields,data in [
            ('Gate','slot,state,helper,events,after,helperAfter,part,first,count,pinStart,element,follow,floor,shift',rows),
            ('Target','id,missing,var3,power',moves)]:
        print('static const struct Helper%s { unsigned short %s; } helper_%ss[] = {' %
              (kind,fields,kind.lower()))
        for row in data:
            assert all(0 <= n < 65536 for n in row)
            print('    {' + ','.join(map(str,row)) + '},')
        print('};')


if __name__ == '__main__':
    generate(*map(Path, sys.argv[1:]))
