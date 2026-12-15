from project import flipped, center, hx
a = "110"
b = flipped(a, 2)
print(a, hx(center(a)))
print(b, hx(center(b)))
assert flipped(b, 2) == a
# 110 #C7734B
# 111 #C9B2CB
