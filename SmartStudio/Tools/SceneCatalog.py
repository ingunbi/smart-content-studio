"""Compile authored screen names to a single, validated catalog. Standard Python only."""
import runpy
from pathlib import Path
MAIN=('archive','robot','show')
APPLIED=('light','dispatch','garden')

def gather(source):
    source=Path(source)
    data=[runpy.run_path(str(source/key/'project.py'))['PROJECT'] for key in (*MAIN,*APPLIED)]
    assert tuple(p['id'] for p in data)==MAIN+APPLIED
    # The optional L-04 exercise adds a branch that the original journeys do not traverse.
    archive = data[0]['nodes']
    if 'ledger' in archive or any('L-04' in text for text,_ in archive['desk']['actions']):
        for origin, slot, expected in (
            ('desk',4,'ledger'), ('ledger',2,'ledger_fix'), ('ledger_fix',1,'ledger'),
            ('ledger',1,'ledger_draft'), ('ledger_draft',1,'ledger_end'), ('ledger_end',2,'desk')
        ):
            buttons = archive.get(origin, {}).get('actions', [])
            actual = buttons[slot-1][1] if len(buttons) >= slot else '(없음)'
            if actual != expected:
                raise ValueError(f'L-04 · archive/{origin}의 {slot}번 목적지는 {expected}입니다. 현재 값 {actual}')
    def hub(choices):
        return [(p['title'],p['id']+'/'+p['start']) for p in choices]
    rows=[dict(key='home',project='스마트 콘텐츠 제작실',title='어떤 작품을 열까요?',body='강가의 기록을 판독하고, 멈춘 로봇을 정비하고, 전시의 밤을 편집합니다. 응용 제작실에서는 색과 운행 순서와 물의 흐름을 직접 바꿔 보세요.',visual='shared/assets/studio-home.png',actions=hub(data[:3])+[('응용 제작실','applied')]),
          dict(key='applied',project='응용 제작실',title='무엇을 설계할까요?',body='세 작품에서 배운 제작 도구로 빛과 물류와 정원을 설계합니다. 한 가지 조건을 바꾸고 전과 다른 결과물을 만들어 보세요.',visual='shared/assets/studio-applied.png',actions=hub(data[3:])+[('작품 목록','home')])]
    for project in data:
        prefix=project['id']+'/'
        def target(t):
            return 'home' if t=='@home' else prefix+t
        for key,n in project['nodes'].items():
            if len(n['actions'])>4:raise ValueError('Too many choices: '+key)
            row=dict(key=prefix+key,project=project['title'],title=n['title'],body=n['body'],visual=prefix+'assets/'+n['visual'],actions=[(a,target(t)) for a,t in n['actions']])
            if n.get('auto'):row['auto']=[float(n['auto'][0]),target(n['auto'][1])]
            if n.get('sound'):row['sound']=prefix+'assets/'+n['sound']
            rows.append(row)
    keys={r['key'] for r in rows}
    if len(keys)!=len(rows):raise ValueError('Duplicate scene keys')
    for r in rows:
        targets=[t for _,t in r['actions']]
        if r.get('auto'):
            if r['auto'][0]<=0:raise ValueError(r['key'])
            targets.append(r['auto'][1])
        for t in targets:
            if t not in keys:raise ValueError(r['key']+' → '+t)
        for field in ('visual','sound'):
            if field in r and not (source/r[field]).is_file():raise FileNotFoundError(source/r[field])
    return rows

