from after_rain_lab import dry_step
assert dry_step(290, 0, 60) == (0, 60, 230)
assert dry_step(290, 260, 60) == (260, 30, 0)
assert dry_step(35, 260, 60) == (35, 0, 0)
assert dry_step(0, 260, 60) == (0, 0, 0)
