# 58~59쪽. project.py 옆에 두고 네 경로를 검사한다.
from project import PROJECT, WALKTHROUGHS

nodes = PROJECT["nodes"]
for walk in WALKTHROUGHS:
    current = PROJECT["start"]
    for origin, number, expected in walk:
        assert current == origin
        choices = nodes[origin]["actions"]
        assert 1 <= number <= len(choices)
        label, current = choices[number - 1]
        assert current == expected, (origin, label, current)
        assert current == "@home" or current in nodes
