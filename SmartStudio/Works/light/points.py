from pathlib import Path
from PIL import Image

assets = Path(__file__).resolve().parent / "assets"
edit = Image.open(assets / "light-edit-111.png").convert("RGB")
proof = Image.open(assets / "light-sign-111-navy.png").convert("RGB")
for tag, img, point in [
    ("편집판 중앙", edit, (443, 383)),
    ("포스터 왼쪽 띠", proof, (59, 447)),
    ("처방의 띠 견본", proof, (690, 320)),
]:
    print(tag, img.getpixel(point))
