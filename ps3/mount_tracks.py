"""Compile the supplied mount's AIR and HitDefs as independent helper tracks."""
from finish_tracks import Export, compact, charge_flash, command_list, pair, time


def mount(folder):
    e=Export(folder)
    n,cost,key,label=next(r for r in command_list(folder) if r[0]==3000)
    h,=e.get(n,'helper')
    assert (key,cost,h['stateno'],h['size.xscale'])==(7,2000,'3400','.5')
    born=time(h['trigger1'],[])
    e.track(n,0,0,e.duration(n))
    charge_flash(e,n)
    for state in (n,3400):
        fx=e.get(state,'explod')[0]
        a=int(fx['anim'])
        e.track(a,10 if state==3400 else 2,time(fx['trigger1'],[])+(born if state==3400 else 0),
                e.duration(a),pair(fx['pos']),anim=a,scale=float(fx['scale'].split(',')[0]),cap=86)
    entry=e.track(3400,65,born,time(e.get(3400,'changestate')[0]['trigger1'],[]),
                  scale=.5,cap=150)
    entry[0]=-3400  # distinguish this state machine from ordinary clone entries
    entry[19]=int(e.get(3400,'parentvarset')[0]['value'])
    assert entry[19]==400 and born==35 and entry[6]==60
    assert compact(e.get(33100,'destroyself')[0]['trigger1'])=='time>=1000'
    assert 'parentdistx<35' in compact((folder/'Jiraiya.cmd').read_text('latin1'))
    # The stage-space hit rectangles are authored for the scaled helper.
    # Scale the texture and its axis only.
    anims={3401:3450,3402:3401,3420:3460,3421:3461,3430:3420,3432:3430,
           3433:3440,3437:1255,3440:3465,3441:3450,3439:3449,3480:3480}
    for child,a in anims.items():
        scale=.4 if child==3437 else .5
        p=e.track(child,64,0,e.duration(a),anim=a,scale=scale,cap=70 if child==3437 else 150)
        if child in (3430,3432,3437):
            hit=e.hit(p,5)
            assert hit['fall']=='1'
            p[2]=1
        if child==3437:
            shot=e.get(3433,'helper')[0]
            assert shot['pos']=='70,-100' and time(shot['trigger1'],[])==20
            vx=e.get(child,'velset')[0]
            p[9],p[20]=4000*int(vx['x']),4000*int(vx['y'])
            p[6]=int((100-20)/int(vx['y']))
        if child==3401:p[1]=1000
        if child==3441:p[6]=10
    out=[e.result(n,key,cost)]
    states=set(anims)|{3400,3000,3438}
    for k,state in enumerate((3001,3005,3006,3007),67):
        rider=Export(folder)
        length=56 if k==67 else time(rider.get(state,'changestate')[0]['trigger1'],[])
        rider.track(state,0,0,length)
        out.append(rider.result(state,k,0))
        states.add(state)
    return out,states,label
