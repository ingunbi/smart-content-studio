"""Optional authoring exercise. Plain Python for records, Pillow for its two plates."""
from pathlib import Path
import runpy


HERE = Path(__file__).resolve().parent
OPTIONS = {"hold": (0, "저장 유지"), "draw": (260, "청소통 인계")}


def dry_step(stock, requested, limit):
    if min(stock, requested, limit) < 0:
        raise ValueError("stock, request and outlet must be nonnegative")
    draw = min(stock, requested)
    release = min(stock - draw, limit)
    return draw, release, stock - draw - release


def cases(data):
    rows = data["compute"]("p", "c", data["STORMS"]["f"][1])
    original = data["sums"](rows)
    records = {}
    for key, (requested, label) in OPTIONS.items():
        draw, release, end = dry_step(original["after"], requested, data["RELEASE"])
        accounted = original["soil"] + original["out"] + draw + release + end
        assert accounted == original["rain"]
        records[key] = dict(label=label, start=original["after"], draw=draw, release=release,
                            end=end, out=original["out"]+release, rain=original["rain"])
    return records


def attach(nodes, data):
    """Call explicitly at end of the reader's local project.py copy."""
    records = cases(data)
    entry = nodes["hand_pcf"]["actions"]
    extra = ("잔류수 실험", "lab_after")
    if extra not in entry:
        if len(entry) >= 4:
            raise ValueError("No spare action in hand_pcf")
        entry.append(extra)
    nodes["lab_after"] = dict(title="비가 그친 뒤 5분", body="20분 후부터 새 비는 0 L입니다. "
        "제어 방류 전에 별도 청소통으로 물을 옮길지 정하세요.", visual="garden_hand_pcf.png",
        actions=[(r["label"], "lab_"+k) for k,r in records.items()]+[("20분 인계도", "hand_pcf")])
    for key, r in records.items():
        nodes["lab_"+key] = dict(title="25분 인계 · " + r["label"],
            body=f"청소통 인계 {r['draw']} L, 추가 방류 {r['release']} L, 끝 저장 {r['end']} L. "
                 f"25분 누적 총유출 {r['out']} L.",
            visual="garden_lab_"+key+".png", actions=[("다른 선택", "lab_after"),
                ("20분 인계도", "hand_pcf"), ("작품 목록", "@home")])


def draw_plates(records, directory):
    from PIL import Image, ImageDraw, ImageFont

    font_dirs = [HERE.parent / "fonts"] + [p / "assets/fonts" for p in HERE.parents]
    fonts = next(p for p in font_dirs if (p / "NanumGothic-Regular.ttf").is_file())
    directory.mkdir(parents=True, exist_ok=True)
    for key, r in records.items():
        im = Image.new("RGB", (1280,720), "#f0f2e9")
        d = ImageDraw.Draw(im)
        def label(x, y, value, size, colour="#233e37", bold=False):
            font = "NanumGothic-Bold.ttf" if bold else "NanumGothic-Regular.ttf"
            d.text((x,y), value, font=ImageFont.truetype(str(fonts/font), size), fill=colour, anchor="lt")
        d.rectangle((0, 0, 1280, 106), fill="#264a42")
        label(43, 28, "25분 인계    "+r["label"], 43, "white", True)
        label(47, 145, f"20분 저장 {r['start']} L에서 출발한 마른 구간", 31)
        channels = [("청소통", "draw", "#93502e"), ("추가 방류", "release", "#2d6484"), ("끝 저장", "end", "#527047")]
        for i,(name,field,colour) in enumerate(channels):
            y = 254 + i*101
            label(53, y, name, 28)
            d.rectangle((310, y, 1010, y+32), fill="#d1dbd1")
            if r["start"] and r[field]:
                d.rectangle((310,y,310 + round(700*r[field]/r["start"]),y+32), fill=colour)
            label(1060, y, f"{r[field]} L", 28, colour, True)
        label(52, 595, f"25분 누적 총유출  {r['out']} L", 34, "#2d6484", True)
        label(52, 663, "청소통에 옮긴 물은 별도 인계로 기록한다.", 22)
        im.save(directory / ("garden_lab_"+key+".png"))


if __name__ == "__main__":
    values = cases(runpy.run_path(str(HERE/"project.py")))
    draw_plates(values, HERE/"assets")
    for k,r in values.items():
        print(k, r)
    helper = runpy.run_path(str(HERE.parents[1]/"Tools"/"PlateInputs.py"))
    helper["record"](HERE/"assets", "after_rain", values)
