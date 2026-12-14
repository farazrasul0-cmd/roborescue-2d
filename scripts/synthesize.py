"""Original mono PCM cues and an eight-second seamless industrial ambient loop."""
from math import sin, tau
from pathlib import Path
import struct
import sys
import wave

ROOT = Path(sys.argv[1])
ROOT.mkdir(parents=True, exist_ok=True)
RATE = 22050


def write(name, duration, sample):
    with wave.open(str(ROOT / (name+".wav")), "wb") as stream:
        stream.setparams((1, 2, RATE, 0, "NONE", "not compressed"))
        stream.writeframes(b"".join(struct.pack("<h", int(12000*sample(i/RATE)))
                                    for i in range(int(duration*RATE))))


def sweep(t, start, end, duration):
    phase = tau * (start*t + (end-start)*t*t/(2*duration))
    return (0.7*sin(phase)+0.25*sin(2.01*phase))*min(1, t*160)*(1-t/duration)**2


for label, low, high, seconds in [
    ("jump", 230, 590, .22), ("land", 120, 40, .14), ("energy", 720, 1350, .23),
    ("rescue", 440, 1320, .66), ("damage", 180, 48, .36), ("warning", 675, 520, .32),
    ("dash", 350, 55, .16), ("emp", 880, 45, .58), ("complete", 330, 990, 1.2),
    ("repair", 530, 770, .42), ("terminal", 820, 1230, .27), ("shutdown", 395, 32, 1.1)
]:
    write(label, seconds, lambda t: sweep(t, low, high, seconds))

write("laboratory", 8, lambda t: .32*sin(tau*55*t) + .18*sin(tau*82.5*t)
      + .21*sin(tau*110.125*t)*sin(tau*t/8) + .12*sin(tau*165*t)*sin(tau*t/4)**4)

write("factory", 8, lambda t: .35*sin(tau*49*t)+.16*sin(tau*98*t)
      + .26*sin(tau*147*t)*sin(tau*1.5*t)**16)
write("control", 8, lambda t: .26*sin(tau*65.5*t)+.2*sin(tau*98*t)
      + .18*sin(tau*196*t)*sin(tau*.25*t) + .12*sin(tau*262*t)*sin(tau*t)**8)
