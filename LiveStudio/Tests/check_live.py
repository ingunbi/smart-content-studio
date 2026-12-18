"""Run the Windows lesson rehearsal on a copy of the extracted game.

Usage: python Tests/check_live.py path/to/Windows/LiveStudio.exe
No external Python modules or editor installation are required.
"""
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile

script = Path(__file__).with_name("route.txt")
exe = Path(sys.argv[1]).resolve() if len(sys.argv)==2 else None
if not exe or exe.name.lower()!="livestudio.exe" or not exe.is_file():
    raise SystemExit("Use: python Tests/check_live.py path/to/Windows/LiveStudio.exe")
screens = exe.parent / "LiveStudio/Saved/Screenshots"
expected = re.findall(r"@(\w+)", script.read_text("utf-8"))
if any((screens/(stem+".png")).exists() for stem in expected):
    raise SystemExit("Use a fresh copy. Rehearsal images already exist in "+str(screens))
checks = [
    "home|BP_LiveStudio_C|replay=1",
    "archive|found=1","archive|found=3","archive|label=1",
    "robot|job=17|leg=6","robot|job=24|leg=6",
    "show|saved=1|ambient=1|reverse=1|late=1|playing=1",
    "show|saved=1|ambient=1|reverse=1|late=1|playing=0|viewed=1",
    "light|A=C7734B|B=C9B2CB|compare=1|posted=1","light|ink=15232E|ratio=8.17",
    "dispatch|route=PS","dispatch|seats=24|groups=2|finish=97",
    "dispatch|seats=16|groups=1|finish=98",
    "garden|spill=840|out=1020|stock=180","garden|spill=460|out=640|stock=290",
]
with tempfile.TemporaryDirectory() as folder:
    log = Path(folder,"rehearsal.log")
    subprocess.run([str(exe), "-windowed", "-RenderOffscreen", "-unattended", "-NoSound",
                    "-d3d11", "-nosplash", "-NoScreenMessages", "-ForceRes",
                    "-ResX=1280", "-ResY=720", "-LessonReplay="+str(script),
                    "-abslog="+str(log)], check=True,timeout=300)
    data=log.read_text("utf-8",errors="replace")
    failures = [s for s in checks if "LIVE|"+s not in data]
    if failures:
        raise SystemExit("Missing results: "+repr(failures))
    if re.search(r'Fatal error|: Error:|Assertion failed',data):
        raise SystemExit("Check Unreal log for errors.")
    for name in expected:
        png=screens/(name+".png")
        with png.open("rb") as file:
            header=file.read(24)
        if not header.startswith(b"\x89PNG") or struct.unpack(">II",header[16:])!=(1280,720):
            raise SystemExit("Unexpected image "+name)
    print(f"{len(checks)} results, {len(expected)} screens. Inspect {screens}")
