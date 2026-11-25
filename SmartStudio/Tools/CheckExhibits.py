"""Check every authored journey before importing the project. Uses standard Python."""
from collections import deque
from pathlib import Path
import runpy
from SceneCatalog import APPLIED, MAIN, gather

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
    if unseen := set(rows) - seen:
        raise ValueError('Unreachable scenes: '+', '.join(sorted(unseen)))
    cases = steps = 0
    for key in (*MAIN, *APPLIED):
        module = runpy.run_path(str(source/key/'project.py'))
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
    print(f'{len(seen)} reachable scenes, {cases} journeys, {steps} transitions')

if __name__ == '__main__':
    project = Path(__file__).resolve().parents[1]
    source = project/'Works'
    check(source if source.is_dir() else project.parent)

