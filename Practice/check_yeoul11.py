"""여울 아케이드 11판 실습 ZIP 선택 검사기. Python 3 표준 라이브러리만 사용합니다.

검사하지 않아도 실습할 수 있습니다. ZIP을 풀거나 실행하지 않습니다.
검사기 옆에 Yeoul11-SHA256SUMS.txt와 받은 ZIP 한두 개를 두고 실행하거나,
명령 뒤에 ZIP 경로를 한 개 또는 두 개 씁니다. 해시 목록은 ZIP 옆에 둬도 됩니다.

    python check_yeoul11.py
    python check_yeoul11.py Yeoul11-Core-UE59.zip
    python check_yeoul11.py Yeoul11-Core-UE59.zip Yeoul11-Advanced-UE59.zip
"""

import configparser
import hashlib
import json
import re
import stat
import sys
import unicodedata
import zipfile
import zlib
from html.parser import HTMLParser
from pathlib import Path, PurePosixPath
from urllib.parse import unquote

HERE = Path(__file__).resolve().parent
OUTER = "Yeoul11-SHA256SUMS.txt"
INNER = "SHA256SUMS.txt"
CORE = "Yeoul11-Core-UE59.zip"
ADV = "Yeoul11-Advanced-UE59.zip"
BOOK = {CORE: ("FogHarbor", "BoltRun", "FoxTrail"),
        ADV: ("TwinRay", "ArtRush", "FloodTown")}
# 프로젝트별 콘텐츠 폴더, 시작 맵, 주요 블루프린트
LEVELS = {
    "FogHarbor": ("G01", "L_Salvage", "BP_Salvage GM_Salvage"),
    "BoltRun": ("G02", "L_Dispatch", "BP_Boot GM_Dispatch WBP_Drive"),
    "FoxTrail": ("G03", "L_Trail", "BP_Fox BP_Ranger WBP_Tracker"),
    "TwinRay": ("G04", "L_Mirrors", "BP_Mirrors GM_Mirrors"),
    "ArtRush": ("G05", "L_ArtRush", "GM_ArtRush PC_ArtRush BP_ArtRush"),
    "FloodTown": ("G06", "L_FloodTown", "GM_FloodTown PC_FloodTown BP_FloodTown"),
}
# 실습용 원본과 편집기에서 사용하는 에셋의 대응
SOURCES = {
    "FogHarbor": [("Art/00", "G00/Art", 3), ("Art/01", "G01/Art", 63)],
    "BoltRun": [("Art/02", "G02/Sounds", 10)],
    "FoxTrail": [("Art/03/G03/Art", "G03/Art", 22)],
    "TwinRay": [("TwinRay/Art", "G04/Art", 81)],
}
RESERVED = re.compile(r"(?i)(?:con|prn|aux|nul|com[1-9¹²³]|lpt[1-9¹²³])(?:\..*)?")
OMIT = {"saved", "intermediate", "binaries", "deriveddatacache", "developers",
        "source", "plugins", ".git", "__macosx"}


def require(ok, message):
    if not ok:
        raise ValueError(message)


def valid_path(name):
    parts = name.split("/")
    for part in parts:
        if (not part or part != part.strip() or part.endswith(".")
                or re.search(r'[\\:*?"<>|\x00-\x1f]', part)
                or RESERVED.fullmatch(part) or part.casefold() in OMIT):
            raise ValueError(f"잘못된 경로 {name!r}")


def manifest(data, label):
    result = {}
    for line_no, line in enumerate(data.decode("utf-8-sig").splitlines(), 1):
        if not line.strip():
            continue
        match = re.fullmatch(r"([0-9a-fA-F]{64}) [ *](.+)", line)
        require(match, f"{label}의 {line_no}번째 줄 형식을 확인하세요.")
        digest, name = match.groups()
        valid_path(name)
        require(name not in result, f"{label}에 중복된 이름이 있습니다. {name}")
        result[name] = digest.lower()
    return result


def check_outer(path):
    index = path.parent / OUTER
    if not index.is_file():
        index = HERE / OUTER
    require(index.is_file(), f"ZIP 또는 검사기 옆에 {OUTER}를 함께 두세요.")
    values = manifest(index.read_bytes(), OUTER)
    require(path.name in values, f"{OUTER}에 {path.name} 항목이 없습니다.")
    sha = hashlib.sha256()
    with path.open("rb") as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            sha.update(block)
    require(sha.hexdigest() == values[path.name],
            f"ZIP의 SHA-256이 다릅니다. 같은 배포본의 ZIP과 {OUTER}를 다시 받아 주세요.")


def check_zip(path):
    with zipfile.ZipFile(path) as archive:
        infos = archive.infolist()
        require(len(infos) <= 4096 and sum(i.file_size for i in infos) <= 256 * 1024**2,
                "예상보다 파일 수 또는 압축 해제 용량이 큽니다.")
        seen, files = set(), set()
        for info in infos:
            name = info.filename
            require(name == info.orig_filename, f"잘못된 ZIP 이름 {info.orig_filename!r}")
            require(not stat.S_ISLNK(info.external_attr >> 16), f"링크가 들어 있습니다. {name}")
            item = name[:-1] if info.is_dir() else name
            valid_path(item)
            key = unicodedata.normalize("NFC", item).casefold()
            require(key not in seen, f"중복 경로 {item}")
            seen.add(key)
            if not info.is_dir():
                require(info.file_size > 0, f"빈 파일 {name}")
                files.add(name)
        for name in files:
            for parent in PurePosixPath(name).parents:
                require(str(parent) not in files, f"파일과 폴더 경로가 겹칩니다. {name}")
        bad = archive.testzip()
        require(bad is None, f"ZIP CRC 오류 {bad}")
        require(INNER in files, f"ZIP 안에 {INNER}가 없습니다.")
        values = manifest(archive.read(INNER), INNER)
        extra = (files - {INNER}) ^ set(values)
        if extra:
            raise ValueError(f"ZIP과 {INNER}의 파일 목록이 다릅니다. {min(extra)}")
        data = {}
        for name, expected in values.items():
            raw = archive.read(name)
            require(hashlib.sha256(raw).hexdigest() == expected, f"내부 SHA-256 불일치 {name}")
            if name.endswith((".umap", ".uasset")):
                require(raw.startswith(b"\xc1\x83\x2a\x9e"), f"언리얼 에셋 형식 오류 {name}")
            elif name.endswith(".jpg"):
                require(raw.startswith(b"\xff\xd8\xff") and raw.endswith(b"\xff\xd9"), f"사진 형식 오류 {name}")
            elif name.endswith(".png"):
                require(raw.startswith(b"\x89PNG\r\n\x1a\n"), f"그림 형식 오류 {name}")
            elif name.endswith(".wav"):
                require(raw.startswith(b"RIFF") and raw[8:12] == b"WAVE", f"소리 형식 오류 {name}")
            data[name] = raw
        return data


def need(data, *paths):
    for name in paths:
        require(name in data, f"필수 파일이 없습니다. {name}")


def text_file(data, name):
    need(data, name)
    text = data[name].decode("utf-8-sig")
    require(text.strip(), f"안내 내용이 없습니다. {name}")
    return text


class Links(HTMLParser):
    def __init__(self):
        super().__init__()
        self.ids, self.urls = set(), []

    def handle_starttag(self, tag, attrs):
        attrs = dict(attrs)
        if attrs.get("id"):
            self.ids.add(attrs["id"])
        for key in ("href", "src"):
            if attrs.get(key):
                self.urls.append(attrs[key])


def check_link(data, name, url):
    if url.startswith(("https://", "http://", "#")):
        return
    dest = unquote(url.split("#", 1)[0])
    # HTML can refer back to Graphs from Art/01. Never accept ".." in ZIP entry names.
    parts = list(PurePosixPath(name).parent.parts)
    for item in dest.split("/"):
        if item == "..":
            require(parts, f"실습 폴더 밖을 가리킵니다. {name}")
            parts.pop()
        else:
            valid_path(item)
            parts.append(item)
    need(data, "/".join(parts))


def check_html(data, name):
    page = Links()
    page.feed(text_file(data, name))
    page.close()
    require(page.ids, f"연결표에 항목이 없습니다. {name}")
    for url in page.urls:
        if url.startswith("#"):
            require(unquote(url[1:]) in page.ids, f"연결표에 없는 항목 {name}{url}")
        else:
            check_link(data, name, url)


def check_sources(data, project):
    for source, target, minimum in SOURCES.get(project, ()):
        root = f"{project}/Content/{target}"
        originals = {n for n in data if str(PurePosixPath(n).parent) == source and
                     n.endswith((".wav", ".png", ".uasset"))}
        converted = {n for n in data if n.startswith(root + "/") and n.endswith(".uasset")}
        require(len(originals) >= minimum, f"원본 파일이 부족합니다. {source}")
        require(len(originals) == len(converted), f"원본과 에셋 수가 다릅니다. {source}")
        for name in sorted(originals):
            stem = PurePosixPath(name).stem
            target_name = f"{root}/{stem}.uasset"
            need(data, target_name)
            if name.endswith(".uasset"):
                require(data[name] == data[target_name], f"원본과 예제 에셋이 다릅니다. {name}")
            else:
                kind = b"SoundWave" if name.endswith(".wav") else b"Texture2D"
                require(kind in data[target_name], f"원본과 에셋 종류가 다릅니다. {name}")


def check_starters(data):
    """Verify the two editable environments independently of the finished projects."""
    steps = "Graphs/단계별_실습.html"
    check_html(data, steps)
    for label, project, subdir, number, meshes in (
            ("02", "BoltRun", "Paint", 23, 727), ("03", "FoxTrail", "Art", 22, 28)):
        group, level, logic = LEVELS[project]
        root = f"Art/{label}/{group}/"
        final = f"{project}/Content/{group}/"
        parts = {n[len(final):] for n in data if n.startswith(final + subdir + "/")
                 and n.endswith(".uasset")}
        require(len(parts) == number, f"{project}의 {subdir} 부품 수를 확인하세요.")
        name = root + level + ".umap"
        need(data, name, *(root + n for n in sorted(parts)))
        expected = {name} | {root + n for n in parts}
        actual = {n for n in data if n.startswith("Art/" + label + "/")
                  and n.endswith((".umap", ".uasset"))}
        require(actual == expected, f"준비 레벨의 에셋 목록을 확인하세요. {root}")
        raw = data[name]
        require(f"/Game/{group}/{level}".encode() in raw, f"준비 레벨의 내부 경로가 다릅니다. {name}")
        require(not any(b.encode() in raw for b in logic.split()),
                f"준비 레벨에 완성 블루프린트가 연결되어 있습니다. {name}")
        require(raw.count(b"PersistentLevel.StaticMeshActor_") == meshes,
                f"준비 레벨의 도형 수를 확인하세요. {name}")
        for part in parts:
            internal = f"/Game/{group}/{part[:-7]}".encode()
            require(internal in data[root + part], f"부품의 내부 경로가 다릅니다. {root}{part}")
        if label == "02":
            require(b"DeliveryCamera" in raw and b"CameraActor" in raw and b"ForwardShadingPriority" in raw,
                    f"준비 레벨에서 배송 카메라를 찾을 수 없습니다. {name}")
        else:
            require(b"Cube" in raw and b"Grade" in raw and b"SM_Pawprints" in raw,
                    f"숲의 충돌 상자와 배경을 확인하세요. {name}")


def check_project(data, name, advanced):
    folder, level, blueprints = LEVELS[name]
    descriptor = f"{name}/{name}.uproject"
    project = json.loads(text_file(data, descriptor))
    require(isinstance(project, dict) and project.get("EngineAssociation") == "5.9"
            and not project.get("Modules"), f"5.9 블루프린트 프로젝트가 아닙니다. {descriptor}")
    config = name + "/Config/"
    need(data, config + "DefaultGame.ini", config + "DefaultInput.ini")
    ini = configparser.ConfigParser(interpolation=None, strict=False)
    ini.read_string(text_file(data, config + "DefaultEngine.ini"), source=name)
    section = "/Script/EngineSettings.GameMapsSettings"
    expected = f"/Game/{folder}/{level}"
    for key in ("GameDefaultMap", "EditorStartupMap"):
        value = ini.get(section, key, fallback="")
        require(value in (expected, expected + "." + level),
                f"{name}의 {key} 설정을 확인하세요. 기본 맵은 {expected}입니다.")
    game = text_file(data, config + "DefaultGame.ini")
    require(re.search(r"(?m)^ProjectName\s*=\s*" + re.escape(name) + r"\s*$", game)
            and f'FilePath="{expected}"' in game, f"{name}의 DefaultGame.ini에서 프로젝트 이름과 맵을 확인하세요.")
    root = f"{name}/Content/{folder}/"
    for part in [level + ".umap"] + [bp + ".uasset" for bp in blueprints.split()]:
        file = root + part
        need(data, file)
        package = "/Game/" + folder + "/" + PurePosixPath(part).stem
        require(package.encode("ascii") in data[file], f"내부 에셋 경로가 다릅니다. {file}")
    if name in ("ArtRush", "FloodTown"):
        mode = f"/Game/{folder}/GM_{name}.GM_{name}_C"
        require(ini.get(section, "GlobalDefaultGameMode", fallback="") == mode,
                f"{name}의 기본 게임 모드를 확인하세요.")
        need(data, root + "FX/Win.uasset", root + "FX/Error.uasset")
        art = ("Stage1", "Work1_0", "Work5_1") if name == "ArtRush" else ("Canal", "Dike", "Valley")
        need(data, *(root + "Art/" + a + ".uasset" for a in art))
    if advanced:
        guide = name + "/Guide/README.md"
        body = text_file(data, guide)
        require(name + ".uproject" in body and level in body, f"안내서의 프로젝트와 레벨 이름을 확인하세요. {guide}")
        links = re.findall(r"\]\(([^)]+)\)", body)
        require(any(url.startswith("images/") for url in links), f"편집기 그림이 없습니다. {guide}")
        for url in links:
            check_link(data, guide, url)
    check_sources(data, name)


def inspect(path):
    require(path.name in BOOK, f"공식 파일명을 확인하세요. {CORE} 또는 {ADV}")
    require(path.is_file(), f"ZIP을 찾지 못했습니다. {path}")
    check_outer(path)
    data = check_zip(path)
    projects = BOOK[path.name]
    require("ThirdPartyNotices/NanumGothic-OFL.txt" in data, "서체 안내 파일이 없습니다.")
    roots = set(projects) | {"ThirdPartyNotices"} | ({"Graphs", "Art"} if path.name == CORE else set())
    for name in data:
        if name == "먼저_읽기.txt":
            continue
        root, _, item = name.partition("/")
        require(root in roots and item and name.endswith((".uproject", ".ini", ".uasset", ".umap",
                                                         ".md", ".png", ".jpg", ".wav", ".html", ".txt")),
                f"예상과 다른 실습 자료 경로 {name}")
        if item.startswith("Content/"):
            allowed = {LEVELS[root][0]} if root in LEVELS else set()
            if root == "FogHarbor":
                allowed.add("G00")
            require(item.split("/")[1] in allowed, f"작품 번호와 다른 콘텐츠 경로 {name}")
    expected = {f"{p}/{p}.uproject" for p in projects}
    require({f for f in data if f.endswith(".uproject")} == expected,
            "프로젝트 세 개의 폴더와 파일 이름을 확인하세요.")
    first = text_file(data, "먼저_읽기.txt")
    for project in projects:
        require(f"{project}/{project}.uproject" in first, f"먼저_읽기.txt에 {project} 경로가 없습니다.")
        check_project(data, project, path.name == ADV)
    if path.name == CORE:
        check_starters(data)
        need(data, "Art/02/Scenes/FirstImpact.png", "Art/03/Scenes/Shutter.png",
             "Art/03/Scenes/Watch.png", "Art/02/Scenes/FirstSteeringInput.png",
             "Graphs/Steps/02-stage128.jpg")
        need(data, "FogHarbor/Content/G00/L_Pier.umap", "FogHarbor/Content/G00/BP_Pier.uasset",
             "FogHarbor/Content/G00/GM_Pier.uasset", "BoltRun/Content/G02/Paint/MI_Track.uasset",
             "BoltRun/Content/G02/Paint/MI_Mint.uasset", "Art/00/T00_Boat.png",
             "Art/00/T00_Pier.png", "Art/00/T00_Arrive.png", "Art/01/T01_Boat.png",
             "Art/02/Motor.wav", "Art/03/G03/Art/SM_FoxBody.uasset",
             "Graphs/00/bp00_start.png", "Graphs/01/bp01_start.png")
        for name in ("Art/01/연결표.html", "Art/02/BoltRun_연결표.html", "Art/03/조립과_핀배선.html"):
            check_html(data, name)
    else:
        check_html(data, "TwinRay/Guide/연결표.html")
    return len(data) + 1


def main(args):
    if args in (["-h"], ["--help"]):
        print(__doc__)
        return 0
    paths = [Path(a) for a in args] if args else [HERE / n for n in BOOK if (HERE / n).is_file()]
    if not paths:
        print(f"검사기 옆에 ZIP을 놓거나 경로를 지정하세요.\n{CORE}\n{ADV}")
        return 2
    if len(paths) > 2 or len({p.name for p in paths}) != len(paths):
        print("서로 다른 실습 ZIP을 한 개 또는 두 개 지정하세요.")
        return 2
    errors = 0
    for path in paths:
        try:
            count = inspect(path)
        except (zipfile.BadZipFile, zipfile.LargeZipFile, EOFError, zlib.error, RuntimeError):
            errors += 1
            print(f"확인 필요 | {path.name} | 압축 파일을 끝까지 읽을 수 없습니다. ZIP을 다시 받아 주세요.")
        except (UnicodeError, json.JSONDecodeError, configparser.Error):
            errors += 1
            print(f"확인 필요 | {path.name} | 프로젝트 설정 또는 목록의 형식과 문자 인코딩을 확인하세요.")
        except (OSError, ValueError) as error:
            errors += 1
            print(f"확인 필요 | {path.name} | {error}")
        else:
            print(f"정상 | {path.name} | 파일 {count}개 · 외부 및 내부 SHA-256 · ZIP CRC")
            for project in BOOK[path.name]:
                folder, level, _ = LEVELS[project]
                print(f"  {project} · UE 5.9 · /Game/{folder}/{level}")
    if not errors:
        print("시작 맵, 필수 에셋, 안내와 실습 자료를 확인했습니다. 실제 플레이는 검사하지 않습니다.")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
