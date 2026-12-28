"""Verify recorded input coverage and pulse damage for the supplied PC roster."""
from pathlib import Path
import csv
import itertools
import sys


def table(path):
    with path.open() as data:
        return [dict((k, int(v)) for k,v in row.items()) for row in csv.DictReader(data, delimiter='\t')]


def verify(root):
    roster=table(root/'recovery-profiles.tsv')
    assert [row['profile'] for row in roster]==list(range(139))
    entries=table(root/'launch.tsv')
    axes=('profile','side','gap','command')
    keys={tuple(r[k] for k in axes) for r in entries}
    assert len(keys)==len(entries)
    assert keys==set(itertools.product(range(139),(-1,1),(80,120,160),(39,40)))
    for row in entries:
        i=row['profile']
        enabled=not 122<=i<134
        assert bool(roster[i]['mask'])==enabled
        assert row['contact']==1, row
        assert row['armed']==(41 if enabled else 0), row
        assert row['pressed']==(row['command'] if enabled else 0), row
        escaped=enabled and row['command']==40
        assert row['entered']==(5210 if escaped else 0), row
        assert row['protected']==(15 if escaped else 0), row
        if enabled:
            assert row['ground']>row['pressed'], row
    assert sum(row['commands_checked'] for row in roster)==3004
    print(len(entries),'contacts,', sum(bool(r['entered']) for r in entries),'air recoveries')
    trace=table(root/'rasengan.tsv')
    for delay,count in ((0,8),(17,10)):
        seq=[r for r in trace if r['delay']==delay]
        assert [r['tick'] for r in seq]==list(range(360))
        hits=[r for r in seq if r['damage']]
        assert [r['damage'] for r in hits]==[20,30]+[8]*count+[24], hits
        assert [r['tick'] for r in hits[2:-1]]==[122+5*j for j in range(count)]
        print('delay',delay,'pulses',count,'special damage',sum(r['damage'] for r in hits[2:]))


if __name__=='__main__':
    verify(Path(sys.argv[1]))
