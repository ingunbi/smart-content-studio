"""Draw the plan, level gauges and water balance directly from the same readings."""
from pathlib import Path
from itertools import product
from PIL import Image,ImageDraw,ImageFont
from project import SURFACES,BASINS,STORMS,compute,sums,land

HERE=Path(__file__).resolve().parent; OUT=HERE/"assets"; OUT.mkdir(exist_ok=True)
FONTS=(HERE.parent/"fonts" if (HERE.parent/"fonts").is_dir() else HERE.parents[3]/"assets/fonts"); FONT={}
PAPER="#eff3e8"; INK="#193831"; GREEN="#35633f"; WATER="#246589"; RAIN="#9dccdf"
DARK="#274c41"; BED="#9cba84"; SOIL="#a07851"; OVER="#954527"; MILD="#c9d7c2"; WHITE="#ffffff"


def t(d,x,y,s,sz=27,color=INK,b=False):
    key=(sz,b)
    if key not in FONT:FONT[key]=ImageFont.truetype(str(FONTS/("NanumGothic-Bold.ttf" if b else "NanumGothic-Regular.ttf")),sz)
    d.text((x,y),str(s),font=FONT[key],anchor="lt",fill=color)


def page(title,sub):
    im=Image.new("RGB",(1280,720),PAPER);d=ImageDraw.Draw(im)
    d.rectangle((0,0,1280,110),fill=DARK);t(d,42,25,title,49,WHITE,True);t(d,47,131,sub,27,GREEN)
    return im,d


def save(im,n):im.save(OUT/("garden_"+n+".png"),optimize=True)
def plan(d,x,y,z,material,basin):
    # Each cell is exactly 1 m²; locations are drawn independently of outputs.
    for j in range(10):
        for i in range(10):
            px=x+i*z;py=y+j*z
            garden=(8<=i<=9 and 2<=j<=6) if basin=="s" else (3<=i<=7 and 2<=j<=6)
            c=BED if garden else (("#cadce0" if material=="p" else "#b9c1b9") if i<2 else "#e0d9be")
            d.rectangle((px,py,px+z-1,py+z-1),fill=c,outline="#8d9c87")
            if garden:
                d.line((px+z*.5,py+z*.73,px+z*.5,py+z*.31),fill=GREEN,width=max(1,z//20))
                d.line((px+z*.5,py+z*.53,px+z*.28,py+z*.39),fill=GREEN,width=max(1,z//20))
                d.line((px+z*.5,py+z*.58,px+z*.73,py+z*.37),fill=GREEN,width=max(1,z//20))
            elif i<2 and material=="p":
                for off in (.3,.63):d.ellipse((px+z*off,py+z*.43,px+z*off+z*.09,py+z*.43+z*.09),fill=WATER)
            elif i<2:
                d.line((px+z*.2,py+z*.7,px+z*.7,py+z*.2),fill="#8b978c",width=max(1,z//18))
    d.rectangle((x,y,x+10*z,y+10*z),outline=DARK,width=3)


def stat(d,x,y,s,value,colour=INK):
    t(d,x,y,s,22,GREEN);t(d,x,y+37,value,43,colour,True)
def line(d,x1,y,x2):d.line((x1,y,x2,y),fill=MILD,width=2)


im,d=page("빗물 정원 설계대","같은 광장에 다른 정원을 놓고 물이 남는 자리를 읽는다")
plan(d,73,208,42,"p","s");t(d,558,214,"광장 100 m²",49,INK,True)
t(d,562,304,"집수 포장 20 m²",30);t(d,562,371,"정원 10 또는 25 m²",30)
t(d,562,442,"두 강우 모두 1,200 L",35,WATER,True)
line(d,558,526,1200);t(d,562,564,"모형 시간 5분 × 4칸",30)
save(im,"arrival")
im,d=page("한 칸의 물수지","단위 L  /  매 5분마다 네 항목을 계산한다")
for i,(label,sub,col) in enumerate([("앞 저장","정원에 남아 있던 물",SOIL),("제어 방류","앞 저장에서 최대 60",WATER),("이번 공급","강우 mm × 100",WATER),("칸 끝 저장","남은 자리까지 채움",GREEN)]):
    x=46+309*i;d.rounded_rectangle((x,224,x+286,394),10,fill="#dce7d7");t(d,x+18,248,label,33,col,True);t(d,x+18,325,sub,21)
t(d,50,475,"앞 저장 + 이번 공급 = 끝 저장 + 침투 + 제어 방류 + 넘침",34,INK,True)
t(d,50,580,"총유출은 제어 방류와 넘침의 합이다.",29,WATER)
save(im,"model")
for typ in ("surface","basin"):
    fixed="정원은 동쪽 띠정원으로 고정" if typ=="surface" else "포장은 투수 포장으로 고정"
    im,d=page("포장 두 종류" if typ=="surface" else "정원 두 배치",
              f"비교 예시  ·  {fixed}   /   도면 한 칸은 1 m²   /   잎 무늬는 정원")
    opts=[("n","s"),("p","s")] if typ=="surface" else [("p","s"),("p","c")]
    for i,(x,y) in enumerate(opts):
        xx=63+i*620;plan(d,xx+27,214,32,x,y)
        t(d,xx+24,560,SURFACES[x][0] if typ=="surface" else BASINS[y][0],32,GREEN,True)
        t(d,xx+24,621,(f"포장 전체에 5분당 최대 {SURFACES[x][1]} L 침투" if typ=="surface" else f"{BASINS[y][2]} m²  /  용량 {BASINS[y][1]} L"),27)
    save(im,typ)
im,d=page("발주 조건표","설계 인계 전에 세 항목을 서로 다른 단위로 읽는다")
for i,(v,label,s) in enumerate([("5점 이하","공사 예산","포장 점수 + 배치 점수"),("80 m² 이상","행사 여백","광장 면적 − 정원 면적"),("넘침량 L","물관리 목표","선택한 비에서 비교")]):
    yy=223+137*i;t(d,57,yy,label,33,GREEN,True);t(d,395,yy,v,35,INK,True);t(d,780,yy+2,s,26);line(d,53,yy+83,1217)
save(im,"brief")
im,d=page("두 강우의 시간표","네 칸의 합은 각각 12 mm  /  100 m² 전체에 동일하게 적용")
for j,(k,(name,depth)) in enumerate(STORMS.items()):
    xx=60+j*625;t(d,xx,219,name,35,GREEN,True)
    for i,q in enumerate(depth):
        left=xx+22+i*129
        # One scale for both storms. A 12 mm peak leaves space for its label.
        top=530-18*q
        d.rectangle((left,top,left+88,530),fill=WATER)
        t(d,left,top-40,str(q)+" mm",24)
        t(d,left,559,f"{i*5}–{(i+1)*5}",22)
    t(d,xx,624,"시간 단위  분",22,GREEN)
save(im,"weather")
for x,y in product(SURFACES,BASINS):
    design=x+y;cost,free=land(x,y);name=f"{SURFACES[x][0]}  /  {BASINS[y][0]}";cap=BASINS[y][1]
    im,d=page("광장 설계 평면",name+"    ·    북쪽이 위, 칸 하나는 1 m²")
    plan(d,55,190,44,x,y)
    stat(d,550,208,"공사 예산",f"{cost}점")
    stat(d,886,208,"행사 여백",f"{free} m²")
    stat(d,550,343,"저류 용량",f"{cap} L",WATER)
    stat(d,886,343,"포장 전체의 5분당 침투 한도",f"{SURFACES[x][1]} L",WATER)
    line(d,550,469,1215);t(d,550,510,"왼쪽 두 열은 집수 포장",27);t(d,550,565,"잎 무늬는 정원, 나머지는 평탄면",25)
    save(im,"plan_"+design)
    cmp,dc=page("같은 도면의 강우 대조",name+f"  /  예산 {cost}점  /  여백 {free} m²")
    for i,h in enumerate(("누적 항목","고른 비","앞집중 비")):t(dc,[63,550,901][i],202,h,32,GREEN,True)
    for j,field in enumerate(("soil","release","spill","out","after")):
        yy=288+j*79;t(dc,62,yy,{"soil":"침투","release":"제어 방류","spill":"넘침","out":"총유출","after":"끝 저장"}[field],28)
        for w,xx in (("u",550),("f",903)):
            total=sums(compute(x,y,STORMS[w][1]));t(dc,xx,yy,f"{total[field]} L",30,WATER if field!="spill" else OVER,True)
        line(dc,60,yy+55,1203)
    save(cmp,"compare_"+design)
    for w,(storm,ds) in STORMS.items():
        k=design+w;rows=compute(x,y,ds);total=sums(rows)
        for i,r in enumerate(rows,1):
            im,d=page(f"{storm}    {5*(i-1)}–{5*i}분",name+f"    /    이번 강우 {ds[i-1]} mm")
            left,top,right,bottom=89,244,330,560
            d.rectangle((left,top,right,bottom),fill="#d4e7eb",outline=DARK,width=4)
            level=round((bottom-top-8)*r["after"]/500)
            if level:d.rectangle((left+5,bottom-4-level,right-5,bottom-4),fill=WATER)
            capy=bottom-4-round((bottom-top-8)*cap/500)
            d.line((left-10,capy,right+12,capy),fill=OVER,width=4)
            t(d,352,capy-17,f"{cap} L 용량",22,OVER,True);t(d,71,593,f"끝 저장 {r['after']} L",32,WATER,True)
            t(d,71,650,"눈금 상단 500 L",19,GREEN)
            stat(d,586,205,"앞 저장",f"{r['before']} L");stat(d,891,205,"강우 공급",f"{r['rain']} L",WATER)
            stat(d,586,356,"침투",f"{r['soil']} L",SOIL);stat(d,891,356,"제어 방류",f"{r['release']} L",WATER)
            stat(d,586,509,"이번 넘침",f"{r['spill']} L",OVER);stat(d,891,509,"이번 총유출",f"{r['out']} L",WATER)
            save(im,"tick_"+k+str(i))
        im,d=page("20분 물수지",name+"  /  "+storm+"  /  단위 L")
        for j,(key,wd) in enumerate([("rain","공급"),("soil","침투"),("release","방류"),("spill","넘침"),("after","끝 저장")]):
            xx=52+j*244;t(d,xx,196,wd,26,GREEN,True)
            for i,r in enumerate(rows):
                yy=253+i*73;t(d,xx,yy, str(r[key]),33, OVER if key=="spill" else INK)
            t(d,xx,578,str(total[key]),38,WATER,True)
        line(d,50,548,1218);t(d,53,647,"위 네 행은 5분씩 순서대로. 맨 아래는 누적량이며 끝 저장은 마지막 눈금이다.",22,GREEN)
        save(im,"result_"+k)
        im,d=page("설계 인계도",name+"  /  "+storm+"  /  처음 저장 0 L")
        plan(d,54,206,38,x,y);t(d,56,614,f"예산 {cost}점  ·  여백 {free} m²",27,GREEN,True)
        labels=[("공급",total["rain"]),("침투",total["soil"]),("제어 방류",total["release"]),("넘침",total["spill"]),("끝 저장",total["after"])]
        for i,(label,v) in enumerate(labels):
            yy=210+i*77;t(d,502,yy,label,26);t(d,850,yy,f"{v} L",32,OVER if label=="넘침" else WATER,True);line(d,495,yy+51,1212)
        t(d,499,619,f"20분간 총유출  {total['out']} L",29,GREEN,True);save(im,"hand_"+k)
import runpy, project
helper = runpy.run_path(str(OUT.parents[2]/"Tools"/"PlateInputs.py"))
helper["record"](OUT, "garden", vars(project))
