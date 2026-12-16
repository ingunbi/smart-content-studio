from PIL import Image
sheet = Image.open("assets/light-sign-111-navy.png")
poster = sheet.crop((54, 163, 614, 627))
assert poster.size == (560, 464)
poster.save("night-entry-111-navy.png")
