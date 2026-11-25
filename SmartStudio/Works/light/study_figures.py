"""Print-only lab plates. None of these is used to route the interactive workshop."""
from make_assets import ROOT, OUT, BLACK, GREY, RULE, page, field, txt, rule, footer, cross, portrait
from project import encode,decode
from PIL import Image,ImageDraw
import numpy as np

DEST=ROOT/'figures'
def monochrome(im):
    transfer=np.array([decode(n) for n in range(256)])
    linear=transfer[np.asarray(im.convert('RGB'))]
    y=linear @ np.array([.2126,.7152,.0722])
    gray=np.where(y<=.0031308,12.92*y,1.055*y**(1/2.4)-.055)
    return Image.fromarray(np.rint(255*gray).astype(np.uint8)).convert('RGB')
def sample_plate():
    im,d=page('화면 표본','합성 전후에 읽는 네 색')
    k='111';im.paste(field(k,656,382),(46,177));center_y=368
    for x,i in ((90,1),(225,2),(374,3),(570,4)):
        cross(d,x,center_y);txt(d,(x-5,center_y+27),str(i),19,'bold','#fbfbef')
    keys=[(.07,'바탕'),(.27,'호박빛 안'),(.50,'두 빛 모두'),(.80,'푸른빛 안')]
    rendered=field(k,656,382)
    for i,(x,name) in enumerate(keys,1):
        yy=189+(i-1)*93;rgb=rendered.getpixel((int(656*x),191))
        d.rectangle((766,yy,827,yy+52),fill=rgb,outline=BLACK,width=1)
        txt(d,(845,yy),f'{i}  {name}',22,'bold');txt(d,(845,yy+31),str(rgb),22)
    footer(d,'111 레시피의 가운데 수평선을 읽은 예. 표본 번호가 바뀌면 도형 안팎을 함께 확인한다.');im.save(DEST/'four-samples.png')
def grey_plate():
    im,d=page('명암 비교','색을 걷어 낸 뒤 남는 안내')
    for x,ink,title in [(46,'white','흰 글씨'),(673,'navy','짙은 남색 글씨')]:
        pic=monochrome(portrait('111','sign',ink)).resize((551,457),Image.Resampling.LANCZOS)
        im.paste(pic,(x,166));txt(d,(x,629),title,16,'bold')
    footer(d,'각 RGB를 상대 휘도와 같은 중성 회색으로 환산한 화면 모의도. 실제 잉크 출력은 별도 확인한다.');im.save(DEST/'neutral-proof.png')
def transfer_plate():
    im,d=page('표현 실험','선형 채널값과 저장 바이트')
    left,right,bottom,top=96,753,573,182
    d.line((left,top,left,bottom,right,bottom),fill=BLACK,width=3)
    pts=[]
    for i in range(257):
        v=i/256;pts.append((left+round(v*(right-left)),bottom-round(encode(v)/255*(bottom-top))))
    d.line(pts,fill='#75372a',width=5)
    for i in range(0,11):
        xy=(left+round(i*.10*(right-left)),bottom-round(i*.10*(bottom-top))); d.ellipse((xy[0]-3,xy[1]-3,xy[0]+3,xy[1]+3),fill=GREY)
    for v in (0,.25,.5,1):
        x=left+round(v*(right-left));txt(d,(x-6,bottom+13),str(v),17)
    for q in (0,128,255):
        y=bottom-round(q/255*(bottom-top))
        txt(d,(47,y-8),str(q),16)
    txt(d,(96,151),'저장 바이트',17,'bold');txt(d,(612,610),'선형 채널값',17,'bold')
    txt(d,(834,201),'선형 0.50',32,'bold');txt(d,(834,275),'sRGB 바이트 188',28)
    rule(d,834,349,1205); txt(d,(834,394),'단순 곱셈',25,'bold');txt(d,(834,453),'0.50 × 255 = 127.5',26)
    footer(d,'실선은 sRGB 인코딩, 대각선의 점은 255를 단순히 곱한 비교값이다.'); im.save(DEST/'encoding.png')
if __name__=='__main__':
    DEST.mkdir(exist_ok=True);sample_plate();grey_plate();transfer_plate()
