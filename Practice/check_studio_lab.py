"""Read-only check of the UE 5.9 reader ZIP. Python 3.9+, standard library."""
from pathlib import Path
import sys, hashlib, json, re, zipfile, struct, wave, io
NAME = "Studio-Lab-UE59.zip"
PROJECTS = {
    "Map/Click": ("BookLab", "Studio/L_Studio", "WBP_Studio", ["StartButton", "TitleText", "StartLabel"]),
    "Map/BookLab": ("BookLab", "Studio/L_Studio", "WBP_Studio", ["ReadMark", "ShowMap", "AllowStudy", "CheckAgain", "ResetDesk", "Publish", "DotButton"]),
    "Stage/ShowLab": ("ShowLab", "Show/L_Show", "WBP_Stage", ["Advance", "Clips", "Paint", "ShowBeat", "PlayingSound", "StopSound"]),
    "Room/RoomLab": ("RoomLab", "Room/L_Room", "BP_Visitor", ["TryView", "Inspect", "TurnItem", "Walk", "RoomCamera", "ReturnView", "FocusItem"]),
}

def require(check, message):
    if not check:
        raise ValueError(message)

def inspect(path):
    with zipfile.ZipFile(path) as z:
        names=set(z.namelist())
        require('Room/RoomLab/RoomLab.uproject' in names and 'Art/Stage/door.wav' in names,
                '쇼룸용 자료가 아닙니다. 12쪽의 Studio-Lab-UE59.zip을 받으세요.')
        require(len(names)==len(z.infolist()), '중복 파일이 있습니다.')
        require(sum(i.file_size for i in z.infolist()) < 100 * 1024 * 1024, '파일 크기를 확인하세요.')
        manifest={}
        for line in z.read('SHA256SUMS.txt').decode('utf-8-sig').splitlines():
            h,n=line.split('  ',1)
            require(n not in manifest and re.fullmatch('[a-f0-9]{64}',h), '파일 목록 형식이 다릅니다.')
            manifest[n]=h
        require(set(manifest)==names-{'SHA256SUMS.txt'}, '빠지거나 더 들어간 파일이 있습니다.')
        for n,h in manifest.items():
            require(not re.search(r'(^/|:|\\|\.\.|(?:^|/)(?:Saved|Intermediate|Binaries|Developers|DerivedDataCache)/)', n), n)
            require(hashlib.sha256(z.read(n)).hexdigest()==h,'다시 내려받으세요. '+n)
        require(len([x for x in names if x.endswith('.uproject')])==4,'프로젝트 수가 다릅니다.')
        for root,(project,level,bp,need) in PROJECTS.items():
            config = z.read(root+'/Config/DefaultEngine.ini').decode('utf-8-sig')
            req = json.loads(z.read(root+'/'+project+'.uproject'))
            require(req.get('EngineAssociation')=='5.9' and not req.get('Modules'),root+'의 엔진 버전이나 프로젝트 유형이 다릅니다.')
            for field in ('EditorStartupMap','GameDefaultMap'):
                require(re.search(r'^'+field+r'=/Game/'+re.escape(level)+r'(?:\.'+level.split('/')[-1]+r')?\s*$',config,re.M), root+'의 '+field)
            require(root+'/Content/'+level+'.umap' in names,level)
            content=z.read(root+'/Content/'+level.split('/')[0]+'/'+bp+'.uasset')
            for key in need:
                require(key.encode('ascii') in content, f'{bp}에서 {key} 이름을 찾지 못했습니다.')
        for n in ('archive-map','archive-copy'):
            data=z.read('Art/Map/'+n+'.png')
            require(data.startswith(b'\x89PNG\r\n\x1a\n') and struct.unpack('>II',data[16:24])==(1280,720),n+'의 크기를 확인하세요.')
            tex=z.read('Map/BookLab/Content/Studio/'+n+'.uasset')
            require(hashlib.md5(data).hexdigest().encode() in tex, n+' 파일과 지도 에셋이 다릅니다.')
        for n in ('door','relief','window'):
            data=z.read('Art/Stage/'+n+'.wav')
            with wave.open(io.BytesIO(data),'rb') as sound:
                require(sound.getnframes()>0 and sound.getframerate()>0, n+' 파일이 비었습니다.')
            require(hashlib.md5(data).hexdigest().encode() in z.read('Stage/ShowLab/Content/Show/Media/'+n+'.uasset'),n+' 파일과 소리 에셋이 다릅니다.')
        for file in ['BP_Speaker','BPI_Product','MI_Clay','MI_Ocean','M_Surface']:
            require('Room/RoomLab/Content/Room/'+file+'.uasset' in names,file)
        for name in ('먼저_읽기.txt','Room/조작안내.txt','ThirdPartyNotices/NanumGothic-OFL.txt'):
            require(len(z.read(name))>50,name)
        return len(names)

if __name__=='__main__':
    try:
        path=Path(sys.argv[1]) if len(sys.argv)>1 else Path(__file__).with_name(NAME)
        num=inspect(path)
        print(f'정상 | {num}개 파일 · UE 5.9 프로젝트 4개 · 시작 맵 · 지도 2장 · 효과음 3개')
        print('압축 파일만 검사했습니다. 화면과 소리는 책에 따라 에디터에서 확인하세요.')
    except (ValueError,KeyError,OSError,EOFError,RuntimeError,zipfile.BadZipFile,struct.error,wave.Error) as problem:
        sys.exit(f'확인 필요 | {problem}')
