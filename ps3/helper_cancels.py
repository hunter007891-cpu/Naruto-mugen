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


def generate(root, slots):
    folders = [s.split('\t')[1] for s in slots.read_text().splitlines()
               if s.startswith('C\t') and s != 'C\trandomselect']
    assert len(folders) == 134
    rows, moves = [], []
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
        for entry in sorted(conditions):
            state, helper = entry[:2]
            part = helper_state(cns,helper,state)
            rows.append((index,*entry,part,len(moves),len(ids)))
        moves.extend(ids)
    print('// Generated from CNS and CMD by helper_cancels.py')
    print('#pragma once')
    for kind,fields,data in [
            ('Gate','slot,state,helper,events,after,helperAfter,part,first,count',rows),
            ('Target','id,missing,var3,power',moves)]:
        print('static const struct Helper%s { unsigned short %s; } helper_%ss[] = {' %
              (kind,fields,kind.lower()))
        for row in data:
            assert all(0 <= n < 65536 for n in row)
            print('    {' + ','.join(map(str,row)) + '},')
        print('};')


if __name__ == '__main__':
    generate(*map(Path, sys.argv[1:]))
