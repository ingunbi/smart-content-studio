"""The Night Opening: a complete three-cut show, edited in three independent tracks."""
from itertools import product

ORDER = {"f": ("door", "relief", "window"), "r": ("window", "relief", "door")}
NAMES = {"door": "문턱", "relief": "부조", "window": "청색 창"}
CAPTIONS = {"door": "[왼편에서 두 걸음]", "relief": "[돌 표면을 가볍게 두드리는 소리]", "window": "[창가에서 맑은 울림]"}
LIGHT = {"a": "작품 강조", "b": "주변광 유지"}
TIMING = {"s": "소리와 함께", "l": "1.25초 뒤"}
nodes = {}


def put(key, title, body, image, actions, auto=None, sound=None):
    node = dict(title=title, body=body, visual=image+".png", actions=list(actions))
    if auto:
        node["auto"] = auto
    if sound:
        node["sound"] = sound+".wav"
    nodes[key] = node


def variant(o, light, caption):
    k=o+light+caption
    timeline="edit_"+k
    route=ORDER[o]
    names=" → ".join(NAMES[n] for n in route)
    image="timeline_"+k
    put(timeline, "편집대", f"{names} · {LIGHT[light]} · 효과음 자막 {TIMING[caption]}. 한 트랙씩 고치거나 이 상태로 상영하세요.", image,
        [("컷 순서", "order_"+k), ("조명", "light_"+k), ("자막 시점", "caption_"+k), ("12초 상영", "p_"+k+"_00")])
    put("order_"+k, "컷 순서", "문턱에서 만나 창가에서 헤어질까요? 창을 먼저 보고 입구의 발자국으로 돌아갈까요? 부조는 두 편집 모두 가운데에 남습니다.", "order",
        [("문턱부터", "edit_f"+light+caption), ("창부터", "edit_r"+light+caption), ("선택 유지",timeline)])
    put("light_"+k, "조명", "같은 부조의 옆 벽과 받침대를 비교하세요. 세 컷의 형태와 위치는 같고, 주변부에 남는 빛이 달라집니다.", "light_compare",
        [("작품 강조", "edit_"+o+"a"+caption), ("주변광 유지", "edit_"+o+"b"+caption), ("선택 유지",timeline)])
    put("caption_"+k, "자막 시점", "각 컷에서 효과음이 시작될 때 자막을 보이거나 1.25초 뒤에 보입니다. 한 번 나타난 자막은 그 컷이 끝날 때까지 남습니다.", "caption_compare",
        [("소리와 함께", "edit_"+o+light+"s"), ("1.25초 뒤", "edit_"+o+light+"l"), ("선택 유지",timeline)])
    for i,art in enumerate(route):
        for phase,seconds in enumerate((1.25,2.75)):
            next_key=("p_"+k+f"_{i}1" if phase==0 else
                      "p_"+k+f"_{i+1}0" if i<2 else "review_"+k)
            caption_on = phase==1 or caption=="s"
            picture="frame_"+art+"_"+light+("_cap" if caption_on else "_bare")
            put("p_"+k+f"_{i}{phase}", f"상영  {i+1} / 3   ·   {NAMES[art]}",
                "상영을 멈추면 선택한 편집을 보관한 채 편집대로 돌아갑니다.", picture,
                [("상영 취소",timeline)], (seconds,next_key), art if phase==0 else None)
    put("review_"+k, "상영을 마쳤습니다", f"첫 컷은 {NAMES[route[0]]}, 마지막 컷은 {NAMES[route[-1]]}입니다. 한 조건만 바꿔 다시 보거나, 지금 본 편집의 큐시트를 인계하세요.", image,
        [("큐시트 인계","hand_"+k),("다시 편집",timeline),
         ("조명 바꿔 상영","p_"+o+("b" if light=="a" else "a")+caption+"_00"),
         ("자막 바꿔 상영","p_"+o+light+("l" if caption=="s" else "s")+"_00")])
    put("hand_"+k, "야간 개관 · 상영 큐시트", f"{names}. 조명은 {LIGHT[light]}, 효과음 자막은 {TIMING[caption]}. 화면의 초 단위 큐시트를 운영자에게 전달합니다.", "sheet_"+k,
        [("이 편집 재상영","p_"+k+"_00"),("편집대로",timeline),("프로젝트 목록","@home")])


put("foyer","야간 개관 연출실","폐관 뒤 세 장면을 이어, 마지막 관객에게 건넬 12초 상영을 만드세요. 컷 순서와 조명, 효과음 자막의 시점을 편집합니다.","foyer",
    [("편집대로","edit_fas"),("소재 살펴보기","crate")])
put("crate","세 개의 원본 컷","문턱·부조·청색 창에는 각기 다른 효과음이 있습니다. 같은 그림을 두 조명으로 비추고, 같은 음원에 다른 시각의 자막을 올릴 수 있습니다.","crate",
    [("편집대로","edit_fas"),("입구로","foyer")])
for o,l,c in product(ORDER,LIGHT,TIMING):
    variant(o,l,c)

PROJECT = dict(id="show", title="야간 개관 연출실", brief="문턱·부조·청색 창을 편집해 12초 야간 전시 상영본을 인계합니다.", start="foyer", nodes=nodes)


def full_play(k):
    ids=["p_"+k+f"_{i}{j}" for i in range(3) for j in range(2)]+["review_"+k]
    return [(a,0,b) for a,b in zip(ids,ids[1:])]


WALKTHROUGHS = [
    [("foyer",1,"edit_fas"),("edit_fas",4,"p_fas_00"),*full_play("fas"),("review_fas",1,"hand_fas")],
    [("foyer",2,"crate"),("crate",1,"edit_fas"),("edit_fas",1,"order_fas"),
     ("order_fas",2,"edit_ras"),("edit_ras",2,"light_ras"),("light_ras",2,"edit_rbs"),
     ("edit_rbs",3,"caption_rbs"),("caption_rbs",2,"edit_rbl"),("edit_rbl",4,"p_rbl_00"),
     ("p_rbl_00",0,"p_rbl_01"),("p_rbl_01",1,"edit_rbl"),("edit_rbl",4,"p_rbl_00"),*full_play("rbl"),
     ("review_rbl",4,"p_rbs_00"),*full_play("rbs"),("review_rbs",1,"hand_rbs")],
]
