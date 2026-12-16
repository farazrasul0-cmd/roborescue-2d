"""Original mono PCM cues and an eight-second seamless industrial ambient loop."""
from math import exp, sin, tau, tanh
from random import Random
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


# The same seeded air texture gives repeatable short mechanical transients.
rng = Random(402)
noise = [rng.uniform(-1, 1) for _ in range(RATE*2)]


def air(t, decay):
    i = int(t*RATE)
    return (noise[i] + noise[i+1] + noise[i+2]) * .33 * exp(-decay*t)


def note(t, frequency, decay=7):
    if t < 0:
        return 0
    a = tau * frequency * t
    return min(1, t*220)*exp(-decay*t)*(sin(a) + .23*sin(2*a) + .09*sin(3*a))


def cue(name, duration, voice):
    # Soft-limit layered sounds and fade both ends to avoid discontinuities.
    write(name, duration, lambda t: tanh(voice(t))*min(1, t*600, (duration-t)*30))


def phrase(name, notes, step, decay=7):
    cue(name, step*len(notes)+.52, lambda t: sum(
        .78*note(t-i*step, pitch, decay) for i, pitch in enumerate(notes)))


cue("jump", .26, lambda t: .6*sweep(t, 170, 490, .26)+.58*air(t, 14)+.23*note(t, 850, 31))
cue("land", .24, lambda t: .94*note(t, 83, 19)+.37*note(t-.035, 243, 29)+.92*air(t, 31))
cue("damage", .37, lambda t: 1.3*air(t, 13)+sweep(t, 220, 45, .37)+.55*note(t, 113, 10))
cue("dash", .24, lambda t: 1.7*air(t, 11)+.55*sweep(t, 360, 65, .24))
cue("emp", .68, lambda t: sweep(t, 860, 72, .68)*sin(tau*22*t)+.75*note(t, 92, 6)+air(t, 6))
cue("shutdown", 1.18, lambda t: sweep(t, 430, 40, 1.18)+.6*note(t-.41, 98, 4)+air(t, 4))
cue("dock", .35, lambda t: .7*note(t, 128, 21)+.5*air(t, 35)+.4*note(t-.05, 740, 12))
phrase("energy", [784, 1175], .075, 13)
phrase("repair", [392, 494, 587], .08, 11)
phrase("rescue", [523, 659, 784, 1047], .11)
phrase("terminal", [988, 659], .085, 15)
cue("sweep", .39, lambda t: .45*sweep(t, 410, 1250, .39)+.13*air(t, 9))
phrase("lock", [660, 880, 1175], .17, 10)
cue("discharge", .52, lambda t: .86*air(t, 7)+sweep(t, 480, 80, .52)*sin(tau*38*t))
phrase("alert", [392, 784], .09, 12)
cue("barrier", .31, lambda t: .55*air(t, 10)+.75*sweep(t, 205, 655, .31))
phrase("core", [196, 147, 98], .27, 5)
phrase("warning", [587, 587], .17, 12)
phrase("complete", [392, 494, 587, 784, 988, 1175], .14, 4)
phrase("victory", [262, 392, 523, 659, 784, 1047, 784, 988, 1175, 1568], .145, 3)

write("laboratory", 8, lambda t: .32*sin(tau*55*t) + .18*sin(tau*82.5*t)
      + .21*sin(tau*110.125*t)*sin(tau*t/8) + .12*sin(tau*165*t)*sin(tau*t/4)**4)

write("factory", 8, lambda t: .35*sin(tau*49*t)+.16*sin(tau*98*t)
      + .26*sin(tau*147*t)*sin(tau*1.5*t)**16)
write("control", 8, lambda t: .26*sin(tau*65.5*t)+.2*sin(tau*98*t)
      + .18*sin(tau*196*t)*sin(tau*.25*t) + .12*sin(tau*262*t)*sin(tau*t)**8)
