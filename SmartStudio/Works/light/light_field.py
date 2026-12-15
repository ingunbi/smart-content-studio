from PIL import Image
from project import mix
w, h = 241, 161
recipe = "111"
img = Image.new("RGB", (w, h))
for y in range(h):
    v = (y + 0.5) / h
    for x in range(w):
        u = (x + 0.5) / w
        dy = ((v - 0.50) / 0.42) ** 2
        warm = ((u - 0.40) / 0.23) ** 2 + dy <= 1
        cx = 0.61 if recipe[2] == "1" else 0.82
        cool = ((u - cx) / 0.23) ** 2 + dy <= 1
        img.putpixel((x, y), mix(recipe, warm, cool))
img.save("my-light-field.png")
print(img.getpixel((120, 80)))
