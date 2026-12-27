"""Compile authored screen names to a single, validated catalog. Standard Python only."""
import runpy
from itertools import product
from math import isfinite
from pathlib import Path
MAIN=('archive','robot','show')
APPLIED=('light','dispatch','garden')

def check_handoff(dispatch):
    """The optional p. 228 exercise changes text, not travel or routes."""
    nodes = dispatch['PROJECT']['nodes']
    if 'HANDOFF_DUE' not in dispatch:
        if any('재대여 약속' in row['body'] for row in nodes.values()):
            raise ValueError('dispatch · 228쪽의 HANDOFF_DUE를 설정한 다음 결과 문장을 만드세요.')
        return
    due = dispatch['HANDOFF_DUE']
    for args in product(('P', 'M'), (0, 1), (0, 1)):
        key = 'result_' + dispatch['code'](*args)
        trip = dispatch['calculate'](*args)
        finish = trip['finish']
        if finish > due:
            expected = f'재대여 약속보다 {finish-due}분 늦게 반납한다.'
        elif finish < due:
            expected = f'재대여 약속까지 {due-finish}분 여유가 있다.'
        else:
            expected = '재대여 약속 시각에 정확히 맞춰 반납한다.'
        body = nodes.get(key, {}).get('body', '')
        clock = dispatch['clock']
        if clock(finish) not in body or expected not in body:
            raise ValueError(f'dispatch/{key} · 복귀 {clock(finish)}, 약속 {clock(due)}. '
                             f'결과에 “{expected}”가 있어야 합니다. '
                             '228쪽의 remaining = HANDOFF_DUE - finish와 반납 문구를 확인하세요.')


def check_after_rain(garden):
    """Verify both branches from the same 20-minute record (pp. 266–267)."""
    nodes = garden['PROJECT']['nodes']
    entry = nodes['hand_pcf']['actions']
    if not (any(k.startswith('lab_') for k in nodes) or
            any(label == '잔류수 실험' or dest.startswith('lab_') for label, dest in entry)):
        return

    def route(key, *targets):
        actual = [dest for _, dest in nodes.get(key, {}).get('actions', [])]
        for slot, target in enumerate(targets, 1):
            saved = actual[slot-1] if slot <= len(actual) else '(없음)'
            if saved != target:
                raise ValueError(f'garden/{key} · {slot}번 목적지를 {target}로 지정하세요. '
                                 f'현재 값 {saved}. 266쪽과 after_rain_lab.py를 확인하세요.')
        if len(actual) > len(targets):
            raise ValueError(f'garden/{key} · 266쪽의 버튼 {len(targets)}개만 남기세요.')

    route('hand_pcf', 'sim_pcf1', 'edit_pc', '@home', 'lab_after')
    route('lab_after', 'lab_hold', 'lab_draw', 'hand_pcf')
    lab = runpy.run_path(str(Path(garden['__file__']).with_name('after_rain_lab.py')))
    total = garden['sums'](garden['compute']('p', 'c', garden['STORMS']['f'][1]))
    for branch in ('hold', 'draw'):
        key = 'lab_' + branch
        route(key, 'lab_after', 'hand_pcf', '@home')
        # Recalculate independently. Changes to the rain or request are valid.
        requested = 0 if branch == 'hold' else lab['OPTIONS']['draw'][0]
        draw = min(total['after'], requested)
        remaining = total['after'] - draw
        released = min(garden['RELEASE'], remaining)
        result = nodes[key]
        image = 'garden_' + key + '.png'
        expected = (f'청소통 인계 {draw} L', f'추가 방류 {released} L',
                    f'끝 저장 {remaining-released} L', f'총유출 {total["out"]+released} L')
        if result.get('visual') != image or not all(s in result['body'] for s in expected):
            raise ValueError(f'garden/{key} · 그림은 {image}, 결과는 {", ".join(expected)}입니다. '
                             '266~267쪽의 두 결과와 after_rain_lab.py를 확인하세요.')


def gather(source):
    source=Path(source)
    modules = {key: runpy.run_path(str(source/key/'project.py')) for key in (*MAIN,*APPLIED)}
    data = [module['PROJECT'] for module in modules.values()]
    plates = runpy.run_path(str(Path(__file__).with_name('PlateInputs.py')))
    plates['verify'](source, modules)
    check_handoff(modules['dispatch'])
    check_after_rain(modules['garden'])
    assert tuple(p['id'] for p in data)==MAIN+APPLIED
    # The optional L-04 exercise adds a branch that the original journeys do not traverse.
    archive = data[0]['nodes']
    if 'ledger' in archive or any('L-04' in text for text,_ in archive['desk']['actions']):
        for origin, slot, expected in (
            ('desk',4,'ledger'), ('ledger',2,'ledger_fix'), ('ledger_fix',1,'ledger'),
            ('ledger',1,'ledger_draft'), ('ledger_draft',1,'ledger_end'), ('ledger_end',2,'desk'),
            ('ledger',3,'desk'), ('ledger_draft',2,'ledger'), ('ledger_end',1,'ledger'),
            ('ledger_end',3,'@home')
        ):
            buttons = archive.get(origin, {}).get('actions', [])
            actual = buttons[slot-1][1] if len(buttons) >= slot else '(없음)'
            if actual != expected:
                raise ValueError(f'L-04 · archive/{origin}의 {slot}번 목적지는 {expected}입니다. 현재 값 {actual}')
    def check_button(work, nodes, origin, slot, expected):
        buttons = nodes.get(origin, {}).get('actions', [])
        actual = buttons[slot-1][1] if len(buttons) >= slot else '(없음)'
        if actual != expected:
            raise ValueError(f'{work}/{origin}의 {slot}번 목적지는 {expected}입니다. 현재 값 {actual}')

    # The two maps use the same caption in different button slots (p. 51).
    check_button('archive', archive, 'map', 4, 'pick_m')
    check_button('archive', archive, 'map_sheet', 3, 'pick_m')
    robot = data[1]['nodes']
    jobs = [i for i, (label, dest) in enumerate(robot['dispatch']['actions'], 1)
            if dest == 'c_hold' or label == '31번 수령 점검']
    if jobs or 'c_hold' in robot:
        if jobs != [3]:
            raise ValueError('robot/dispatch · 3번에 31번 수령 점검이 한 번만 있어야 합니다. 111쪽 코드를 확인하세요.')
        check_button('robot', robot, 'dispatch', 3, 'c_hold')
        check_button('robot', robot, 'c_hold', 1, 'c_check')
        check_button('robot', robot, 'c_hold', 2, 'c_denied')
    show = data[2]['nodes']
    foyer = show['foyer']['actions']
    entries = [i for i, (label, dest) in enumerate(foyer, 1)
               if dest == 'ticket_in' or label == '검인 컷 시사']
    if entries or any(key.startswith('ticket_') for key in show):
        if entries != [3]:
            raise ValueError('show/foyer · 3번에 검인 컷 시사가 한 번만 있어야 합니다. 150쪽 코드 중복과 누락을 확인하세요.')
        check_button('show', show, 'foyer', 3, 'ticket_in')
        for key, next_key in (('ticket_in','ticket_hit'), ('ticket_hit','ticket_hold'),
                              ('ticket_hold','ticket_end')):
            check_button('show', show, key, 1, 'foyer')
            timer = show[key].get('auto')
            if not timer or timer[1] != next_key:
                raise ValueError(f'show/{key}의 자동 전환 목적지는 {next_key}입니다.')
        check_button('show', show, 'ticket_end', 1, 'ticket_in')
        check_button('show', show, 'ticket_end', 2, 'foyer')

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
            if not isfinite(r['auto'][0]) or r['auto'][0] <= 0:
                raise ValueError(f"{r['key']} · 자동 전환 시간은 0보다 큰 유한한 초 단위 값으로 적으세요.")
            targets.append(r['auto'][1])
        for t in targets:
            if t not in keys:raise ValueError(r['key']+' → '+t)
        for field in ('visual','sound'):
            if field in r and not (source/r[field]).is_file():raise FileNotFoundError(source/r[field])
    return rows

