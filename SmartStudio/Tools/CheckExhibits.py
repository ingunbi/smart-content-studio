"""Check each journey and screen before import. Custom light plates use Pillow."""
from collections import deque
from hashlib import sha256
from math import isclose
from pathlib import Path
import runpy
import json
import re
from SceneCatalog import APPLIED, MAIN, gather


def light_samples(module):
    """The center alone cannot distinguish 000 from 010. Also sample blue."""
    nodes = module['PROJECT']['nodes']

    def picture(scene, name):
        current = nodes.get(scene, {}).get('visual')
        if current != name:
            raise ValueError(f'light/{scene} · 연결할 그림은 {name}입니다. 현재 값 {current}')
        return name

    for number in range(8):
        recipe = f'{number:03b}'
        center = module['center'](recipe)
        blue = module['mix'](recipe, False, True)
        edit = picture('edit_'+recipe, f'light-edit-{recipe}.png')
        picture('hold_'+recipe, edit)
        yield edit, {(443, 383): center, (699, 383): blue}
        for form in ('invite', 'sign'):
            for ink in ('white', 'navy'):
                color = module['INKS'][ink]
                scene = f'proof_{recipe}_{form}_{ink}'
                proof = picture(scene, f'light-{form}-{recipe}-{ink}.png')
                passed = module['ratio'](center, color) >= 4.5
                picture(('published_' if passed else 'revise_') + scene, proof)
                # Use the solid rule or arrow, away from anti-aliased type.
                mark = (500, 550) if form == 'invite' else (500, 498)
                yield proof, {(59, 447): center, (690, 320): center,
                              (690, 395): color, (513, 301): blue, mark: color}


def original_digest(directory, samples):
    """Bind all 40 original PNGs to their filenames, coordinates and RGB values."""
    fingerprint = sha256()
    for name, points in samples:
        fingerprint.update(name.encode('ascii'))
        for (x, y), rgb in points.items():
            fingerprint.update(x.to_bytes(2, 'big') + y.to_bytes(2, 'big') + bytes(rgb))
        fingerprint.update(sha256((directory/name).read_bytes()).digest())
    return fingerprint.hexdigest()


def check_light_images(directory, module):
    samples = list(light_samples(module))
    try:
        from PIL import Image
    except ImportError:
        # An untouched download can be verified even on a clean Python install.
        if original_digest(directory, samples) == '79510f673561b1e7b1398506f3cce7a8c315f29e62dce28bbac2b2d78535da3a':
            return
        raise ValueError('빛 도판이나 배합이 원본과 다릅니다. 일반 터미널에서 '
                         'python -m pip install Pillow 실행 후 다시 검사하세요. '
                         '에디터 안에는 설치할 필요가 없습니다.') from None
    for name, points in samples:
        try:
            with Image.open(directory/name) as original:
                if original.size != (1280, 720):
                    raise ValueError(f'{name} · 원본 크기 1280×720을 확인하세요.')
                image = original.convert('RGB')
        except OSError as exc:
            raise ValueError(f'{name} · 그림을 읽지 못했습니다. Works/light에서 '
                             'python make_assets.py로 그림을 다시 만드세요.') from exc
        for point, expected in points.items():
            actual = image.getpixel(point)
            if actual != tuple(expected):
                raise ValueError(f'{name} · {point}의 RGB는 {expected}여야 합니다. 현재 {actual}. '
                                 '182·193쪽을 참고해 Works/light에서 python make_assets.py로 '
                                 '그림을 다시 만들고 검사하세요.')


def check_exercises(key, module):
    """Check button meanings independently of the journeys and their counts."""
    nodes = module['PROJECT']['nodes']

    def buttons(scene, *expected):
        actions = nodes.get(scene, {}).get('actions', [])
        for slot, destination in enumerate(expected, 1):
            actual = actions[slot-1][1] if slot <= len(actions) else '(없음)'
            if actual != destination:
                raise ValueError(f'{key}/{scene}의 {slot}번 목적지는 {destination}입니다. 현재 값 {actual}')

    if key == 'archive':
        # Follow button 1 on both maps and on the front of the photo (pp. 45–48).
        buttons('map', 'map_sheet')
        buttons('map_sheet', 'map')
        buttons('photo', 'reverse')

    if key == 'robot':
        # pp. 84–87 check the SmartStudio routes before starting the independent exercise.
        # Missing actions become empty labels and Next = -1 in the remaining slots.
        expected_actions = {
            'a_manifest': [('서측 W 지정', 'a_fixed'), ('동측 E 지정', 'a_wrong')],
            'a_wrong': [('꼬리표 다시 읽기', 'a_manifest')],
            'a_fixed': [('빈 차 출발', 'a_test_mid'), ('먼저 시료 적재', 'a_load_denied')],
            'a_loaded': [('서측 접수대로 운반', 'a_carry')],
        }
        for scene, expected in expected_actions.items():
            actions = nodes.get(scene, {}).get('actions', [])
            if len(actions) != len(expected):
                raise ValueError(f'robot/{scene}의 버튼은 {len(expected)}개입니다. '
                                 f'현재 {len(actions)}개입니다. 나머지 칸은 비워 두세요.')
            for slot, (label, target) in enumerate(expected, 1):
                text, dest = actions[slot-1]
                if dest != target:
                    # Match the intentional wiring error shown on p. 103.
                    raise ValueError(f'robot/{scene}, input {slot}: {dest} instead of {target}')
                if text != label:
                    raise ValueError(f'robot/{scene}의 {slot}번 버튼 글자는 ‘{label}’입니다. 현재 값은 ‘{text}’입니다.')

    if key == 'robot' and 'c_hold' in nodes:
        # The printed route returns to dispatch without reopening the receipt.
        buttons('c_denied', 'c_check')
        buttons('c_check', 'c_match')
        buttons('c_match', 'c_signed')
        buttons('c_signed', 'c_duplicate', 'dispatch')
        buttons('c_duplicate', 'c_signed', 'dispatch')

    if key == 'show':
        # A sound plays when the cut begins, never a second time at the caption.
        for order in module['ORDER']:
            for light in module['LIGHT']:
                for cue in module['TIMING']:
                    for i in range(3):
                        stem = f'p_{order}{light}{cue}_{i}'
                        a, b = nodes[stem+'0'], nodes[stem+'1']
                        if not a.get('sound') or b.get('sound'):
                            raise ValueError(f"show/{stem}0에만 음원을 둡니다. {stem}1은 비우세요 (145쪽).")
                        first, last = a.get('auto'), b.get('auto')
                        if not first or not last or not isclose(first[0]+last[0], 4.0, rel_tol=0, abs_tol=1e-9):
                            raise ValueError(f"show/{stem}0과 {stem}1의 시간 합계는 한 컷당 4초입니다 (157쪽).")
        if 'ticket_in' in nodes:
            for scene, picture, sound in [
                ('ticket_in', 'ticket_empty.png', None),
                ('ticket_hit', 'ticket_cap.png', 'ticket_click.wav'),
                ('ticket_hold', 'ticket_done.png', None),
                ('ticket_end', 'ticket_done.png', None)
            ]:
                row = nodes[scene]
                if row.get('visual') != picture or row.get('sound') != sound:
                    audio = sound or '없음'
                    raise ValueError(f"show/{scene}의 그림은 {picture}, 음원은 {audio}입니다 (150쪽).")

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
    # Unreal's object paths are case-insensitive. Check names before import.
    names = {}
    for row in rows.values():
        for field in ('visual', 'sound'):
            if field not in row:
                continue
            file = Path(row[field])
            name = re.sub('[^A-Za-z0-9_]', '_', file.stem)
            key = (file.parts[0].casefold(), name.casefold())
            if names.setdefault(key, file) != file:
                raise ValueError(f"UE 에셋 이름 {name}이 겹칩니다. {names[key]}와 {file} 중 하나의 파일명과 참조를 바꾸세요.")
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
        if key == 'light':
            check_light_images(source/key/'assets', module)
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
    descriptor = project/'SmartStudio.uproject'
    if descriptor.exists():
        version = json.loads(descriptor.read_text(encoding='utf-8-sig')).get('EngineAssociation', '')
        if re.fullmatch(r'\d+\.\d+(?:\.\d+)?', version) and version.split('.')[:2] != ['5', '9']:
            print(f'안내: 현재 프로젝트는 UE {version}용입니다. 이 책의 실습은 UE 5.9용 SmartStudio-UE5.9-Source.zip에서 확인했습니다.')
    source = project/'Works'
    check(source if source.is_dir() else project.parent)

