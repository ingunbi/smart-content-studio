def encode_channel(c):
    c = min(1.0, max(0.0, c))
    if c <= 0.0031308:
        display = 12.92 * c
    else:
        display = 1.055 * c ** (1 / 2.4) - 0.055
    return round(255 * display)
print(tuple(encode_channel(c) for c in (0.185, 0.075, 0.05625)))
# (119, 77, 67)
