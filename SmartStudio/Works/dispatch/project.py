"""Author the delivery desk's eight policies using a single minute-clock model."""
from itertools import product

VENUES = {
    "P": dict(name="인쇄소", item="판화", size=2, receive=12, setup=4, group=25, seats=16),
    "S": dict(name="서가", item="소리 상자", size=1, receive=20, setup=3, group=42, seats=8),
    "M": dict(name="광장", item="모형", size=2, receive=26, setup=5, group=34, seats=24),
}
TRAVEL = {("D","P"):12, ("D","S"):10, ("D","M"):18, ("P","S"):18, ("M","S"):10}
CAPACITY = 3


def clock(minutes):
    return f"{9 + minutes//60:02d}:{minutes%60:02d}"


def load_size(stops):
    return sum(VENUES[k]["size"] for k in stops)


def fits(stops):
    return load_size(stops)<=CAPACITY


def drive(a,b):
    return TRAVEL[a,b] if (a,b) in TRAVEL else TRAVEL[b,a]


def calculate(pair,reverse,extra):
    """Times measured from 09:00. One fixed group per hall; equality is on time."""
    first=(pair,"S") if not reverse else ("S",pair)
    last="M" if pair=="P" else "P"
    events=[]
    now=0
    for stops in [first,(last,)]:
        if not fits(stops): raise ValueError("적재 용량 초과")
        now+=2+load_size(stops)
        depart=now
        origin="D"
        for venue in stops:
            spec=VENUES[venue]
            arrival=now+drive(origin,venue)
            start=max(arrival,spec["receive"])
            ready=start+spec["setup"]+(extra if venue=="S" else 0)
            late=max(0,ready-spec["group"])
            events.append(dict(stop=venue,depart=depart,arrival=arrival,wait=start-arrival,
                               start=start,ready=ready,late=late,guests=0 if late else spec["seats"]))
            origin,now=venue,ready
        now+=drive(origin,"D")
        if len(stops)==2: reload_at=now
    return dict(first=first,last=last,events=events,reload_at=reload_at,finish=now,
                seats=sum(e["guests"] for e in events),groups=sum(e["late"]==0 for e in events))


NODES={}
ART={}
def add(key,title,body,filename,actions):
    NODES[key]=dict(title=title,body=body,visual=filename+".png",actions=actions)

def code(p,r,x):
    return p.lower()+str(r)+str(x)

def venue(k):
    return VENUES[k]["name"]

add("desk","이동 전시 배차실","09:00 창고에 판화·소리 상자·모형이 있다. 3칸 차 한 대로 첫 합적 운행과 두 번째 단독 운행을 편집해 세 곳의 관객 회차에 연결한다. 센터 복귀 시각과 정시에 연결한 인원을 함께 본다.","desk",
    [("배차표 작성","plan_p00"),("차량·도로 자료","roads"),("관객 시간표","groups"),("작품 목록","@home")])
add("roads","차량과 왕복 길",
    f"창고 D에서 {venue('P')} P까지 {drive('D','P')}분, {venue('S')} S까지 {drive('D','S')}분, "
    f"{venue('M')} M까지 {drive('D','M')}분이다. P–S는 {drive('P','S')}분, M–S는 {drive('M','S')}분이고 역방향도 같다. 창고에서 매번 ‘2분＋실은 칸 수’만큼 적재한다.","roads",
    [("관객 시간표","groups"),("배차표 작성","plan_p00"),("배차실 처음","desk")])
add("groups","개장 시각과 세 관객 회차","물건을 받을 담당자가 오기 전에 도착하면 현장에서 기다린다. 설치를 끝낸 시각이 단체 시작 시각과 같아도 정시이며 이후에는 이번 단체를 연결하지 못한다. 늦은 전시도 설치한 뒤 다음 곳으로 간다.","groups",
    [("차량·도로 자료","roads"),("배차표 작성","plan_p00"),("배차실 처음","desk")])
ART.update({k:(k,None) for k in ("desk","roads","groups")})

for pair,reverse,extra in product(("P","M"),(0,1),(0,1)):
    s=code(pair,reverse,extra); others="M" if pair=="P" else "P"
    plan="plan_"+s; packing="packing_"+s
    data=calculate(pair,reverse,extra)
    lead,second=data["first"]; third=data["last"]; a,b,c=data["events"]
    condition="서가 설치 +1분" if extra else "기본 설치"
    preview=f"첫차는 {venue(lead)} → {venue(second)}, 두 번째 차는 {venue(third)}{'으로' if third == 'M' else '로'} 간다. 첫 적재는 3칸이고 두 번째는 2칸이다. 현재 조건은 {condition}이며 출발 확정 전에는 세 항목을 다시 편집할 수 있다."
    add(plan,"출발 전 · 배차표 편집",preview,plan,[("첫 적재 바꾸기",packing),("첫차 순서 뒤집기","plan_"+code(pair,1-reverse,extra)),("서가 1분 조건 전환","plan_"+code(pair,reverse,1-extra)),("출발 확정","leave_"+s)])
    add(packing,"첫 적재 · 바닥 3칸",f"첫차에 함께 보낼 두 상자를 고른다. 판화와 모형은 각각 2칸, 소리 상자는 1칸이다. 적재짝을 바꿔도 큰 상자 먼저 또는 서가 먼저라는 현재 순서 설정은 유지된다.","packing",
        [("판화＋소리", "plan_"+code("P",reverse,extra)),("모형＋소리","plan_"+code("M",reverse,extra)),("판화＋모형","reject_"+s),("현재 배차 유지",plan)])
    if not fits(("P","M")):
        add("reject_"+s,"4칸 요청 · 출발 보류",f"판화와 모형은 합해 {load_size(('P','M'))}칸이므로 3칸 차에 들어가지 않는다. 기존 배차와 시계는 그대로다. 첫 적재를 다시 고르거나 작성 중인 표로 돌아간다.","reject",
            [("적재 다시 고르기",packing),("현재 배차로",plan)])
    add("leave_"+s,"09:05 · 합적차 출발",f"첫 적재 3칸에 준비 2분을 더해 09:05에 창고를 나섰다. {venue(third)}의 큰 상자는 아직 창고에 있다. 이번 운행표는 확정됐고 방문 순서에 따라 도착 기록이 생긴다.","leave_"+s,[("첫 장소 도착 기록","first_"+s)])
    def stop_text(e):
        v=VENUES[e["stop"]]
        group=f"{e['late']}분 늦어 이번 {v['seats']}명 회차를 놓쳤다" if e["late"] else f"정시에 맞춰 {v['seats']}명 회차를 연결했다"
        return f"{clock(e['arrival'])}에 도착해 {e['wait']}분 대기하고 {clock(e['ready'])}에 설치를 끝냈다. 시작 {clock(v['group'])} 기준으로 {group}."
    add("first_"+s,"첫 장소 · "+venue(lead),stop_text(a),"first_"+s,[("두 번째 장소로","second_"+s)])
    add("second_"+s,"합적차 두 번째 · "+venue(second),stop_text(b)+f" 이제 빈 차로 창고에 돌아간다.","second_"+s,[("창고 복귀·재적재","reload_"+s)])
    add("reload_"+s,"창고 복귀 · 단독차 편성",f"{clock(data['reload_at'])}에 창고로 돌아왔다. 남은 {VENUES[third]['item']} 2칸을 싣고 준비해 {clock(c['depart'])}에 나선다. 이미 끝낸 두 장소의 접수 시각은 유지된다.","reload_"+s,[("마지막 장소로","third_"+s)])
    add("third_"+s,"단독차 도착 · "+venue(third),stop_text(c)+" 설치를 마친 뒤 빈 차가 창고로 돌아간다.","third_"+s,[("최종 운행표","result_"+s)])
    add("result_"+s,"배차 결과 · "+condition,f"전시 세 곳을 모두 설치하고 {clock(data['finish'])}에 창고로 돌아왔다. 예정된 48명 중 {data['seats']}명을 {data['groups']}개 단체에 연결했다. 같은 표에서 한 조건만 바꾸고 결과를 비교할 수 있다.","result_"+s,
        [("같은 배차 다시 편집",plan),("운행 기준 살피기","groups"),("배차실 처음","desk"),("작품 목록","@home")])
    for state in ("plan","leave","first","second","reload","third","result"):
        ART[state+"_"+s]=(state,(pair,reverse,extra))
ART.update({k:(k,None) for k in ("packing","reject")})
PROJECT=dict(id="dispatch",title="이동 전시 배차실",brief="전시상자 적재와 방문 순서를 편집해 세 단체의 개장 시각을 맞춘다.",start="desk",nodes=NODES)

def trial(operations,s):
    steps=[]; current="desk"
    for button,target in operations+[(4,"leave_"+s),(1,"first_"+s),(1,"second_"+s),(1,"reload_"+s),(1,"third_"+s),(1,"result_"+s)]:
        steps.append((current,button,target)); current=target
    return steps

WALKTHROUGHS=[]
for p,r,x in product(("P","M"),(0,1),(0,1)):
    ops=[(1,"plan_p00")]
    if p=="M":ops.extend([(1,"packing_p00"),(3,"reject_p00"),(1,"packing_p00"),(2,"plan_m00")])
    if r:ops.append((2,"plan_"+code(p,1,0)))
    if x:ops.append((3,"plan_"+code(p,r,1)))
    WALKTHROUGHS.append(trial(ops,code(p,r,x)))
