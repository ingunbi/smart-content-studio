from pathlib import Path
import math
import struct
import wave
path = Path(__file__).resolve().parent / "assets" / "ticket_click.wav"
rate = 44100
duration = 0.45
samples = bytearray()
for i in range(round(rate * duration)):
    t = i / rate
    attack = 1.0 - math.exp(-t / 0.007)
    low = math.sin(2 * math.pi * 137 * t) * math.exp(-t / 0.052)
    high = math.sin(2 * math.pi * 411 * t) * math.exp(-t / 0.019)
    value = round(6200 * attack * (low + 0.32 * high))
    samples.extend(struct.pack("<h", value))
with wave.open(str(path), "wb") as sound:
    sound.setparams((1, 2, rate, 0, "NONE", "not compressed"))
    sound.writeframes(samples)
