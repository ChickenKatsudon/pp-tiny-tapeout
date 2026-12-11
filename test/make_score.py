"""Writes a key-press score for audio_preview.cpp: some electric-piano chords,
then the opening of Beethoven's Fur Elise (public domain).

The chip has one octave of keys plus octave up/down buttons, so this script
presses the octave buttons whenever the next note is in another octave, just
like a person would."""

NOTE = {"C": 0, "C#": 1, "D": 2, "D#": 3, "E": 4, "F": 5, "F#": 6,
        "G": 7, "G#": 8, "A": 9, "A#": 10, "B": 11}
UP, DOWN, SUSTAIN = 1 << 4, 1 << 5, 1 << 6
PRESS = 0.015  # how long an octave button is held / released (> 6.6 ms scan)

events = []        # (time, ui_in, uio_in)
state = {"keys": 0, "oct": 4, "sus": 0, "t": 0.5}


def emit(t, buttons=0):
    k = state["keys"]
    events.append((t, k & 0xFF, ((k >> 8) & 0xF) | buttons | state["sus"]))


def go_octave(octave, t):
    """Press the octave buttons before time t to reach the octave."""
    steps = octave - state["oct"]
    t0 = t - abs(steps) * 2 * PRESS
    for _ in range(abs(steps)):
        emit(t0, UP if steps > 0 else DOWN)
        emit(t0 + PRESS)
        t0 += 2 * PRESS
    state["oct"] = octave


def play(notes, beats, bpm, gap=0.04, sustain=False):
    """Press a chord or single note (names like 'E5') for some beats."""
    t = state["t"]
    dur = beats * 60.0 / bpm
    octs = {int(n[-1]) for n in notes}
    assert len(octs) <= 1, "notes pressed together must share an octave"
    if octs:
        go_octave(octs.pop(), t)
    state["sus"] = SUSTAIN if sustain else 0
    state["keys"] = sum(1 << NOTE[n[:-1]] for n in notes)
    emit(t)
    state["keys"] = 0
    emit(t + dur - gap)
    state["t"] = t + dur


# Chords: Dm7 G7 Cmaj7 Am7, all inside one octave so they use 4 voices
for chord in (["D4", "F4", "A4", "C4"], ["D4", "F4", "G4", "B4"],
              ["C4", "E4", "G4", "B4"], ["C4", "E4", "G4", "A4"]):
    play(chord, 1.5, 100)
    play(chord, 0.5, 100)
    play(chord, 2, 100)
play([], 1, 100)

# Fur Elise opening (sustain pedal on the low arpeggios, like a pianist)
BPM = 140
melody = [
    ("E5", 1), ("D#5", 1), ("E5", 1), ("D#5", 1), ("E5", 1), ("B4", 1), ("D5", 1), ("C5", 1),
    ("A4", 2), ("C4", 1), ("E4", 1), ("A4", 1), ("B4", 2), ("E4", 1), ("G#4", 1), ("B4", 1),
    ("C5", 2), ("E4", 1), ("E5", 1), ("D#5", 1),
    ("E5", 1), ("D#5", 1), ("E5", 1), ("B4", 1), ("D5", 1), ("C5", 1),
    ("A4", 2), ("C4", 1), ("E4", 1), ("A4", 1), ("B4", 2), ("E4", 1), ("C5", 1), ("B4", 1),
    ("A4", 4),
]
for n, b in melody:
    play([n], b, BPM, gap=0.03)
play([], 6, BPM)
emit(state["t"])

for t, ui, uio in sorted(events, key=lambda e: e[0]):
    print(f"{t:.4f} {ui} {uio}")
