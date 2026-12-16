"""Check every authored journey before importing the project. Uses standard Python."""
from collections import deque
from math import isclose
from pathlib import Path
import runpy
from SceneCatalog import APPLIED, MAIN, gather


def check_exercises(key, module):
    """Check button meanings independently of the journeys and their counts."""
    nodes = module['PROJECT']['nodes']

    def buttons(scene, *expected):
        actions = nodes.get(scene, {}).get('actions', [])
        for slot, destination in enumerate(expected, 1):
            actual = actions[slot-1][1] if slot <= len(actions) else '(없음)'
            if actual != destination:
                raise ValueError(f'{key}/{scene}의 {slot}번 목적지는 {destination}입니다. 현재 값 {actual}')

    if key == 'robot' and 'c_hold' in nodes:
        # The printed route returns to dispatch without reopening the receipt.
        buttons('c_denied', 'c_check')
        buttons('c_check', 'c_match')
        buttons('c_match', 'c_signed')
        buttons('c_signed', 'c_duplicate', 'dispatch')
        buttons('c_duplicate', 'c_signed', 'dispatch')

    if key == 'show' and 'ticket_in' in nodes:
        durations = [float(nodes[k]['auto'][0]) for k in ('ticket_in', 'ticket_hit', 'ticket_hold')]
        total = sum(durations)
        if not isclose(total, 5.0, rel_tol=0, abs_tol=1e-9):
            raise ValueError(f'show/ticket_in · 검인 컷 세 구간의 합계는 5초입니다. 현재 {total:g}초. '
                             '151쪽에서 ticket_in과 ticket_hold의 시간을 함께 확인하세요.')

    if key != 'light':
        return

    # The project's walk() reads its own button destinations, so it cannot
    # distinguish a valid key for the wrong recipe. Derive B from A here.
    buttons('desk', 'edit_000', 'measure', 'brief')
    buttons('measure', 'edit_000', 'desk')
    buttons('brief', 'edit_000', 'measure', 'desk')
    for number in range(8):
        a = f'{number:03b}'
        # The three switches flip the amber, blue and overlap bits respectively.
        variants = [f'{number ^ mask:03b}' for mask in (4, 2, 1)]
        buttons('edit_'+a, *('edit_'+b for b in variants), 'hold_'+a)
        buttons('hold_'+a, *(f'compare_{a}_{i}' for i in range(3)), 'edit_'+a)
        for i, b in enumerate(variants):
            buttons(f'compare_{a}_{i}', f'proof_{b}_invite_white', f'proof_{b}_sign_white',
                    'hold_'+a, 'edit_'+b)

        # The gains and ink colors change on pp. 188–189. Recompute the verdict.
        center = module['center'](a)
        for form, other in (('invite', 'sign'), ('sign', 'invite')):
            for ink, alternate in (('white', 'navy'), ('navy', 'white')):
                proof = f'proof_{a}_{form}_{ink}'
                recolored = f'proof_{a}_{form}_{alternate}'
                passed = module['ratio'](center, module['INKS'][ink]) >= 4.5
                result = ('published_' if passed else 'revise_') + proof
                buttons(proof, recolored, result, 'edit_'+a, f'proof_{a}_{other}_{ink}')
                if passed:
                    buttons(result, proof, 'edit_'+a, 'desk', '@home')
                else:
                    buttons(result, recolored, 'edit_'+a, proof)


def check(source):
    rows = {row['key']: row for row in gather(source)}
    seen = {'home'}
    queue = deque(['home'])
    while queue:
        row = rows[queue.popleft()]
        destinations = [target for _, target in row['actions']]
        if 'auto' in row:
            destinations.append(row['auto'][1])
        for target in destinations:
            if target not in seen:
                seen.add(target)
                queue.append(target)
    cases = steps = 0
    for key in (*MAIN, *APPLIED):
        module = runpy.run_path(str(source/key/'project.py'))
        check_exercises(key, module)
        work = module['PROJECT']
        for n, route in enumerate(module['WALKTHROUGHS'], 1):
            scene = work['start']
            for origin, slot, expected in route:
                node = work['nodes'][origin]
                if scene != origin:
                    raise ValueError(f'{key}, route {n}: expected to start at {origin}, standing at {scene}')
                if slot == 0:
                    actual = node['auto'][1]
                elif 1 <= slot <= len(node['actions']):
                    actual = node['actions'][slot-1][1]
                else:
                    raise ValueError(f'{key}/{origin}: no such button {slot}')
                if actual != expected:
                    raise ValueError(f'{key}/{origin}, input {slot}: {actual} instead of {expected}')
                steps += 1
                scene = actual
            cases += 1
    if unseen := set(rows) - seen:
        raise ValueError('Unreachable scenes: '+', '.join(sorted(unseen)))
    print(f'{len(seen)} reachable scenes, {cases} journeys, {steps} transitions')

if __name__ == '__main__':
    project = Path(__file__).resolve().parents[1]
    source = project/'Works'
    check(source if source.is_dir() else project.parent)

