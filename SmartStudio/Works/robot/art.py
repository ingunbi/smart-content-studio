"""Draw the original floor plans and laboratory instruments used in this workshop."""
from pathlib import Path
from functools import lru_cache
from PIL import Image, ImageDraw, ImageFont
from project import NODES

OUT=Path(__file__).parent/"assets"
OUT.mkdir(exist_ok=True)
INK="#102733"; PAPER="#F1F4EB"; WHITE="#FFFFFF"; DIM="#556A6B"; GRID="#DAE2D9"
BLUE="#007C98"; GOLD="#D48B0D"; RUST="#AF4534"; LIME="#197065"; DARK="#123641"

@lru_cache(None)
def font(size,bold=False,mono=False):
    file="consolab.ttf" if mono else ("malgunbd.ttf" if bold else "malgun.ttf")
    return ImageFont.truetype("C:/Windows/Fonts/"+file,size)

def words(d,x,y,s,size=24,fill=INK,bold=False,anc="lt",mono=False):
    d.text((x,y),s,font=font(size,bold,mono),fill=fill,anchor=anc)

def rounded(d,box,fill,outline=None,r=15,w=2):
    d.rounded_rectangle(box,r,fill=fill,outline=outline,width=w)

def arrow(d,x1,x2,y,fill):
    s=1 if x2>x1 else -1
    d.line((x1,y,x2-s*6,y),fill=fill,width=6)
    d.polygon([(x2,y),(x2-s*15,y-9),(x2-s*15,y+9)],fill=fill)

def sample(d,x,y,case):
    col=BLUE if case=="a" else GOLD
    if case=="a": d.ellipse((x-19,y-19,x+19,y+19),fill=col,outline=INK,width=2)
    else: d.polygon([(x,y-23),(x+23,y),(x,y+23),(x-23,y)],fill=col,outline=INK,width=2)
    words(d,x,y,"17" if case=="a" else "24",19,WHITE if case=="a" else INK,True,"mm",True)

def robot(d,x,y,case,cargo=False):
    for yy in (y-24,y+18):
        for xx in (x-28,x+9):
            rounded(d,(xx,yy,xx+20,yy+8),INK,r=3)
    rounded(d,(x-38,y-22,x+38,y+22),"#9CBAB9",INK,9,3)
    d.line((x-33,y-14,x-33,y+14),fill=BLUE,width=5)
    if cargo: sample(d,x+3,y,case)
    else: words(d,x+1,y,"R7",22,INK,True,"mm",True)

def crate(d,x,y,small=False):
    w,h=(26,18) if small else (36,24)
    rounded(d,(x-w,y-h,x+w,y+h),"#92A3A2",INK,3)
    d.line((x-w+4,y-h+4,x+w-4,y+h-4),fill=DIM,width=2)
    d.line((x-w+4,y+h-4,x+w-4,y-h+4),fill=DIM,width=2)

def image(key,title):
    im=Image.new("RGB",(1280,720),PAPER); d=ImageDraw.Draw(im)
    case=key[0] if key!="dispatch" else None
    suffix=key.split("_",1)[-1]
    color=BLUE if case=="a" else GOLD
    d.rectangle((0,0,1280,105),fill=DARK)
    tag="정비소" if not case else ("시료 17" if case=="a" else "시료 24")
    rounded(d,(37,30,170,75),WHITE,r=6)
    words(d,104,52,tag,24,INK,True,"mm")
    words(d,195,50,title,37,WHITE,True,"lm")
    words(d,1236,53,"R7 / W—E",24,"#BCD4D0",True,"rm",True)
    rounded(d,(32,125,942,612),WHITE,GRID,14)
    rounded(d,(960,125,1248,612),"#DFE9E3",GRID,14)
    words(d,54,147,"운반 구역  /  위에서 본 배치",23,DIM,True)
    words(d,982,146,"현장 기록",24,INK,True)
    # Orthogonal tape edge, docking lines, receiving bin and loading shelf.
    for x in range(56,929,22): d.line((x,210,x,567),fill="#F1F3EE",width=1)
    for y in range(210,568,22): d.line((54,y,921,y),fill="#F1F3EE",width=1)
    d.rectangle((80,383,889,469),fill="#E0E8E3",outline="#849E9C",width=3)
    for x in range(90,883,32): d.line((x,426,x+15,426),fill=WHITE,width=3)
    for x,station in [(160,"W"),(479,"M"),(818,"E")]:
        d.line((x,376,x,475),fill=INK,width=4 if station!="M" else 2)
        words(d,x,498,station,30,INK,True,"mm",True)
    words(d,160,530,"서측 도킹",21,DIM,True,"mm")
    words(d,479,530,"중앙 표식",21,DIM,True,"mm")
    words(d,818,530,"동측 도킹",21,DIM,True,"mm")
    for x,name in [(160,"접수함"),(818,"시료 선반")]:
        rounded(d,(x-72,245,x+72,309),"#E5ECEA",DIM,7)
        d.line((x-51,296,x+51,296),fill=DIM,width=2)
        words(d,x,224,name,22,INK,True,"mm")
    stowed=case=="b" and suffix in {"cleared","plate","rearmed","test_mid","test_w","ready","loaded","carry","at_w","done"}
    occupied=case=="b" and not stowed
    plate=case=="b" and suffix=="plate"
    if case=="b":
        d.rectangle((595,250,693,306),fill="#EBE9E0")
        for xx in range(595,691,13):
            for yy in (250,306): d.line((xx,yy,min(xx+7,693),yy),fill=DIM,width=2)
        for yy in range(250,306,13):
            for xx in (595,693): d.line((xx,yy,xx,min(yy+7,306)),fill=DIM,width=2)
        words(d,644,227,"함 보관칸",19,DIM,True,"mm")
        crate(d,644,278,True) if stowed else crate(d,702,425,True)
        if plate: d.rectangle((739,402,747,449),fill=WHITE,outline=INK,width=3)
    if key in ("b_object","b_sensor","b_plate"):
        rounded(d,(260,213,562,339),"#F4F0E4","#8B8E77",9,2)
        words(d,277,226,"차 앞면에서 본 출발 구역",17,DIM,True)
        xx=385 if plate else 344
        d.line((xx,292,515,292),fill=INK,width=2)
        d.rectangle((510,270,524,310),fill=BLUE)
        if plate: d.rectangle((xx-9,267,xx,311),fill=WHITE,outline=INK,width=2)
        else: crate(d,xx-26,287,True)
        words(d,(xx+510)//2,312,"40 cm" if plate else "55 cm",20,RUST,True,"mm",True)
    if key in ("a_manifest","a_wrong","a_fixed","b_ticket"):
        tag="17" if case=="a" else "24"
        rounded(d,(280,219,545,320),"#FFF3CC","#A38E51",7)
        words(d,297,235,"봉인 꼬리표  /  "+tag,19,DIM,True)
        words(d,297,279,"수령 장소    W",25,INK,True,"lm")
    pos={"test_mid":479,"test_w":160,"carry":479,"at_w":160,"done":160}.get(suffix,818)
    cargo=suffix in {"loaded","carry","at_w"}
    if case:
        if suffix=="done": sample(d,160,277,case)
        elif not cargo: sample(d,818,277,case)
    if suffix in ("test_mid","carry"):
        arrow(d,784,531,356,color)
    elif suffix=="ready":
        arrow(d,185,770,356,LIME)
    elif suffix in ("test_w","at_w","done"):
        arrow(d,458,205,356,color)
    elif suffix=="drive":
        arrow(d,814,721,352,BLUE); arrow(d,721,814,370,DIM)
        words(d,612,352,"점검선 왕복",20,BLUE,True,"mm")
    robot(d,pos,426,case,cargo)
    post={"fixed","test_mid","test_w","ready","loaded","carry","at_w","done"}
    route="E → W" if (case=="b" and suffix not in ("start","sensor")) or suffix in post else ("빈칸" if suffix in ("manifest","wrong") else "미확인")
    sensor=("ON · 55 cm" if occupied else "ON · 40 cm" if plate else "OFF")
    if not case or suffix in ("start","drive","ticket"): sensor="검사 전"
    loc="접수함" if suffix=="done" else "차체" if cargo else "E 선반"
    status=[("복귀 작업표",route),("전방 입력",sensor),("시료 위치",loc),("수령 기록","1건 · 서명" if suffix=="done" else "0건")]
    if not case: status=[("운반차","R7"),("출발","E · 동측"),("도착","W · 서측"),("시료","17 / 24")]
    for i,(k,v) in enumerate(status):
        y=203+i*97
        d.line((983,y-12,1225,y-12),fill="#BDCECA",width=2)
        words(d,984,y,k,19,DIM)
        words(d,984,y+31,v,32,RUST if v.startswith("ON") or v=="빈칸" else INK,True)
    caption={
        "start":"첫 화면에서는 제어 입력과 실제 위치를 따로 조사한다.",
        "drive":"짧은 점검선에서 이동과 복귀를 관찰한다.",
        "clear":"차 앞 출발 구역이 비어 있고 계기는 OFF다.",
        "both":"점검선 왕복 정상  /  출발 구역 OFF",
        "manifest":"꼬리표 W  /  작업표 목적지 미기입",
        "wrong":"검표 거절  /  현재 E와 목적지 E가 같다.",
        "fixed":"서측 목적지 기록  /  빈 차 점검 전",
        "ticket":"24번 장전표와 꼬리표의 목적지가 W로 일치한다.",
        "sensor":"운반함의 앞면까지 55cm  /  입력 ON",
        "compare":"유효한 작업표와 전방 ON을 따로 읽는다.",
        "ack":"확인 표시만 접수했다. 운반함은 출발 구역에 남아 있다.",
        "object":"회색 운반함은 출발 구역 안, 점선 보관칸은 통로 밖이다.",
        "cleared":"빈 운반함이 보관칸에 들어갔다. 전방 입력 OFF.",
        "plate":"시험판을 놓은 위치 40cm  /  정지 입력 ON",
        "rearmed":"시험판 제거  /  정지 입력 OFF",
        "test_mid":"빈 차가 M을 통과한다. 시료는 동측 선반에 남는다.",
        "test_w":"서측 도킹선에서 빈 차를 확인한다.",
        "ready":"빈 차가 동측으로 귀환했다. 이제 적재할 수 있다.",
        "loaded":"적재함에 시료 한 개  /  양쪽 선반은 비어 있음",
        "carry":"시료가 실린 차가 중앙 표식을 통과한다.",
        "at_w":"도착했지만 인계 전이다. 시료는 차체에 있다.",
        "done":"차체에서 서측 접수함으로 인계. 수령 기록 한 건.",
        "dispatch":"W · 서측 접수대     M · 중앙 기준선     E · 동측 장전대",
    }[suffix]
    words(d,40,648,caption,26,INK,True)
    im.save(OUT/(key+".png"),optimize=True)


def plate(title):
    im=Image.new("RGB",(1280,720),PAPER); d=ImageDraw.Draw(im)
    d.rectangle((0,0,1280,103),fill=DARK)
    words(d,40,49,title,36,WHITE,True,"lm")
    return im,d


def figures():
    im,d=plate("출발 정지구역  /  차 앞면에서 잰 거리")
    x0,y=155,378
    d.rectangle((x0,y-29,x0+720,y+29),fill="#F7DFB0")
    d.line((x0,y,x0+940,y),fill=INK,width=4)
    for cm in range(0,101,10):
        xx=x0+cm*9
        d.line((xx,y+27,xx,y+46),fill=INK,width=2)
        words(d,xx,y+69,str(cm),22,DIM,True,"mm",True)
    words(d,1128,y+69,"cm",21,DIM,True,"mm")
    for cm,name,col,level in [(40,"시험판",BLUE,215),(55,"회색 함 앞면",RUST,285),(80,"점유 경계",INK,166)]:
        xx=x0+cm*9
        d.line((xx,y+24,xx,level+27),fill=col,width=4); words(d,xx,level,name+" "+str(cm),27,col,True,"mm")
    words(d,58,517,"판은 40cm, 운반함은 55cm에 둔다. 두 물체는 서로 다른 시점에 등장한다.",27,INK,True)
    words(d,58,575,"빈 구역의 출력은 OFF다. 빈 구역을 ‘0cm의 물체’로 기록하면 점유로 잘못 읽는다.",24,DIM)
    im.save(OUT/"sensor-scale.png",optimize=True)
    im,d=plate("한 시료가 옮겨 가는 세 보관 위치")
    for i,(title,series) in enumerate([("E 선반",[1,0,0,0]),("R7 적재함",[0,1,1,0]),("W 접수함",[0,0,0,1])]):
        yy=240+i*118
        words(d,50,yy,title,25,INK,True,"lm")
        for j,v in enumerate(series):
            xx=355+j*245
            rounded(d,(xx-75,yy-38,xx+75,yy+38),WHITE,GRID,12)
            if v: sample(d,xx,yy,"a")
            else: words(d,xx,yy,"—",25,DIM,True,"mm")
    for i,lbl in enumerate(("빈 차 시험","적재 직후","W 도착","인계 서명")):
        words(d,355+i*245,159,lbl,24,DIM,True,"mm")
    words(d,54,632,"각 열에서 시료 표시를 세어 보자. 이동 중에도 전체 수는 하나다.",27,INK,True)
    im.save(OUT/"custody.png",optimize=True)
    im,d=plate("원인과 수리 효과를 구분하는 두 기록")
    for y,tag,cols in [(233,"17",("구동 20cm","감지 OFF","목적지 빈칸","W 지정")),(451,"24",("목적지 W","감지 ON","함 55cm","함 이동"))]:
        words(d,89,y,"시료 "+tag,26,INK,True,"mm")
        for i,s in enumerate(cols):
            x=245+i*260
            rounded(d,(x-82,y-51,x+116,y+51),WHITE,BLUE if tag=="17" else GOLD,10,3)
            words(d,x+17,y,s,25,INK,True,"mm")
            if i!=3: arrow(d,x+125,x+165,y,DIM)
    words(d,54,617,"공통 재시험  /  빈 차 왕복 → 적재 운반 → W 수령 서명",29,INK,True)
    im.save(OUT/"two-traces.png",optimize=True)
    im,d=plate("선택이 다른 두 검사가 한 기록으로 모이는 길")
    for x,y,title in [(160,351,"E 정지"),(515,230,"구동 왕복"),(515,466,"감지 OFF"),(1004,351,"두 검사 완료")]:
        rounded(d,(x-105,y-48,x+105,y+48),WHITE,BLUE if x==515 else INK,12,3)
        words(d,x,y,title,25,INK,True,"mm")
    for pts in [[(266,347),(333,347),(333,230),(409,230)],[(266,355),(333,355),(333,466),(409,466)],
                [(621,230),(783,230),(783,344),(897,344)],[(621,466),(783,466),(783,358),(897,358)]]:
        d.line(pts,fill=DIM,width=3); arrow(d,pts[-1][0]-18,pts[-1][0],pts[-1][1],DIM)
    words(d,673,190,"감지 검사",19,DIM,True); words(d,670,485,"구동 검사",19,DIM,True)
    words(d,61,625,"두 기록이 모두 있을 때 합친다. 어느 것을 먼저 봤는지는 이후 선택을 바꾸지 않는다.",23,INK,True)
    im.save(OUT/"join.png",optimize=True)
    for key,slip,signed in [("c_hold",13,False),("c_match",31,False),("c_signed",31,True)]:
        im,d=plate("확장 실습  /  W 접수대의 31번 시료")
        words(d,202,178,"R7 적재함",27,INK,True,"mm")
        words(d,600,178,"W 접수함",27,INK,True,"mm")
        words(d,1030,178,"수령표",27,INK,True,"mm")
        for x in (202,600,1030): rounded(d,(x-145,245,x+145,451),WHITE,DIM,12)
        vx=600 if signed else 202
        d.polygon([(vx,275),(vx-43,366),(vx+43,366)],fill=LIME,outline=INK,width=3)
        words(d,vx,339,"31",26,WHITE,True,"mm",True)
        words(d,202 if signed else 600,337,"비어 있음",23,DIM,True,"mm")
        words(d,1030,315,"번호  "+str(slip),32,INK,True,"mm")
        words(d,1030,386,"접수  1건" if signed else "접수  0건",24,LIME if signed else DIM,True,"mm")
        statement=("서명이 끝났다. 시료는 W 접수함에 하나, 접수는 한 건이다." if signed else
                   "봉인과 수령표의 번호가 일치한다. 시료는 아직 차체에 있다." if slip==31 else
                   "차체의 31번 봉인과 수령표의 13번이 서로 다르다.")
        words(d,58,573,statement,27,INK,True)
        im.save(OUT/(key+".png"),optimize=True)


if __name__=="__main__":
    seen=set()
    for key,n in NODES.items():
        image_key=n["visual"][:-4]
        if image_key not in seen:
            image(image_key,NODES[image_key]["title"])
            seen.add(image_key)
    figures()
