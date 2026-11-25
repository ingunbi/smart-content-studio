"""Draw the project's fictional primary sources and exhibition plates at publication resolution."""
from functools import lru_cache
from pathlib import Path
from math import sin
import csv
from PIL import Image, ImageDraw, ImageFont

HERE=Path(__file__).resolve().parent
OUT=HERE/'assets'
PAPER='#faf6eb'; INK='#223739'; TEAL='#28686a'; SOFT='#d2e3db'; OCHRE='#85572b'; RUST='#9d4431'; GREY='#546763'; LIGHT='#e7ddc4'
FONTS=Path('C:/Windows/Fonts')
@lru_cache(maxsize=60)
def font(px,kind):
    candidate={'serif':'NotoSerifKR-VF.ttf','bold':'malgunbd.ttf','body':'NotoSansKR-VF.ttf'}[kind]
    selected=FONTS/candidate
    if not selected.is_file():
        selected=Path(__file__).resolve().parents[1]/"fonts"/"NanumGothic-Regular.ttf"
    return ImageFont.truetype(str(selected),px)

def text(draw,xy,s,size=28,color=INK,style='body',anchor='la'):
    draw.text(xy,s,font=font(size,style),fill=color,anchor=anchor)
def rect(d,box,col,outline=None,w=2): d.rectangle(box,fill=col,outline=outline,width=w)
def line(d,points,col=INK,w=3): d.line(points,fill=col,width=w,joint='curve')
def rule(d,x,y,r): line(d,[(x,y),(r,y)],'#bdb6a3',2)
def sheet(tag,title):
    im=Image.new('RGB',(1280,720),PAPER); d=ImageDraw.Draw(im)
    text(d,(55,33),'물길 기록관   /   '+tag,23,TEAL,'bold')
    text(d,(51,68),title,53,INK,'serif')
    rule(d,55,154,1225)
    return im,d
def foot(d,t):
    rule(d,55,647,1225); text(d,(55,658),t,23,GREY)
def save(im,id): im.save(OUT/('archive-'+id+'.png'),optimize=True)
def lane(d,y,label,value):
    text(d,(70,y),label,25,TEAL,'bold'); text(d,(260,y-3),value,30)
def river(d,box,detail=True):
    x,y,r,b=box; w=r-x; h=b-y
    def pix(p): return (int(x+p[0]*w),int(y+p[1]*h))
    north=[(0,.53),(.12,.51),(.22,.60),(.31,.65),(.39,.61),(.47,.43),(.54,.40),(.68,.49),(.78,.47),(.87,.36),(1,.34)]
    south=[(1,.68),(.87,.66),(.76,.78),(.64,.78),(.51,.70),(.43,.76),(.34,.92),(.23,.94),(.08,.85),(0,.84)]
    d.polygon([pix(p) for p in north+south],fill='#a8cbc7')
    line(d,[pix(p) for p in north],TEAL,4); line(d,[pix(p) for p in south],TEAL,3)
    if detail:
        path=[(0,.29),(.15,.27),(.28,.42),(.43,.27),(.61,.23),(.77,.28),(.90,.12),(1,.13)]
        line(d,[pix(p) for p in path],'#aa9070',5)
        for i in range(55):
            u=.02+i*.0176; v=.7+.065*sin(u*9)
            xx,yy=pix((u,v)); line(d,[(xx,yy),(xx+7,yy-1)],'#7baba9',2)
def marker(d,x,y,s,kind='round'):
    if kind=='round': d.ellipse((x-12,y-12,x+12,y+12),fill=PAPER,outline=INK,width=4)
    else: rect(d,(x-11,y-11,x+11,y+11),PAPER,INK,4)
    text(d,(x,y-64),s,27,INK,'bold','ma')
def archive_desk():
    im,d=sheet('라벨 편집실','의뢰와 세 자료')
    text(d,(65,190),'1938년 큰물 때, 사람들은 어디서 배를 탔을까?',39,INK,'serif')
    for i,(id,n,m,c) in enumerate([('M-12','원도','1928년 답사',TEAL),('P-07','인화','촬영 시기 미상',OCHRE),('O-03','면담','1972년 채록',RUST)]):
        x=68+i*390; rect(d,(x,306,x+356,573),'#f2eddc',c); rect(d,(x,306,x+356,322),c)
        text(d,(x+25,344),id,28,c,'bold'); text(d,(x+22,393),n,52,INK,'serif'); text(d,(x+25,515),m,25,GREY)
    foot(d,'여울천과 자료 세 점은 이 작품을 위해 구성한 가상 기록이다.'); save(im,'desk')
def map_and_bank():
    im,d=sheet('장소 색인','여울천 북안의 두 후보')
    rect(d,(56,180,1224,544),'#ece8d6'); river(d,(57,185,1223,543))
    marker(d,398,416,'버들굽'); marker(d,962,343,'돌턱','square')
    line(d,[(396,569),(965,569)],INK,2)
    for x in (396,965):line(d,[(x,559),(x,579)],INK,3)
    text(d,(682,578),'두 지점 사이 약 240m',25,INK,'bold','ma')
    foot(d,'서쪽이 버들굽, 동쪽이 돌턱이다. 위치도는 후보 사이의 관계를 보여 준다.'); save(im,'bank')
    im,d=sheet('M-12   /   원도','갈수 답사도')
    rect(d,(55,175,879,623),'#efe8cf','#a09376'); river(d,(58,219,878,600))
    for x in (84,244,404,564,724): line(d,[(x,181),(x,193)],'#897a60',1)
    marker(d,313,450,'버들굽 나루')
    rect(d,(672,350,698,376),'#6e6759',INK); text(d,(653,305),'창고',25)
    line(d,[(120,300),(120,228)],INK,3);d.polygon([(120,213),(109,237),(131,237)],fill=INK)
    text(d,(120,184),'북',22,INK,'bold','ma')
    text(d,(914,200),'작성',24,TEAL,'bold'); text(d,(911,241),'1928년 5월',35,INK,'serif')
    text(d,(914,315),'답사 조건',24,TEAL,'bold'); text(d,(911,355),'갈수기',36,INK,'serif')
    rule(d,910,435,1200); text(d,(912,463),'○  나루 표식',27); text(d,(912,513),'■  창고',27)
    foot(d,'M-12 원도. 조사 당시 적은 여백 기록은 “갈수 답사”.');save(im,'map')
    im,d=sheet('M-12   /   복사본','붉은 점은 언제 더해졌을까')
    rect(d,(60,184,791,594),'#ece7d6','#a59878'); river(d,(62,230,790,567),False)
    marker(d,285,448,'버들굽')
    d.ellipse((624,364,654,394),outline=RUST,width=6);line(d,[(643,373),(683,273)],RUST,3);text(d,(615,219),'돌턱?',39,RUST,'serif')
    text(d,(833,206),'1928',53,TEAL,'serif'); text(d,(833,278),'원도가 만들어진 해',25)
    line(d,[(859,337),(859,388)],'#ac9579',3)
    text(d,(833,398),'1984',53,RUST,'serif');text(d,(833,470),'복사본 위에',25);text(d,(833,511),'붉은 점을 그린 해',25)
    foot(d,'복사본의 제목 연도와 덧표를 쓴 연도는 다르다. 물음표도 기입의 일부다.');save(im,'copy')
def archive_photo():
    im,d=sheet('P-07   /   앞면','인화에 보이는 것')
    x,y,r,b=61,175,885,622; rect(d,(x,y,r,b),'#302e27'); rect(d,(x+13,y+13,r-13,b-13),'#dbd6c3')
    d.polygon([(75,363),(207,306),(334,342),(493,290),(646,329),(873,265),(873,405),(75,405)],fill='#898e80')
    d.polygon([(75,388),(259,356),(356,372),(577,357),(697,371),(873,342),(873,605),(75,605)],fill='#9ca9a1')
    for i in range(84):
        xx=86+(i*113)%750; yy=402+(i*31)%178
        line(d,[(xx,yy),(min(xx+18+(i%23),867),yy-3)],'#cbd0bd',2)
    d.polygon([(554,605),(655,480),(722,455),(872,400),(872,605)],fill='#6f7568')
    for xx,yy in [(670,481),(730,454),(815,420)]:
        rect(d,(xx,yy-62,xx+9,yy+20),'#454b40')
    line(d,[(672,436),(819,391)],'#454b40',6)
    d.polygon([(167,479),(295,500),(502,485),(461,521),(286,538),(207,524)],fill='#393f37')
    line(d,[(181,478),(291,489),(495,476)],'#d1c8ae',6); line(d,[(499,484),(675,433)],'#403e35',3)
    for xx,yy in [(582,438),(613,423)]:
        d.ellipse((xx-7,yy-17,xx+7,yy-3),fill='#343a32');line(d,[(xx,yy),(xx-3,yy+26),(xx-12,yy+41)],'#343a32',8);line(d,[(xx-3,yy+24),(xx+10,yy+36)],'#343a32',6)
    rect(d,(143,332,154,438),'#534f43')
    for i in range(6):line(d,[(142,344+16*i),(151,344+16*i)],'#e5d8b5',3)
    text(d,(919,210),'앞면 판독',29,TEAL,'bold')
    for k,st in enumerate(('줄이 걸린 목책','물에 잠긴 눈금','비탈을 오르는 사람')):text(d,(919,285+75*k),st,26)
    text(d,(919,543),'연도·지명 미기재',24,RUST,'bold')
    foot(d,'가상 인화의 장면을 그린 판독용 도판. 날짜와 장소는 앞면에서 읽을 수 없다.');save(im,'print')
    im,d=sheet('P-07   /   뒷면','인화지 뒷면의 기입')
    rect(d,(115,180,1156,610),'#eee5ce','#a79370');line(d,[(748,216),(748,579)],'#ad9871',2)
    for yy in [311,382,453,524]:line(d,[(176,yy),(698,yy)],'#c6b693',2)
    text(d,(177,251),'큰물 때',42,'#675a47','serif');text(d,(176,322),'돌턱이라고 들음.',44,'#675a47','serif')
    text(d,(788,223),'자료 기입',28,TEAL,'bold');text(d,(785,279),'1961년',48,INK,'serif')
    text(d,(788,417),'촬영일',27,GREY);text(d,(788,460),'미기재',34,RUST,'serif')
    foot(d,'“들음”은 기입자가 전해 들은 내용임을 나타낸다. 기입자와 촬영자의 이름은 미상이다.');save(im,'reverse')
def archive_oral():
    im,d=sheet('O-03   /   채록 카드','기억이 가리키는 날')
    text(d,(71,201),'윤도하',43,INK,'serif');text(d,(73,268),'1972년 면담',26,TEAL,'bold')
    text(d,(76,361),'“어머니 손잡고 돌턱 비탈로',44,INK,'serif');text(d,(78,432),'내려가 배를 탔어요.”',44,INK,'serif')
    rect(d,(807,199,1185,557),'#e1e9dd')
    text(d,(841,242),'회상한 사건',26,TEAL,'bold');text(d,(839,293),'1938년 큰물',36,INK,'serif')
    rule(d,838,370,1145);text(d,(841,404),'당시 나이',26,TEAL,'bold');text(d,(841,460),'아홉 살',35)
    foot(d,'O-03. 면담 시점과 이야기 속 사건의 시점은 34년 떨어져 있다.');save(im,'voice')
    im,d=sheet('O-03   /   문답 발췌','한 번 탄 곳과 계속 운영한 곳')
    for y,k,txt in [(210,'질문 1','그날 어디에서 배를 탔습니까?'),(295,'응답','어머니 손잡고 돌턱 비탈로 내려가 배를 탔어요.'),(422,'질문 2','나루가 그해 옮겨왔습니까?'),(508,'응답','그건 몰라요.')]:
        text(d,(76,y),k,24,TEAL if '질문' in k else OCHRE,'bold');text(d,(227,y-5),txt,34,INK,'serif')
    rule(d,74,389,1189);foot(d,'첫 대답은 개인의 승선에, 둘째 대답은 운영 장소 이전에 관한 질문에 붙어 있다.');save(im,'transcript')
def compare():
    im,d=sheet('M-12 × P-07','겹칠 수 있는 것과 빈칸')
    rect(d,(60,184,779,614),'#ede8d7');river(d,(61,251,778,585),False)
    marker(d,289,449,'버들굽');marker(d,651,394,'돌턱','square')
    for xx,yy in [(287,452),(647,393)]:
        d.ellipse((xx-67,yy-43,xx+67,yy+43),outline=RUST,width=3)
    text(d,(811,201),'사진의 단서',28,TEAL,'bold');text(d,(811,259),'목책 · 눈금기둥',31)
    text(d,(811,369),'지도에 없는 정보',28,RUST,'bold');text(d,(811,426),'목책의 전체 분포',29);text(d,(811,478),'사진의 정북 방향',29)
    foot(d,'두 원은 비교 후보를 표시한다. 사진의 촬영 위치나 실측 범위를 가리키지 않는다.');save(im,'overlay')
    for code,tag,title,records,closing in [
        ('mv','M-12 × O-03','두 물때를 같은 자리에 두지 않기',[('1928년 5월','갈수 답사도','버들굽에 나루 표식'),('1938년 큰물','1972년 회상','돌턱에서 한 차례 승선')],'두 자료에 상설 운영의 이전 일자나 결정은 기록되지 않았다.'),
        ('pv','P-07 × O-03','보이는 장면과 말한 장소',[('촬영일 미상','인화 앞면','물가의 배와 사람'),('1938년 큰물','윤도하의 경험','돌턱 비탈에서 승선')],'큰물 환경을 주제로 두 기록을 비교할 수 있다. 같은 날 찍힌 사진인지는 알 수 없다.')]:
        im,d=sheet(tag,title)
        for i,(a,b,c) in enumerate(records):
            x=62+i*597;rect(d,(x,202,x+560,576),('#dce8df','#ede0c8')[i])
            text(d,(x+36,242),a,36,INK,'serif');text(d,(x+37,323),b,26,TEAL,'bold');rule(d,x+36,392,x+518)
            text(d,(x+37,432),c,32,INK)
        foot(d,closing);save(im,code)
    im,d=sheet('편집대','두 근거가 맡을 역할')
    for i,(s,v) in enumerate([('M-12  +  P-07','지도상의 표식과 사진의 촬영 위치'),('P-07  +  O-03','인화 앞면의 장면과 한 사람의 승선 경험'),('M-12  +  O-03','갈수기 조사와 큰물 때 기억')]):
        yy=209+i*133;line(d,[(68,yy),(68,yy+77)],(TEAL,OCHRE,RUST)[i],8)
        text(d,(99,yy+8),s,31,INK,'bold');text(d,(445,yy+9),v,31,INK,'serif')
    foot(d,'순서를 바꿔 같은 두 점을 골라도 같은 증거 묶음이 된다.'); save(im,'pairs')
def labels():
    for id,caption,sub,main,second,sources in [
        ('mp','보류 표찰','인화 자료실','원도에는 버들굽 나루가 있다.','이 사진을 어디서 찍었는지는 미확정이다.','M-12 원도   +   P-07 인화'),
        ('pv','승선자 표찰','북안 사람들의 기억','윤도하는 돌턱에서 배를 탔다.','1938년 큰물을 회상한 1972년 면담이다.','P-07 인화   +   O-03 면담'),
        ('mv','두 시점 표찰','물때와 장소','갈수기의 버들굽, 큰물 때의 돌턱.','지도 표식과 한 사람의 승선을 나란히 읽는다.','M-12 원도   +   O-03 면담')]:
        im,d=sheet('전시 표찰   /   '+sub,caption)
        rect(d,(67,192,1213,603),'#e7e5d5',INK,2);rect(d,(67,192,86,603),{'mp':OCHRE,'pv':TEAL,'mv':RUST}[id])
        text(d,(123,247),sub,25,TEAL,'bold');text(d,(119,321),main,45,INK,'serif');text(d,(122,412),second,32)
        text(d,(125,525),sources,25,GREY)
        foot(d,'게시 뒤에도 편집대에서 근거를 바꾸고 표찰을 다시 쓸 수 있다.');save(im,'label-'+id)
def practice_ledger():
    with (HERE/'exercise-ledger.tsv').open(encoding='utf-8',newline='') as source:
        data={r['항목']:r['값'] for r in csv.DictReader(source,delimiter='\t')}
    im,d=sheet('추가 실습   /   '+data['자료번호'],'돌턱 창고 물품 인수전표')
    rect(d,(96,183,1175,615),'#eee7d5','#897b61')
    for i,k in enumerate(('작성일','인수 장소','물품','용도란')):
        yy=214+i*94
        text(d,(140,yy),k,26,TEAL,'bold');text(d,(459,yy-3),data[k],34,INK,'serif')
        if i<3:rule(d,138,yy+61,1120)
    foot(d,'실습용 가상 전표. 용도란의 공란은 나룻배에 사용했다는 기록을 제공하지 않는다.');save(im,'ledger')
if __name__=='__main__':
    OUT.mkdir(parents=True,exist_ok=True)
    archive_desk();map_and_bank();archive_photo();archive_oral();compare();labels();practice_ledger()
