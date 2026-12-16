"""Draw the three original sets, their two light treatments, the desk and cue sheets."""
from pathlib import Path
import math
import random
import wave
from itertools import product

import numpy as np
from PIL import Image, ImageDraw, ImageFont

from project import ORDER, NAMES, CAPTIONS, LIGHT, TIMING

HERE=Path(__file__).resolve().parent
OUT=HERE/"assets"
OUT.mkdir(exist_ok=True)
FONTS=(HERE.parent/"fonts" if (HERE.parent/"fonts").is_dir() else HERE.parents[3]/"assets/fonts")
W,H=1280,720
PAPER="#f2ecdd"; INK="#1f2e34"; TEAL="#125b64"; RUST="#8b442e"; GOLD="#d6ae62"; CREAM="#fcf8eb"
F={}


def font(sz,bold=False):
    k=sz,bold
    if k not in F:
        F[k]=ImageFont.truetype(str(FONTS/("NanumGothic-Bold.ttf" if bold else "NanumGothic-Regular.ttf")),sz)
    return F[k]


def txt(d,xy,s,size=30,colour=INK,bold=False):
    d.text(xy,s,font=font(size,bold),fill=colour,anchor="lt")


def save(img,name):
    img.convert("RGB").quantize(colors=223,method=Image.Quantize.MEDIANCUT,dither=Image.Dither.NONE).save(OUT/(name+".png"),optimize=True)


def scene(name,light):
    rng=random.Random({"door":41,"relief":57,"window":71}[name])
    im=Image.new("RGB",(W,H),"#667779")
    d=ImageDraw.Draw(im)
    def pg(pts,c): d.polygon(pts,fill=c)
    def ln(pts,c,w=2): d.line(pts,fill=c,width=w)
    # Hand-drawn gallery elevation: the floor joints and baseboards supply a
    # reference plane shared by both luminance treatments.
    pg([(0,0),(200,77),(200,472),(0,655)],"#6c8380")
    pg([(200,77),(1080,77),(1280,0),(0,0)],"#394f53")
    pg([(1080,77),(1280,0),(1280,655),(1080,472)],"#496268")
    pg([(0,655),(200,472),(1080,472),(1280,655),(1280,720),(0,720)],"#ac9983")
    d.rectangle((200,77,1080,472),fill="#b2a590")
    for x in range(200,1081,110):
        ln([(x,78),(x,468)],"#a49782",2)
    for y in [462,474,480]:
        ln([(0,y+182),(200,y),(1080,y),(1280,y+182)],"#746f60",3)
    for x in range(-850,2200,162):
        ln([(640+(x-640)*.25,482),(x,730)],"#827765",2)
    for y in [510,552,613,693]: ln([(0,y),(1280,y)],"#948570")
    if name=="door":
        # A recessed arched opening, threshold, slatted gate and the two worn
        # bronze step plates which lead the eye from the left.
        for x1,y1,x2,y2,c in [(374,118,822,465,"#827663"),(392,129,806,465,"#c5b29a"),(418,146,780,465,"#2d4347")]:
            d.pieslice((x1,y1,x2,y1+(x2-x1)*.62),180,360,fill=c)
            d.rectangle((x1,int(y1+(x2-x1)*.31),x2,y2),fill=c)
        d.rectangle((447,293,749,462), fill="#476367")
        for x in range(452,748,20):
            ln([(x,291),(x,463)],"#41595e",5)
        d.rectangle((598,238,605,461),fill="#cdae75")
        pg([(385,469),(807,469),(841,500),(359,500)],"#bba574")
        pg([(359,500),(841,500),(841,510),(357,510)],"#766a58")
        for x,y in [(373,555),(478,523)]:
            pg([(x,y),(x+71,y-14),(x+112,y-7),(x+40,y+10)],"#857951")
            ln([(x+14,y+1),(x+73,y-10)],"#b6a778",3)
        for x in (338,853):
            d.rectangle((x,283,x+9,347),fill="#526366")
            d.rectangle((x+2,286,x+7,322),fill="#e0ce9c")
    elif name=="relief":
        # A carved, offset spiral with a chipped edge on a freestanding block.
        pg([(362,522),(725,566),(904,538),(545,500)],"#796f5f")
        pg([(460,404),(795,404),(813,485),(444,487)],"#bca47e")
        pg([(444,487),(813,485),(810,518),(440,520)],"#8b795e")
        pg([(419,195),(450,163),(775,167),(814,190),(808,399),(780,423),(421,411)],"#947b58")
        pg([(446,152),(766,157),(784,174),(780,380),(755,404),(439,390),(428,371),(431,176)],"#d9bd88")
        for k in range(4):
            pts=[]
            for t in np.linspace(.25,math.pi*2.75,205):
                r=14+8.4*t+4*k
                pts.append((613+r*math.cos(t)*1.35,275+r*math.sin(t)*.82))
            ln(pts,["#785f40","#b59464","#ecd1a3","#a78a65"][k],5)
        for _ in range(85):
            x,y=rng.randrange(447,767),rng.randrange(178,380)
            ln([(x,y),(x+rng.randrange(1,6),y+1)],"#bca477")
        d.rectangle((840,300,920,325),fill="#c3b7a1")
        for i in range(3):ln([(849,307+i*4),(893-(i%2)*9,307+i*4)],"#817c71",1)
    else:
        # A stained glass window: the three distinctive glass colours and the
        # fixed sill are visible even when the surrounding masonry is dimmed.
        d.rectangle((373,104,868,415),fill="#7b796b")
        d.rectangle((390,119,854,404),fill="#354a59")
        xs=[408,497,587,677,766,835]; ys=[135,217,301,383]
        colors=["#377688","#448f9d","#668e9a","#506c89","#829da4","#b3b390"]
        for j in range(3):
            for i in range(5):
                x0,x1=xs[i],xs[i+1]; y0,y1=ys[j],ys[j+1]
                pg([(x0+3,y0+3),(x1-3,y0+3),(x1-3,y1-3),(x0+3,y1-3)],colors[(i+2*j)%6])
                ln([(x0+4,y1-4),(x1-4,y0+4)],"#566b70",3)
        pg([(361,412),(878,412),(925,440),(321,440)],"#c6b7a6")
        pg([(321,440),(925,440),(920,453),(326,452)],"#8e8a7f")
        for i in range(5):
            pg([(462+i*50,492),(492+i*50,492),(699+i*69,578),(648+i*66,578)],colors[i])
    # Broad falloff with no white flash. Same geometry in both exposures.
    a=np.asarray(im).astype(np.float32)
    yy,xx=np.ogrid[:H,:W]
    beam=np.exp(-((xx-620)/400)**2-((yy-325)/310)**2)
    factor=.39+.55*beam if light=="a" else .73+.22*beam
    a*=factor[:,:,None]
    return Image.fromarray(np.clip(a,0,255).astype("uint8"))


frames={(n,l):scene(n,l) for n in NAMES for l in LIGHT}
for (n,l),im in frames.items():
    save(im,"frame_"+n+"_"+l+"_bare")
    cap=im.copy();d=ImageDraw.Draw(cap)
    words=CAPTIONS[n]; w=d.textlength(words,font=font(42,True))
    d.rounded_rectangle((int((W-w)/2-30),590,int((W+w)/2+30),665),radius=8,fill="#142329")
    txt(d,((W-w)/2,604),words,42,"#fff7e8",True)
    save(cap,"frame_"+n+"_"+l+"_cap")


def board(title,sub=None):
    im=Image.new("RGB",(W,H),PAPER);d=ImageDraw.Draw(im)
    d.rectangle((38,37,49,92),fill=TEAL)
    txt(d,(68,42),title,47,INK,True)
    if sub:txt(d,(70,110),sub,27,TEAL)
    return im,d


def pic(im,n,l,box):
    x,y,w,h=box
    # Keep the whole 16:9 frame, including the floor. Whole units avoid
    # distorting even the small thumbnails in the cue sheets.
    unit=min(w//16,h//9)
    width,height=16*unit,9*unit
    thumb=frames[n,l].resize((width,height),Image.Resampling.LANCZOS)
    im.paste(thumb,(x+(w-width)//2,y+(h-height)//2))


def band(d,x,y,title,ink=TEAL):txt(d,(x,y),title,28,ink,True)


im,d=board("야간 개관 연출실","세 컷을 엮는 12초 상영")
for i,n in enumerate(NAMES):
    pic(im,n,"b",(48+401*i,219,379,207))
    txt(d,(54+401*i,465),NAMES[n],39,TEAL,True)
    txt(d,(54+401*i,544),["입장의 흔적","손이 지나간 자리","남겨 둔 빛"][i],30)
save(im,"foyer")
im,d=board("상영 소재","같은 세 컷에서 시선과 소리의 순서가 달라진다")
for i,n in enumerate(NAMES):
    pic(im,n,"b",(52+i*402,192,375,226)); txt(d,(54+i*402,450),NAMES[n],40,INK,True)
    txt(d,(54+i*402,520),["두 걸음","돌을 두드리는 소리","창가의 울림"][i],28,TEAL)
    txt(d,(54+i*402,597),"화면 4초",26)
save(im,"crate")
im,d=board("두 개의 몽타주","세 장면의 가운데는 부조가 차지한다")
for j,(k,route) in enumerate(ORDER.items()):
    y=184+j*242
    txt(d,(53,y+62),"문턱부터" if k=="f" else "창부터",31,TEAL,True)
    for i,n in enumerate(route):
        xx=240+i*326;pic(im,n,"b",(xx,y,288,162)); band(d,xx,y+176,NAMES[n])
save(im,"order")
im,d=board("두 조명에서 찾아볼 것","부조의 홈, 받침대 모서리, 뒤쪽 벽의 경계")
for i,l in enumerate(LIGHT):
    xx=52+599*i;pic(im,"relief",l,(xx,197,574,326));band(d,xx,554,LIGHT[l])
    txt(d,(xx,612),"작품 중심부로 빛을 모음" if l=="a" else "벽과 바닥에 빛을 남김",28)
save(im,"light_compare")
im,d=board("한 컷의 자막 시점","효과음은 두 편집 모두 컷의 시작점에서 재생된다")
for y,c in ((232,"s"),(410,"l")):
    txt(d,(55,y+26),TIMING[c],32,TEAL,True)
    d.rectangle((315,y,1215,y+74),fill="#d7ccbc")
    x0=315+int(900*(0 if c=="s" else 1.25)/4)
    d.rectangle((x0,y,1215,y+74),fill=TEAL)
    txt(d,(x0+17,y+18),"효과음 자막",29,CREAM,True)
    txt(d,(315,y+88),"0초",24);txt(d,(578,y+88),"1.25초",24);txt(d,(1159,y+88),"4초",24)
save(im,"caption_compare")

for o,l,c in product(ORDER,LIGHT,TIMING):
    k=o+l+c;route=ORDER[o]
    im,d=board("상영 타임라인","조명   "+LIGHT[l]+"      /      자막   "+TIMING[c])
    for i,n in enumerate(route):
        x=145+i*359
        pic(im,n,l,(x,187,344,192))
        txt(d,(x+4,397),NAMES[n],32,INK,True)
        d.line((x,444,x,623),fill="#b6aa95",width=2)
        d.rectangle((x+2,455,x+345,506),fill="#ded0b7")
        d.rectangle((x+2,455,x+90,506),fill=RUST)
        txt(d,(x+9,468),"큐",23,CREAM,True)
        offset=0 if c=="s" else int(359*1.25/4)
        d.rectangle((x+offset+2,525,x+345,578),fill=TEAL)
        txt(d,(x+offset+10,537),"자막",24,CREAM,True)
        txt(d,(x,605),str(4*i)+"초",24)
    txt(d,(49,464),"소리",24);txt(d,(49,534),"글",24);txt(d,(1174,605),"12초",24)
    save(im,"timeline_"+k)
    im,d=board("상영 큐시트",f"{LIGHT[l]}  /  효과음 자막 {TIMING[c]}  /  총 12초")
    for j,(x,word) in enumerate(((58,"화면"),(367,"화면 구간"),(669,"음향 큐"),(908,"자막 시작"))): txt(d,(x,193),word,30,TEAL,True)
    for i,n in enumerate(route):
        y=260+i*116
        d.line((53,y-13,1225,y-13),fill="#bbaf98",width=2)
        pic(im,n,l,(58,y,116,69))
        txt(d,(186,y+16),NAMES[n],29,INK,True)
        txt(d,(367,y+16),f"{i*4}–{(i+1)*4}초",32)
        txt(d,(669,y+16),f"{i*4}초",32)
        txt(d,(908,y+16),f"{i*4+(0 if c=='s' else 1.25):g}초",32)
    txt(d,(57,637),"각 자막은 해당 컷이 끝나는 순간 내린다.",26,TEAL)
    save(im,"sheet_"+k)


def make_audio(name):
    rate=44100; duration={"door":1.04,"relief":.93,"window":1.12}[name]
    tt=np.arange(round(duration*rate))/rate
    rng=np.random.default_rng(492)
    sig=np.zeros_like(tt)
    starts={"door":[.035,.43],"relief":[.025,.30],"window":[.025]}[name]
    for i,start in enumerate(starts):
        t=np.maximum(tt-start,0)
        def partial(hz,decay,vol):
            return vol*np.sin(2*np.pi*hz*t)*np.exp(-t/decay)
        if name=="door":
            wavelet=partial(86+i*11,.065,.8)+partial(142,.052,.22)
            wavelet+=np.convolve(rng.standard_normal(len(t)),np.ones(22)/22,mode="same")*np.exp(-t/.073)*.55
        elif name=="relief":
            wavelet=partial(490,.095,.81)+partial(873,.061,.4)+partial(1276,.073,.1)
        else:
            wavelet=partial(524,.32,.82)+partial(789,.28,.33)+partial(1178,.22,.15)
        sig+=wavelet*(1-np.exp(-t/.008))*(tt>=start)*(.78 if i else 1)
    decay=np.clip((duration-tt)/.045,0,1)
    stereo=np.stack([sig, sig*({"door":.65,"relief":.96,"window":.9}[name])],axis=1)*decay[:,None]
    data=(stereo*.22/np.max(np.abs(stereo))*32767).round().astype("<i2")
    with wave.open(str(OUT/(name+".wav")),"wb") as wav:
        wav.setnchannels(2);wav.setsampwidth(2);wav.setframerate(rate);wav.writeframes(data.tobytes())


for name in NAMES:make_audio(name)
