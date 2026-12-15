"""A small two-source linear-light poster workshop; no host or engine-specific imports."""
from itertools import product

BASE = (.025, .035, .050)
AMBER = (.64, .16, .025)
BLUE = (.02, .32, .62)
GAINS = (.25, .85)
INKS = {"white":(255,255,255),"navy":(21,35,46)}
FORMATS = {"invite":"공연 초청장","sign":"야간 안내판"}
KNOBS = ("호박빛 세기","푸른빛 세기","겹침 위치")
RECIPES = ["".join(bits) for bits in product("01", repeat=3)]

def flipped(k, i):
    return k[:i]+("0" if k[i]=="1" else "1")+k[i+1:]

def encode(v):
    v=max(0.0,min(1.0,v))
    return round(255*(12.92*v if v<=.0031308 else 1.055*v**(1/2.4)-.055))

def decode(n):
    c=n/255
    return c/12.92 if c<=.04045 else ((c+.055)/1.055)**2.4

def mix(k, amber=True, blue=True):
    a,b=GAINS[int(k[0])]*amber, GAINS[int(k[1])]*blue
    return tuple(encode(base+a*warm+b*cool) for base,warm,cool in zip(BASE,AMBER,BLUE))

def center(k):
    return mix(k,True,k[2]=="1")

def lum(rgb):
    return sum(c*decode(n) for c,n in zip((.2126,.7152,.0722),rgb))

def ratio(a,b):
    lo,hi=sorted((lum(a),lum(b)))
    return (hi+.05)/(lo+.05)

def hx(channels):
    return "#" + "".join(f"{x:02X}" for x in channels)

def settings(k):
    return f"호박 {GAINS[int(k[0])]:.2f} · 파랑 {GAINS[int(k[1])]:.2f} · "+("겹침" if k[2]=="1" else "벌림")

def pg(t,b,image,*buttons):
    return dict(title=t,body=b,visual=image+".png",actions=list(buttons))

def poster(k,f,ink): return f"proof_{k}_{f}_{ink}"

N={}
N["desk"]=pg("색을 만드는 인쇄 전 작업대","두 광원으로 포스터를 만든다. A를 보관하고 한 조건만 바꾼 B를 옆에 놓아 어떤 색과 글씨가 남는지 비교하자. 최종판을 게시한 뒤에도 편집을 다시 열 수 있다.","light-cover",
              ("혼합 시작","edit_000"),("측정 위치 보기","measure"),("의뢰 두 건","brief"))
N["measure"]=pg("측정점과 글씨 띠","판의 가로·세로 절반에 있는 점에서 합성색을 읽는다. 글씨 뒤의 단색 띠에는 그 점의 RGB를 그대로 복제한다. 세기는 교육용 상대 계수이며 실제 조도계 눈금이 아니다.","light-measure",("혼합 시작","edit_000"),("작업대로","desk"))
N["brief"]=pg("다른 곳에 걸릴 두 판","‘겹빛 음악회’ 초청장은 제목과 일시를 묶고, ‘야간 출입구’ 안내판은 화살표와 입구 이름을 먼저 읽게 한다. 두 판 모두 안내 문구와 그 바탕의 대비비 4.5 이상을 이 공방의 게시 기준으로 삼는다.","light-cover",("시안 만들기","edit_000"),("측정 방법","measure"),("작업대로","desk"))

for k in RECIPES:
    N["edit_"+k]=pg("광원 편집대",f"{settings(k)}. 중앙색은 {hx(center(k))}이다. 같은 조절을 다시 누르면 이전 세기나 위치로 돌아간다.","light-edit-"+k,
        *[(KNOBS[i]+" 전환","edit_"+flipped(k,i)) for i in range(3)],("A로 보관·비교","hold_"+k))
    N["hold_"+k]=pg("A 보관 · B의 변경 선택",f"A의 레시피는 {settings(k)}이다. B에서 어떤 한 항목을 바꿀지 골라 두 시안을 같은 크기로 살펴보자.","light-edit-"+k,
        *[(KNOBS[i]+"만 변경",f"compare_{k}_{i}") for i in range(3)],("A 편집 복귀","edit_"+k))
    for i in range(3):
        b=flipped(k,i)
        msg= ("중앙색은 같아도 오른쪽 빛의 면이 달라진다." if center(k)==center(b)
              else "두 중앙색의 차이는 아래 RGB 표기에서도 확인할 수 있다.")
        N[f"compare_{k}_{i}"]=pg(f"A와 B · {KNOBS[i]}",f"A {hx(center(k))}, B {hx(center(b))}. {msg} B를 원하는 판형에 적용하거나 다른 변경을 시험한다.",f"light-compare-{k}-{i}",
            ("B로 공연 초청장",poster(b,"invite","white")),("B로 야간 안내판",poster(b,"sign","white")),("다른 한 항목 시험","hold_"+k),("B를 편집대로","edit_"+b))
    for f,form in FORMATS.items():
        for ink_name,text_rgb in INKS.items():
            id=poster(k,f,ink_name); c=ratio(center(k),text_rgb); passed=c>=4.5
            ink="흰색" if ink_name=="white" else "짙은 남색"
            other="navy" if ink_name=="white" else "white"
            display=f"light-{f}-{k}-{ink_name}"
            result=("published_" if passed else "revise_")+id
            N[id]=pg(form+" · 교정쇄",f"{settings(k)}. 판독 띠 {hx(center(k))} 위에 {ink} 글씨 {hx(text_rgb)}를 놓았다. 대비비 {c:.2f}:1을 보고 게시하거나 글씨를 바꿀 수 있다.",display,
                ("글씨색 전환",poster(k,f,other)),("이 판 게시 요청",result),("광원 다시 편집","edit_"+k),("다른 판형",poster(k,"sign" if f=="invite" else "invite",ink_name)))
            if passed:
                N[result]=pg(form+" · 게시됨",f"{settings(k)}의 배경에 {ink} 글씨를 사용한 판을 게시했다. 가운데 띠의 대비비는 {c:.2f}:1이다. 이 레시피를 편집대로 가져가 다른 조건도 시험할 수 있다.",display,
                    ("이 판 다시 편집",id),("레시피로 돌아가기","edit_"+k),("새 작업","desk"),("작품 목록","@home"))
            else:
                N[result]=pg("게시 보류 · 글씨 띠 교정",f"글씨와 단색 띠의 대비가 {c:.2f}:1이라 이 공방의 4.5:1 기준에 못 미친다. 현재 포스터를 보존한 채 글씨색만 바꾸거나 광원 배합부터 다시 정할 수 있다.",display,
                    ("다른 글씨색 시험",poster(k,f,other)),("광원 배합 수정","edit_"+k),("교정쇄로",id))

PROJECT=dict(id="light",title="빛 혼합 공방",brief="두 빛의 세기와 배치를 편집하고 공연 초청장·야간 안내판을 만든다.",start="desk",nodes=N)

def walk(slots):
    at="desk"; steps=[]
    for s in slots:
        dst=N[at]["actions"][s-1][1];steps.append((at,s,dst));at=dst
    return steps

WALKTHROUGHS=[
    walk([1,4,2,1,2,4]),
    walk([1,1,2,4,3,2,2,1,2,4]),
    walk([3,1,4,1,4,3,4,2,1,1,2,1]),
]
