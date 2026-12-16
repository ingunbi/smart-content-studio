"""Original 1280×720 plates generated from the same minute ledger as the exhibits."""
from pathlib import Path
from functools import lru_cache
from PIL import Image,ImageDraw,ImageFont
from project import ART, VENUES, calculate, clock, drive

OUT=Path(__file__).parent/"assets"
OUT.mkdir(exist_ok=True)
PAPER="#F6EFE3"; INK="#1E332F"; DEEP="#233E36"; FAINT="#E5DDCB"
GRAY="#52645E"; RED="#A13B23"; ORANGE="#E89A57"; MINT="#C6D9C0"; WHITE="#FFFCF7"
COL={"P":"#ECA672","S":"#DBCB80","M":"#AFC5C7","D":"#D1D9C3"}

@lru_cache(None)
def ft(size,bold=False,mono=False):
    return ImageFont.truetype("C:/Windows/Fonts/"+("consolab.ttf" if mono else "malgunbd.ttf" if bold else "malgun.ttf"),size)
def t(d,x,y,s,z=24,color=INK,bold=False,anchor="lm",mono=False):
    d.text((x,y),str(s),font=ft(z,bold,mono),fill=color,anchor=anchor)
def rect(d,x1,y1,x2,y2,color=WHITE,r=12,outline=None):
    d.rounded_rectangle((x1,y1,x2,y2),r,fill=color,outline=outline,width=2)
def plate(title):
    im=Image.new("RGB",(1280,720),PAPER); d=ImageDraw.Draw(im)
    d.rectangle((0,0,1280,102),fill=DEEP)
    rect(d,39,27,227,75,MINT,5)
    t(d,133,50,"이동 전시국",26,INK,True,"mm")
    t(d,257,51,title,37,WHITE,True)
    t(d,1242,52,"D  /  P  S  M",23,"#C5D5C4",True,"rm",True)
    return im,d
def foot(d,s):
    d.line((43,635,1237,635),fill="#ADC1B1",width=2)
    t(d,48,674,s,25,INK,True)
def cargo(d,x,y,items):
    for i in range(3):rect(d,x+i*92,y,x+84+i*92,y+58,"#E2E3D7",6,"#ACBAAD")
    i=0
    for k in items:
        width=VENUES[k]["size"]
        rect(d,x+i*92+2,y+3,x+(i+width)*92-10,y+55,COL[k],5,INK)
        t(d,x+(i+width/2)*92-4,y+28,VENUES[k]["item"],19,INK,True,"mm")
        i+=width
def map_diagram(d,active="D"):
    rect(d,36,135,642,605,WHITE,10,FAINT)
    points={"D":(118,365),"P":(322,196),"S":(368,480),"M":(545,335)}
    labels=[("D","P",209,290),("D","S",220,412),("D","M",436,343),
            ("P","S",357,411),("M","S",460,405)]
    for a,b,_,_ in labels:
        d.line((*points[a],*points[b]),fill="#859B8C",width=4)
    for a,b,lx,ly in labels:
        rect(d,lx-25,ly-17,lx+25,ly+17,PAPER,4)
        t(d,lx,ly,str(drive(a,b)),24,INK,True,"mm",True)
    for k,(x,y) in points.items():
        rr=29
        if k==active:d.ellipse((x-37,y-37,x+37,y+37),outline=RED,width=4)
        d.ellipse((x-rr,y-rr,x+rr,y+rr),fill=COL[k],outline=INK,width=2)
        t(d,x,y,k,27,INK,True,"mm",True)
        name=VENUES[k]["name"] if k!="D" else "창고"
        if k in ("P","M"):
            t(d,x+43 if k=="P" else x,y if k=="P" else y-58,name,22,INK,True,"lm" if k=="P" else "mm")
        else:
            t(d,x,y+54,name,22,INK,True,"mm")
    t(d,59,571,"양방향 이동 시간 · 분",20,GRAY)
def table(d,head,rows,xx,ys=207,step=87):
    for x,c in zip(xx,head):t(d,x,ys,c,20,GRAY,True)
    for i,row in enumerate(rows):
        y=ys+51+i*step; d.line((46,y-27,1234,y-27),fill="#CCC9B8",width=2)
        for k,(x,val) in enumerate(zip(xx,row)):
            t(d,x,y,str(val),26,RED if str(val).startswith("+") else INK,True)

def make(name,kind,args):
    if args is None:
        titles={"desk":"전시상자 세 점, 차량 한 대","groups":"관객·담당자 시간표","roads":"창고와 세 전시장","packing":"첫차에 싣는 두 점","reject":"적재 불가 · 한 칸 초과"}
        im,d=plate(titles[kind])
        if kind=="groups":
            table(d,["전시장","인수 가능","설치","단체 시작","예약"],[[VENUES[k]["name"]+" / "+k,clock(VENUES[k]["receive"]),f"{VENUES[k]['setup']}분",clock(VENUES[k]["group"]),f"{VENUES[k]['seats']}명"] for k in "PSM"],[64,375,613,805,1080],169,106)
            foot(d,"단체 시작과 설치 완료가 같은 시각이면 정시 연결이다.")
        elif kind in ("desk","roads"):
            map_diagram(d)
            t(d,683,172,"오전 적재 명세",29,INK,True)
            for i,k in enumerate("PSM"):
                y=236+i*101; t(d,686,y,VENUES[k]["name"]+" · "+VENUES[k]["item"],24,INK,True)
                for j in range(VENUES[k]["size"]):rect(d,1018+j*66,y-18,1074+j*66,y+18,COL[k],4,INK)
            t(d,686,559,"차량 바닥 3칸",28,RED,True)
            foot(d,"09:00 창고에서 시작  /  첫차 두 점, 두 번째 차 한 점")
        else:
            for i,(k,msg,ok) in enumerate([("P","판화 + 소리",True),("M","모형 + 소리",True),("X","판화 + 모형",False)]):
                y=181+i*133; t(d,71,y+28,msg,30,INK,True)
                if ok:cargo(d,480,y,[k,"S"])
                else:
                    cargo(d,480,y,["P"]);rect(d,666,y+3,842,y+55,COL["M"],5,RED);t(d,754,y+27,"모형",20,INK,True,"mm")
                t(d,970,y+29,"3 / 3칸" if ok else "4 / 3칸",27,INK if ok else RED,True)
            foot(d,"두 큰 상자 조합은 승인되지 않는다. 작성 중인 배차표는 유지된다.")
        im.save(OUT/(name+".png"),optimize=True);return
    pair,rev,extra=args; r=calculate(*args); a,b,c=r["events"]; lead,second=r["first"]
    region=lambda k:VENUES[k]["name"]
    heading={"plan":"출발 전 편집본","leave":"합적차 출발","first":"첫 장소 도착 기록","second":"두 번째 장소 도착 기록","reload":"창고 회차·재적재","third":"단독차 도착 기록","result":"최종 운행표"}[kind]
    im,d=plate(heading)
    if kind=="result":
        table(d,["순서 · 전시장","도착","대기","설치 완료","단체 시작","연결"],[[f"{i+1}   {region(e['stop'])}",clock(e["arrival"]),f"{e['wait']}분",clock(e["ready"]),clock(VENUES[e["stop"]]["group"]),f"{e['guests']}명" if not e["late"] else f"+{e['late']}분"] for i,e in enumerate(r["events"])],[60,330,527,692,886,1095],161,88)
        rect(d,49,469,1231,589,DEEP,8)
        t(d,79,529,f"단체  {r['groups']} / 3",31,WHITE,True);t(d,456,529,f"연결  {r['seats']} / 48명",31,WHITE,True)
        t(d,864,529,f"복귀  {clock(r['finish'])}",32,WHITE,True)
        foot(d,"+분은 해당 단체 시작을 넘긴 시간이다. 세 전시는 모두 설치했다.")
    else:
        current={"plan":"D","leave":"D","first":a["stop"],"second":b["stop"],"reload":"D","third":c["stop"]}[kind]
        map_diagram(d,current)
        t(d,675,159,"서가 설치 "+("4분 · 변경" if extra else "3분 · 기본"),22,RED,True)
        if kind in ("plan","leave","reload"):
            t(d,675,232,"첫 운행",20,GRAY,True);t(d,678,284,f"창고 → {region(lead)} → {region(second)}",27,INK,True)
            cargo(d,679,327,[lead,second])
            t(d,675,438,"두 번째 운행",20,GRAY,True);t(d,678,492,"창고 → "+region(r["last"]),27,INK,True)
            cargo(d,679,529,[r["last"]])
            caption={"plan":"시계는 09:00에 멈춰 있다. 적재·순서·설치 조건을 편집할 수 있다.",
                     "leave":"09:05 적재 완료 · 첫차 출발. 단독차 상자는 창고에 남는다.",
                     "reload":f"창고 복귀 {clock(r['reload_at'])}  /  2칸 재적재 4분  /  단독차 출발 {clock(c['depart'])}"}[kind]
        else:
            e={"first":a,"second":b,"third":c}[kind];spec=VENUES[e["stop"]]
            t(d,678,228,spec["name"]+"  /  "+spec["item"],35,INK,True)
            for i,(k,v) in enumerate([("도착",clock(e["arrival"])),("인수 시작",clock(e["start"])),("설치 완료",clock(e["ready"])),("단체 시작",clock(spec["group"]))]):
                yy=306+i*65;t(d,680,yy,k,22,GRAY,True);t(d,1149,yy,v,31,INK,True,"rm",True)
            rect(d,675,535,1188,585,MINT,5)
            t(d,698,562,f"정시 · {e['guests']}명 연결" if not e["late"] else f"{e['late']}분 지연 · 이번 회차 연결 0명",24,INK,True)
            caption=f"인수 대기 {e['wait']}분  /  설치 {e['ready']-e['start']}분  /  설치 후 다음 구간 진행"
        foot(d,caption)
    im.save(OUT/(name+".png"),optimize=True)

if __name__=="__main__":
    for name,(kind,args) in ART.items():make(name,kind,args)
    import runpy, project
    helper = runpy.run_path(str(OUT.parents[2]/"Tools"/"PlateInputs.py"))
    helper["record"](OUT, "dispatch", vars(project))
