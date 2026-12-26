"""Follow human, single-button ChangeState routes including Helper(ID),MoveHit."""
import re
from contact_rules import branches,match
from cancels import blocks,field

def transitions(states,attacks):
    todo=list(dict.fromkeys(k for k in attacks if k))
    out=[]
    for source in todo:
        if len(out)>=96:break
        for c in blocks(states.get(str(source),'')):
            target=field(c,'value')
            if field(c,'type')!='changestate' or not target.isdigit() or not 0<int(target)<65536 or target not in states:continue
            for group in branches(c):
                helper=0
                for j,term in enumerate(group):
                    if re.fullmatch(r"\(helper\(\d+\)\s*,\s*move(hit|contact|guarded)\)",term):term=term[1:-1]
                    m=re.fullmatch(r'helper\((\d+)\)\s*,\s*(movehit|movecontact|moveguarded)',term)
                    if m:
                        helper=int(m[1])
                        group[j]=m[2]
                rule=match(group)
                if not rule or helper>65535:continue
                buttons,events,age=rule
                if int(target) not in todo:
                    if len(todo)>=25:continue
                    todo.append(int(target))
                mask=sum(1<<i for i in buttons)
                event=int('hit' in events)+2*int('guard' in events)
                row=(source,int(target),helper,mask,event,age)
                if source<=65535 and row not in out and len(out)<96:out.append(row)
    return out
