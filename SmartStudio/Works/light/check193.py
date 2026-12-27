from pathlib import Path
from PIL import Image
from project import RECIPES, center, INKS

assets = Path(__file__).resolve().parent / "assets"
for r in RECIPES:
    for fmt in ("invite", "sign"):
        for ink in INKS:
            name = f"light-{fmt}-{r}-{ink}.png"
            with Image.open(assets / name) as im:
                rgb = im.convert("RGB")
                assert rgb.getpixel((59, 447)) == center(r), name
                assert rgb.getpixel((690, 395)) == INKS[ink], name
