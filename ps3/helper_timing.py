"""Bounded compilation of timed helpers from an isolated original state."""
import re
from branch_tracks import compact
from tech_timing import spawn_times


def lifetime(state, states, clips, controls, fields, time, visited=()):
    """Count the same helper through ChangeState up to DestroySelf."""
    if state in visited or len(visited)>=8:
        raise ValueError('helper cycle')
    body=states[state]
    clip=clips[int(fields(body.split('[')[0])['anim'])]
    for c in controls(body):
        kind=c.get('type')
        if kind not in ('destroyself','changestate') or 'triggerall' in c:
            continue
        trigger=c.get('trigger1','')
        ticks=time(trigger,clip)
        if compact(trigger)=='animtime=0':
            ticks=sum(max(1,row[3]) for row in clip)
        if not ticks:
            continue
        if kind=='destroyself':
            return ticks
        return ticks+lifetime(c['value'],states,clips,controls,fields,time,visited+(state,))
    raise ValueError(('no deterministic end',state))


def wait_for_helpers(ctrls, duration, clip, states, clips, controls, fields, time):
    for c in ctrls:
        if c.get('type')!='changestate':
            continue
        cond=re.fullmatch(r'(animtime=0&&)?numhelper\((\d+)\)=0',compact(c.get('trigger1','')))
        if not cond:
            continue
        gate=re.fullmatch(r'time(>=?)(\d+)',compact(c.get('triggerall','')))
        if not gate and not cond[1]:
            continue
        ref=cond[2]
        h,=[h for h in ctrls if h.get('type')=='helper' and h.get('stateno')==ref]
        times=spawn_times(h,480,time,clip)
        span=lifetime(ref,states,clips,controls,fields,time)
        # Never extrapolate across a gap where NumHelper would have hit zero.
        end=duration if not gate else int(gate[2])+int(gate[1]=='>')
        for tick in times:
            if tick>end:
                break
            end=max(end,tick+span)
        if not times or end>480:
            raise ValueError('invalid helper lifetime')
        return end
    return duration


def prepare(text):
    # Use the base costume only where the CNS explicitly assigns zero at startup.
    if re.search(r'type=varsettrigger1=var\(2\)=0v=11value=0',compact(text)):
        text=re.sub(r'(?m)^([ \t]*anim\s*=\s*\d+)\s*\+\s*var\(11\)\s*$',r'\1',text)
    return text


def fade(ctrls):
    for c in ctrls:
        if c.get('type')=='angledraw':
            m=re.fullmatch(r'1,1-\(\(time-(\d+)\)/(\d+)(?:\.0)?\)',compact(c.get('scale','')))
            if m and 0<int(m[2])<=480 and int(m[1])<=480:
                return int(m[1]),int(m[2])
    return None


def air_cancel(ctrls, states, controls, fields):
    """Exact StateTime cancels are one tick, unlike the minimum-time routes."""
    for c in ctrls:
        if c.get('type')!='changestate':
            continue
        gate=re.fullmatch(r'movehit&&time=(\d+)',compact(c.get('triggerall','')))
        button=re.fullmatch(r'ailevel=0&&command="([abc])"',compact(c.get('trigger1','')))
        dest=c.get('value','')
        if not gate or not button or dest not in states:
            continue
        body=states[dest]
        if fields(body.split('[')[0]).get('type')!='a':
            continue
        kick=next((h for h in controls(body) if h.get('type')=='velset'
                   and compact(h.get('trigger1',''))=='movecontact=1'),None)
        if kick:
            return int(gate[1]),'abc'.index(button[1]),int(dest),int(kick['x']),int(kick['y'])
