"""Draw original color separations, editable proofs, comparisons and published poster artwork."""
from pathlib import Path
from functools import lru_cache
import os
import numpy as np
from PIL import Image,ImageDraw,ImageFont
from project import RECIPES,FORMATS,INKS,KNOBS,GAINS,center,flipped,hx,lum,mix,ratio,settings

ROOT=Path(__file__).resolve().parent
OUT=ROOT/'assets'
FONTROOT=Path(os.environ.get('LIGHT_FONT_DIR','C:/Windows/Fonts'))
PAPER='#f1eee5'; BLACK='#1a2223'; GREY='#4e5756'; RULE='#aaa99b'; ACCENT='#88442e'

@lru_cache(maxsize=48)
def font(size,face):
    filename={'serif':'NotoSerifKR-VF.ttf','sans':'malgun.ttf','bold':'malgunbd.ttf'}[face]
    selected=FONTROOT/filename
    if not selected.is_file():
        selected=Path(__file__).resolve().parents[1]/"fonts"/"NanumGothic-Regular.ttf"
    return ImageFont.truetype(str(selected),size)
def txt(d,xy,s,size=25,face='sans',c=BLACK):
    d.text(xy,s,font=font(size,face),fill=c,anchor='lt')
def rule(d,x,y,r): d.line((x,y,r,y),fill=RULE,width=2)
def page(section,title):
    im=Image.new('RGB',(1280,720),PAPER); d=ImageDraw.Draw(im)
    txt(d,(44,22),'빛 혼합 공방    /    '+section,22,'bold',GREY);txt(d,(41,69),title,48,'serif')
    rule(d,44,135,1236);return im,d
def footer(d,t):
    rule(d,44,654,1236);txt(d,(45,673),t,21,'sans',GREY)
def render(im,name):
    im.save(OUT/('light-'+name+'.png'),compress_level=6)

def field(k,w,h):
    # Four exact colors, selected by two binary elliptical masks. The texture holds sRGB bytes.
    yy,xx=np.ogrid[:h,:w]
    u=(xx+.5)/w;v=(yy+.5)/h
    warm=((u-.40)/.23)**2+((v-.50)/.42)**2<=1
    cool=((u-(.61 if k[2]=='1' else .82))/.23)**2+((v-.50)/.42)**2<=1
    lut=np.array([mix(k,False,False),mix(k,True,False),mix(k,False,True),mix(k,True,True)],dtype=np.uint8)
    return Image.fromarray(lut[warm.astype(np.uint8)+2*cool.astype(np.uint8)])
def cross(d,x,y,size=15):
    # Keep the middle pixel free for a pipette.
    for step in (-1,1):
        d.line((x+4*step,y,x+size*step,y),fill='#fff5df',width=2)
        d.line((x,y+4*step,x,y+size*step),fill='#fff5df',width=2)
def chip(d,xy,rgb,caption):
    x,y=xy;d.rectangle((x,y,x+58,y+49),fill=rgb,outline=BLACK,width=1)
    txt(d,(x+73,y+2),caption,19,'sans',GREY);txt(d,(x+73,y+28),hx(rgb),20,'bold')
def portrait(k,f,ink_name):
    img=Image.new('RGB',(560,464),mix(k,False,False)); d=ImageDraw.Draw(img)
    accent='#f0eee6'; ink=INKS[ink_name]; swatch=center(k)
    img.paste(field(k,560,276),(0,0))
    txt(d,(20,21),'빛과 종이   /   공개 시안' if f=='invite' else '길 안내   /   저녁 개관',17,'bold',accent)
    d.rectangle((0,276,559,463),fill=swatch)
    if f=='invite':
        txt(d,(24,297),'겹빛 음악회',61,'serif',ink)
        d.line((25,387,532,387),fill=ink,width=1)
        txt(d,(26,409),'토요일 19:30   ·   작은극장',23,'bold',ink)
    else:
        txt(d,(24,302),'야간 출입구',53,'bold',ink)
        d.line((415,335,524,335),fill=ink,width=9);d.line((488,304,524,335,488,366),fill=ink,width=9)
        txt(d,(26,409),'야간 개관   ·   동쪽 문',23,'sans',ink)
    return img

def edits():
    for k in RECIPES:
        im,d=page('광원 편집','두 겹의 빛, 한 점의 색')
        im.paste(field(k,799,445),(44,161));cross(d,443,383)
        txt(d,(879,181),'레시피 '+k,30,'bold')
        for i,(label,value) in enumerate([('호박빛',f'{GAINS[int(k[0])]:.2f}'),('푸른빛',f'{GAINS[int(k[1])]:.2f}'),('배치','겹침' if k[2]=='1' else '벌림')]):
            y=253+i*68; txt(d,(880,y),label,24,'sans',GREY);txt(d,(1040,y-2),value,30,'bold')
        rule(d,879,459,1215);chip(d,(878,489),center(k),'중앙 픽셀')
        footer(d,'십자 중앙의 빈 한 점이 측정점이다. 고리 모양과 단색 바탕까지 함께 비교한다.')
        render(im,'edit-'+k)
        for i in range(3):
            b=flipped(k,i);im,d=page('한 항목 비교',KNOBS[i]+'만 다른 두 판')
            for x,key,label in ((44,k,'A · 보관한 판'),(653,b,'B · 바꾼 판')):
                txt(d,(x,162),label,26,'bold'); im.paste(field(key,582,289),(x,215));cross(d,x+291,359,11)
                txt(d,(x,526),settings(key),23);chip(d,(x,577),center(key),'중앙 픽셀')
            footer(d,'두 판의 크기와 중앙 측정 위치는 같다. 비교한 뒤 B를 인쇄 전 교정쇄로 가져간다.');render(im,f'compare-{k}-{i}')
        for f,form in FORMATS.items():
            for name,col in INKS.items():
                im,d=page('인쇄 전 화면 교정',form)
                im.paste(portrait(k,f,name),(54,163));txt(d,(663,176),'팔레트 처방',32,'serif')
                txt(d,(664,238),settings(k),23,'bold')
                chip(d,(665,294),center(k),'글씨 띠');chip(d,(665,374),col,'정보 글씨')
                rule(d,662,465,1227);txt(d,(663,490),'명도 대비',22,'sans',GREY)
                txt(d,(663,531),f'{ratio(center(k),col):.2f} : 1',49,'bold')
                footer(d,'색값은 원본 PNG의 sRGB 수치다. 이 결과는 종이·잉크로 출력한 측정값이 아니다.')
                render(im,f'{f}-{k}-{name}')
def plates():
    im,d=page('두 장의 의뢰','겹빛 음악회와 밤의 출입구')
    for x,k,f,c in ((52,'010','invite','white'),(658,'111','sign','navy')):
        im.paste(portrait(k,f,c),(x,161))
    footer(d,'두 가지 목적의 포스터를 같은 광원 작업대에서 만든다.');render(im,'cover')
    im,d=page('측정점','판 중앙에서 글씨 띠까지')
    im.paste(field('111',710,399),(47,170));cross(d,402,369,24)
    d.line((422,369,820,369),fill='#fff5df',width=2);d.rectangle((819,296,1215,444),fill=center('111'),outline=BLACK,width=2)
    txt(d,(843,321),hx(center('111')),42,'bold',INKS['navy']);txt(d,(845,386),'중앙색을 복제한 띠',22,'bold',INKS['navy'])
    txt(d,(47,592),'판 중앙 (0.50, 0.50)    →    RGB 값 복사    →    균일한 글씨 바탕',26)
    footer(d,'도형 가장자리의 색이나 글자 테두리의 안티앨리어싱 픽셀은 이 측정에 쓰지 않는다.');render(im,'measure')
if __name__=='__main__':
    OUT.mkdir(parents=True,exist_ok=True);edits();plates()
    import runpy, project
    helper = runpy.run_path(str(OUT.parents[2]/"Tools"/"PlateInputs.py"))
    helper["record"](OUT, "light", vars(project))
