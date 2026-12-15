from PIL import Image, ImageStat
for plate in ("frame_relief_a_bare.png", "frame_relief_b_bare.png"):
    image = Image.open("assets/" + plate).convert("RGB")
    wall = image.crop((240, 235, 270, 265))
    stone = image.crop((655, 188, 685, 218))
    print(plate, ImageStat.Stat(wall).mean, ImageStat.Stat(stone).mean)
