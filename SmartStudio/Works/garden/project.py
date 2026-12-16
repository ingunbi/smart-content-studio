"""Rain Garden Desk. Litres in one fictional catchment, with a five-minute clock."""
from itertools import product

SURFACES = {"n": ("일반 포장", 0, 1), "p": ("투수 포장", 90, 3)}
BASINS = {"s": ("동쪽 띠정원", 180, 10, 2), "c": ("중앙 정원", 400, 25, 4)}
STORMS = {"u": ("고른 비", (3,3,3,3)), "f": ("앞집중 비", (7,4,1,0))}
AREA, RELEASE = 100, 60


def validate_storms(storms):
    """Keep the two printed 20-minute trials comparable (pp. 266–271)."""
    for key, (label, depths) in storms.items():
        if len(depths) != 4:
            raise ValueError(f"{label} ({key}) · 5분씩 네 칸이 필요합니다. 입력한 칸 수는 {len(depths)}입니다.")
        if not all(type(n) is int and n >= 0 for n in depths):
            raise ValueError(f"{label} ({key}) · 각 칸은 0 이상의 정수 mm로 적습니다.")
        total = sum(depths)
        if total != 12:
            raise ValueError(f"{label} ({key}) · 합계 {total} mm ({total * AREA} L). 네 칸 합계를 12 mm로 맞추세요. 예시 (6, 4, 2, 0)")


validate_storms(STORMS)


def compute(surface, basin, depths):
    """One step: release old water, infiltrate this rain, fill, spill. All in L."""
    stock=0
    rows=[]
    for depth in depths:
        if depth<0:
            raise ValueError("negative rain depth")
        rain=AREA*depth
        released=min(stock,RELEASE)
        infiltrated=min(rain,SURFACES[surface][1])
        space=BASINS[basin][1]-stock+released
        captured=min(space,rain-infiltrated)
        spill=rain-infiltrated-captured
        after=stock-released+captured
        assert stock+rain==after+infiltrated+released+spill
        rows.append(dict(before=stock,rain=rain,release=released,soil=infiltrated,
                         captured=captured,spill=spill,after=after,out=released+spill))
        stock=after
    return rows


def sums(rows):
    return {**{k:sum(r[k] for r in rows) for k in ("rain","release","soil","spill","out")},
            "after":rows[-1]["after"] if rows else 0}


def land(x,y):
    return SURFACES[x][2]+BASINS[y][3], AREA-BASINS[y][2]


nodes={}
def add(key,title,body,pic,actions,auto=None):
    n=dict(title=title,body=body,visual=pic+".png",actions=list(actions))
    if auto:n["auto"]=auto
    nodes[key]=n


add("arrival","빗물 정원 설계대","10×10 m 광장을 바꿔 비를 흘려보세요. 포장과 정원 배치, 빈터와 예산의 대가를 살피는 교육용 물수지 모형입니다.","garden_arrival",
    [("설계 시작","edit_ns"),("모형 읽기","model")])
add("model","물은 어디로 가나","한 칸은 5분입니다. 앞에 남긴 물을 먼저 천천히 내보내고, 새 비는 침투·저장·넘침으로 나눕니다. 초기 저장은 0 L입니다.","garden_model",
    [("설계 시작","edit_ns"),("입구로","arrival")])
for x,y in product(SURFACES,BASINS):
    d=x+y; edit="edit_"+d
    cost,free=land(x,y);desc=f"{SURFACES[x][0]} · {BASINS[y][0]}. 예산 {cost}점, 행사 여백 {free} m²."
    add(edit,"설계 평면",desc+" 포장 또는 정원 배치를 바꾼 뒤 시험할 비를 고르세요.","garden_plan_"+d,
        [("포장 편집","surface_"+d),("배치 편집","basin_"+d),("강우 시험","weather_"+d),("발주 조건","brief_"+d)])
    add("surface_"+d,"서측 집수 포장",f"서쪽 두 열 전체에서 5분마다 일반 포장은 {SURFACES['n'][1]} L, 투수 포장은 최대 {SURFACES['p'][1]} L가 땅에 스며듭니다. 정원 배치는 그대로입니다.","garden_surface",
        [("일반 포장","edit_n"+y),("투수 포장","edit_p"+y),("선택 유지",edit)])
    add("basin_"+d,"저류 공간의 자리","동쪽 띠정원은 10 m²에 180 L, 중앙 정원은 25 m²에 400 L를 담습니다. 정원을 넓히면 행사 여백이 줄어듭니다. 포장은 그대로입니다.","garden_basin",
        [("동쪽 띠정원","edit_"+x+"s"),("중앙 정원","edit_"+x+"c"),("선택 유지",edit)])
    add("brief_"+d,"두 의뢰의 경계",desc+" 운영팀은 예산 5점 이하·여백 80 m² 이상을 원합니다. 물관리팀은 모형 넘침을 줄이려 합니다. 우선 조건을 골라 설명하세요.","garden_brief",
        [("설계대로",edit),("강우 시험","weather_"+d)])
    add("weather_"+d,"같은 총량, 다른 시간표","두 비 모두 100 m²에 총 12 mm, 1,200 L를 공급합니다. 어느 시각에 많이 오는지 보고 하나를 적용하세요.","garden_weather",
        [("고른 비","sim_"+d+"u1"),("앞집중 비","sim_"+d+"f1"),("설계대로",edit)])
    add("compare_"+d,"같은 설계에 내린 두 비",desc+" 두 표는 각각 빈 정원에서 시작한 독립 시험입니다. 총유출과 넘침을 구분해 읽으세요.","garden_compare_"+d,
        [("고른 비 재생","sim_"+d+"u1"),("앞집중 비 재생","sim_"+d+"f1"),("설계 고치기",edit)])
    for w,(label,depths) in STORMS.items():
        k=d+w
        rows=compute(x,y,depths); totals=sums(rows)
        for i,r in enumerate(rows,1):
            add("sim_"+k+str(i),f"{label}  ·  {(i-1)*5}–{i*5}분",
                f"이번 칸 공급 {r['rain']} L, 침투 {r['soil']} L, 제어 방류 {r['release']} L, 넘침 {r['spill']} L. 칸 끝 저장 {r['after']} L.",
                "garden_tick_"+k+str(i),[("시험 중단",edit)],
                (3.0,("sim_"+k+str(i+1)) if i<4 else "result_"+k))
        add("result_"+k,"20분 시험 결과",
            f"{label}에서 총유출 {totals['out']} L 중 넘침 {totals['spill']} L. 끝 저장 {totals['after']} L와 행사 여백 {free} m²를 함께 검토하세요.","garden_result_"+k,
            [("두 비 비교","compare_"+d),("설계 고치기",edit),("다른 비 시험","sim_"+d+("f" if w=="u" else "u")+"1"),("설계 인계","hand_"+k)])
        add("hand_"+k,"선택 설계 인계도",desc+f" 인계 시험은 {label}. 처음 물 0 L, 종료 20분. 도면과 수지표를 함께 건넵니다.","garden_hand_"+k,
            [("같은 시험","sim_"+k+"1"),("설계대로",edit),("작품 목록","@home")])

PROJECT=dict(id="garden",title="빗물 정원 설계대",brief="가상의 광장에 정원을 배치하고 두 강우의 물수지를 시험합니다.",start="arrival",nodes=nodes)


def play(k):
    sequence=["sim_"+k+str(i) for i in range(1,5)]+["result_"+k]
    return [(a,0,b) for a,b in zip(sequence,sequence[1:])]


WALKTHROUGHS=[
    [("arrival",1,"edit_ns"),("edit_ns",3,"weather_ns"),("weather_ns",1,"sim_nsu1"),*play("nsu"),("result_nsu",4,"hand_nsu")],
    [("arrival",2,"model"),("model",1,"edit_ns"),("edit_ns",1,"surface_ns"),("surface_ns",2,"edit_ps"),
     ("edit_ps",2,"basin_ps"),("basin_ps",2,"edit_pc"),("edit_pc",3,"weather_pc"),("weather_pc",2,"sim_pcf1"),
     ("sim_pcf1",0,"sim_pcf2"),("sim_pcf2",1,"edit_pc"),("edit_pc",3,"weather_pc"),("weather_pc",2,"sim_pcf1"),
     *play("pcf"),("result_pcf",1,"compare_pc"),("compare_pc",1,"sim_pcu1"),*play("pcu"),("result_pcu",4,"hand_pcu")],
]
