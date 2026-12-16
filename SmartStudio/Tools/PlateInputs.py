"""Record only the settings used to draw each set of plates. No imaging imports."""
import json
from pathlib import Path
import runpy


def inputs(group, data):
    if group == "light":
        names = "BASE AMBER BLUE GAINS INKS"
    elif group == "dispatch":
        return dict(venues=data["VENUES"], travel=sorted(data["TRAVEL"].items()))
    elif group == "garden":
        names = "SURFACES BASINS STORMS AREA RELEASE"
    elif group == "after_rain":
        return data
    else:
        raise ValueError(group)
    return {name: data[name] for name in names.split()}


def record(directory, group, data):
    path = Path(directory) / (group + "_inputs.json")
    path.write_text(json.dumps(inputs(group, data), ensure_ascii=False, indent=2) + "\n",
                    encoding="utf-8")


def check(directory, group, data, script):
    path = directory / "assets" / (group + "_inputs.json")
    try:
        actual = json.loads(path.read_text(encoding="utf-8"))
    except (FileNotFoundError, json.JSONDecodeError, UnicodeError):
        actual = None
    expected = json.loads(json.dumps(inputs(group, data)))
    if actual != expected:
        raise ValueError(f"도판을 만든 조건을 확인하세요. Works/{directory.name}에서 "
                         f"python {script} 실행 후 다시 검사하세요.")


def verify(source, modules):
    check(source/"light", "light", modules["light"], "make_assets.py")
    check(source/"dispatch", "dispatch", modules["dispatch"], "art.py")
    garden = modules["garden"]
    check(source/"garden", "garden", garden, "make_media.py")
    if "lab_after" in garden["PROJECT"]["nodes"]:
        lab = runpy.run_path(str(source/"garden"/"after_rain_lab.py"))
        check(source/"garden", "after_rain", lab["cases"](garden), "after_rain_lab.py")
