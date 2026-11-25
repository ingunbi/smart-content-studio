"""Technical figures that accompany the editor and handover chapters."""
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont

here=Path(__file__).resolve().parent
fontdir=(here.parent/"fonts" if (here.parent/"fonts").is_dir() else here.parents[3]/"assets/fonts")
cream="#f6f1e7"; dark="#1e3035"; teal="#125b64"; rust="#88482e"; blue="#e2ece8"; line="#b3c1ba"
def t(d,x,y,s,size=29,colour=dark,b=False):
    f=ImageFont.truetype(str(fontdir/("NanumGothic-Bold.ttf" if b else "NanumGothic-Regular.ttf")),size)
    d.text((x,y),s,font=f,fill=colour,anchor="lt")
def sheet(title,sub):
    im=Image.new("RGB",(1280,720),cream);d=ImageDraw.Draw(im)
    d.rectangle((49,45,59,97),fill=teal)
    t(d,77,46,title,46,b=True);t(d,76,119,sub,27,teal);return im,d
def panel(d,x,y,w,h,tag,body):
    d.rounded_rectangle((x,y,x+w,y+h),12,fill=blue,outline=line,width=2)
    t(d,x+19,y+16,tag,29,teal,True)
    for j,l in enumerate(body):t(d,x+19,y+66+38*j,l,25)
def arrow(d,x1,y,x2):
    d.line((x1,y,x2,y),fill=rust,width=4);d.polygon([(x2,y),(x2-13,y-7),(x2-13,y+7)],fill=rust)
def save(im,name):im.save(here/"assets"/(name+".png"),optimize=True)
im,d=sheet("하나의 편집이 행으로 바뀌는 과정","문턱부터 · 작품 강조 · 소리와 함께인 기본 판")
for i,(tag,body) in enumerate([("원고 데이터",["edit_fas","p_fas_00"]),("목록",["show/edit_fas","show/p_fas_00"]),("위젯 기본값",["현재 행의 Next4","도착 행의 Plates"])]):
    x=49+i*414;panel(d,x,218,353,188,tag,body)
    if i<2:arrow(d,x+361,311,x+405)
t(d,63,486,"버튼 4",35,teal,True);t(d,281,486,"선택한 편집의 첫 상영 행으로 이동",35)
d.line((62,550,1212,550),fill=line,width=2)
t(d,63,589,"타이머",35,teal,True);t(d,281,589,"그 행의 시간이 다 되면 AutoNext로 이동",35)
save(im,"book_data")
im,d=sheet("둘째 컷에서 취소했을 때","편집은 보존하고, 이전 행이 예약한 일은 정리한다")
for i,(tag,body) in enumerate([("4초 · 부조",["현재 그림을 표시","돌의 음향 시작","다음 행 예약"]),("취소 입력",["SceneTimer 해제","재생 중 음향 정지","편집대 행 표시"]),("그 뒤",["기존 예약 없음","편집대에서 기다림","다시 누르면 0초"]) ]):
    x=49+i*414;panel(d,x,218,353,215,tag,body)
    if i<2:arrow(d,x+360,325,x+403)
t(d,57,519,"관찰",34,rust,True);t(d,211,519,"예전 종료 시각을 지나도 편집대가 그대로 보이는가?",32)
t(d,57,598,"재현",34,rust,True);t(d,211,598,"같은 판을 다시 상영하면 첫 컷부터 한 번씩 진행하는가?",32)
save(im,"book_cancel")
im,d=sheet("상영 기록에 남길 세 시각","계획한 큐, 엔진의 행 전환, 관객이 본 프레임")
for i,(tag,body) in enumerate([("큐시트",["부조 시작","4.00초"]),("개발 로그",["두 번째 컷의","첫 행 진입"]),("화면 기록",["부조가 처음","보이는 프레임"]) ]):
    x=49+i*414;panel(d,x,218,354,185,tag,body)
t(d,58,510,"같은 기준점으로 정렬한다.",39,teal,True)
t(d,58,586,"실행을 누른 순간과 첫 컷이 보인 순간을 한 시각으로 섞지 않는다.",30)
save(im,"book_evidence")
im,d=sheet("검인대 · 세 레이어로 짜는 5초","모든 그림에서 책상과 관람권의 위치를 고정한다")
for i,(head,stamp,caption,when) in enumerate([("빈 검인 칸",False,False,"0–1초"),("소리와 자막",True,True,"1–3.5초"),("남은 자국",True,False,"3.5–5초")]):
    x=47+i*406
    d.rounded_rectangle((x,198,x+373,452),12,fill=dark)
    d.rounded_rectangle((x+36,248,x+334,370),4,fill=cream)
    for j in range(3):
        d.line((x+64,275+21*j,x+147-(j%2)*24,275+21*j),fill=teal,width=4)
    d.rounded_rectangle((x+215,262,x+304,353),4,outline=line,width=2)
    if stamp:
        d.arc((x+223,271,x+296,343),25,354,fill=rust,width=6)
        d.line([(x+239,314),(x+252,325),(x+279,290)],fill=rust,width=6)
    if caption:t(d,x+34,389,"[도장이 한 번 닿는 소리]",24,cream)
    t(d,x+2,475,head,29,b=True);t(d,x+2,535,when,29,teal)
t(d,53,627,"5초부터는 버튼을 누를 때까지 결과를 읽는다.",28,teal)
save(im,"book_ticket")
