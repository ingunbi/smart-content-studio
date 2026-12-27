"""Check each journey and screen before import. Custom light plates use Pillow."""
from collections import deque
from hashlib import sha256
from itertools import product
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


def check_show(module, buttons):
    """Follow both phases of each cut, including the unplayed variants."""
    nodes = module['PROJECT']['nodes']
    buttons('foyer', 'edit_fas')
    for order, light, cue in product(module['ORDER'], module['LIGHT'], module['TIMING']):
        variant = order + light + cue
        edit = 'edit_' + variant
        play = 'p_' + variant + '_'
        buttons(edit, 'order_'+variant, 'light_'+variant, 'caption_'+variant, play+'00')
        buttons('order_'+variant, 'edit_f'+light+cue, 'edit_r'+light+cue, edit)
        buttons('light_'+variant, 'edit_'+order+'a'+cue, 'edit_'+order+'b'+cue, edit)
        buttons('caption_'+variant, 'edit_'+order+light+'s', 'edit_'+order+light+'l', edit)
        previous_sound = None
        for i, art in enumerate(module['ORDER'][order]):
            stem = play + str(i)
            following = play+str(i+1)+'0' if i < 2 else 'review_'+variant
            for phase, target in [('0', stem+'1'), ('1', following)]:
                scene = stem + phase
                row = nodes[scene]
                buttons(scene, edit)
                timer = row.get('auto')
                if not timer or timer[1] != target:
                    raise ValueError(f'show/{scene}의 자동 전환 목적지는 {target}입니다 (145쪽).')
                caption = 'cap' if phase == '1' or cue == 's' else 'bare'
                picture = f'frame_{art}_{light}_{caption}.png'
                if row['visual'] != picture:
                    raise ValueError(f"show/{scene} · 자막과 조명을 확인하세요. 그림은 {picture}입니다. "
                                     f"현재 값 {row['visual']} (139·145쪽).")
            a, b = nodes[stem+'0'], nodes[stem+'1']
            sound = a.get('sound')
            if not sound or b.get('sound'):
                raise ValueError(f"show/{stem}0에만 음원을 둡니다. {stem}1은 비우세요 (145쪽).")
            # Keep custom WAVs. Catch a stock cue assigned to the wrong work,
            # or the replacement for the first window repeated on the relief.
            if (Path(sound).stem in module['NAMES'] and sound != art+'.wav') or sound == previous_sound:
                raise ValueError(f"show/{stem}0 · {module['NAMES'][art]}의 음원을 확인하세요. "
                                 f"기본값은 {art}.wav입니다. 현재 값 {sound} (145쪽).")
            previous_sound = sound
            if not isclose(a['auto'][0]+b['auto'][0], 4.0, rel_tol=0, abs_tol=1e-9):
                raise ValueError(f"show/{stem}0과 {stem}1의 시간 합계는 한 컷당 4초입니다 (157쪽).")
            # The cue sheet can be retimed (p. 157). All cuts of the same
            # delayed-caption edit must agree on when the caption appears.
            delay = nodes[play+'00']['auto'][0]
            if cue == 'l' and not isclose(a['auto'][0], delay, rel_tol=0, abs_tol=1e-9):
                raise ValueError(f"show/{stem}0 · 첫 컷 자막은 {delay:g}초 뒤입니다. "
                                 f"{play}00과 {stem}0의 자막 시점을 맞추세요 (145·157쪽).")


def check_dispatch(module, buttons):
    """Recheck each itinerary against the current venue and road settings."""
    nodes = module['PROJECT']['nodes']
    venues = module['VENUES']
    buttons('desk', 'plan_p00')
    for pair, reverse, extra in product(('P', 'M'), (0, 1), (0, 1)):
        suffix = f'{pair.lower()}{reverse}{extra}'
        plan, packing, result = (name + '_' + suffix for name in ('plan', 'packing', 'result'))
        # Result 1 keeps the exact plan, 3 resets to the desk (pp. 214–216).
        buttons(result, plan, 'groups', 'desk', '@home')
        buttons(plan, packing, f'plan_{pair.lower()}{1-reverse}{extra}',
                f'plan_{pair.lower()}{reverse}{1-extra}', 'leave_'+suffix)
        buttons(packing, f'plan_p{reverse}{extra}', f'plan_m{reverse}{extra}', 'reject_'+suffix, plan)
        buttons('reject_'+suffix, packing, plan)
        # Use the load and travel rules, not fixed answers from the table.
        first = ('S', pair) if reverse else (pair, 'S')
        last = 'M' if pair == 'P' else 'P'
        minutes = seats = groups = 0
        for stops in (first, (last,)):
            minutes += 2 + sum(venues[k]['size'] for k in stops)
            origin = 'D'
            for stop in stops:
                spec = venues[stop]
                minutes += module['drive'](origin, stop)
                minutes = max(minutes, spec['receive']) + spec['setup'] + (extra if stop == 'S' else 0)
                if minutes <= spec['group']:
                    seats += spec['seats']
                    groups += 1
                origin = stop
            minutes += module['drive'](origin, 'D')
        finish = f'{9 + minutes//60:02d}:{minutes%60:02d}'
        body = nodes[result]['body']
        if (finish not in body or not re.search(rf'(?<!\d){seats}\s*명(?!\s*중)', body)
                or not re.search(rf'(?<!\d){groups}\s*개\s*단체', body)):
            raise ValueError(f'dispatch/{result} · 복귀 {finish}, 연결 {seats}명, {groups}개 단체입니다. '
                             '서가 설치 시간과 결과 문장을 확인하세요 (214·216쪽).')


def check_garden(module, buttons):
    """Keep the rain, surface and basin through replay, cancellation and handoff."""
    nodes = module['PROJECT']['nodes']
    for x, y in product(module['SURFACES'], module['BASINS']):
        design = x + y
        edit = 'edit_'+design
        buttons(edit, 'surface_'+design, 'basin_'+design, 'weather_'+design, 'brief_'+design)
        buttons('surface_'+design, 'edit_n'+y, 'edit_p'+y, edit)
        buttons('basin_'+design, 'edit_'+x+'s', 'edit_'+x+'c', edit)
        for menu in ('weather_', 'compare_'):
            buttons(menu+design, 'sim_'+design+'u1', 'sim_'+design+'f1', edit)
        for rain, other in (('u', 'f'), ('f', 'u')):
            trial = design+rain
            result, hand = 'result_'+trial, 'hand_'+trial
            buttons(result, 'compare_'+design, edit, 'sim_'+design+other+'1', hand)
            buttons(hand, 'sim_'+trial+'1', edit, '@home')
            if trial != 'pcf' and any(dest.startswith('lab_') for _, dest in nodes[hand]['actions']):
                raise ValueError(f'garden/{hand} · 잔류수 실험은 hand_pcf에서만 엽니다 (266쪽).')
            for i in range(1, 5):
                scene = 'sim_'+trial+str(i)
                buttons(scene, edit)
                timer = nodes[scene].get('auto')
                target = 'sim_'+trial+str(i+1) if i < 4 else result
                if not timer or timer[1] != target:
                    raise ValueError(f'garden/{scene}의 자동 전환 목적지는 {target}입니다 (269쪽).')


def check_dry_step(source):
    """Catch a misplaced p. 263 test even before the optional lab is attached."""
    path = source/'garden'/'after_rain_lab.py'
    if not path.is_file():
        return
    try:
        lab = runpy.run_path(str(path))
    except ImportError as exc:
        if exc.name != 'after_rain_lab':
            raise
        raise ValueError('garden/after_rain_lab.py · 263쪽의 from after_rain_lab import dry_step과 '
                         '네 assert를 Works/garden/check_dry.py로 옮기세요.') from None
    for stock, request, limit in [(290, 0, 60), (290, 260, 60), (35, 260, 60), (0, 260, 60)]:
        draw = min(stock, request)
        release = min(stock - draw, limit)
        expected = (draw, release, stock - draw - release)
        actual = lab['dry_step'](stock, request, limit)
        if actual != expected:
            raise ValueError(f'garden/after_rain_lab.py · dry_step({stock}, {request}, {limit})의 '
                             f'기대값은 {expected}입니다. 현재 값 {actual} (263쪽).')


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
        # pp. 78, 88. Overwriting W does not read the sensor. Testing the
        # drive does not skip the clear-zone check, even after a retry.
        buttons('dispatch', 'a_start', 'b_start')
        buttons('b_start', 'b_ticket', 'b_sensor')
        buttons('b_ticket', 'b_compare', 'b_overwrite')
        buttons('b_overwrite', 'b_compare')
        buttons('a_start', 'a_drive', 'a_clear', 'a_repeat')
        buttons('a_repeat', 'a_drive')
        buttons('a_drive', 'a_both', 'a_motor')
        buttons('a_both', 'a_manifest')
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
        check_show(module, buttons)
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

    if key == 'dispatch':
        check_dispatch(module, buttons)
    if key == 'garden':
        check_garden(module, buttons)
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
    check_dry_step(source)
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
            for index, step in enumerate(route, 1):
                if not isinstance(step, (tuple, list)) or len(step) != 3 or type(step[1]) is not int:
                    raise ValueError(f'{key} · WALKTHROUGHS {n}번 경로의 {index}번째 기록을 '
                                     '(출발 키, 정수 번호, 도착 키)로 적으세요 (282쪽).')
                origin, slot, expected = step
                if scene != origin:
                    raise ValueError(f'{key}, route {n}: expected to start at {origin}, standing at {scene}')
                node = work['nodes'][origin]
                if slot == 0:
                    if not node.get('auto'):
                        raise ValueError(f'{key}/{origin} · WALKTHROUGHS의 0은 자동 전환입니다. '
                                         '이 장면에는 자동 전환이 없습니다 (282쪽).')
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

