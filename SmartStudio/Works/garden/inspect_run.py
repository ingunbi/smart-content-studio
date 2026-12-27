from project import SURFACES, BASINS, STORMS, compute, sums

for surface in SURFACES:
    for basin in BASINS:
        for weather, (_, depths) in STORMS.items():
            total = sums(compute(surface, basin, depths))
            accounted = total["soil"] + total["out"] + total["after"]
            assert total["rain"] == accounted
            print(surface + basin + weather,
                  "넘침", total["spill"], "유출", total["out"],
                  "끝 저장", total["after"])
