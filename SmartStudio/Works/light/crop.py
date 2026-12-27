from pathlib import Path
from PIL import Image

here = Path(__file__).resolve().parent
sheet = Image.open(here / "assets/light-sign-111-navy.png")
poster = sheet.crop((54, 163, 614, 627))
assert poster.size == (560, 464)
poster.save(here / "night-entry-111-navy.png")
