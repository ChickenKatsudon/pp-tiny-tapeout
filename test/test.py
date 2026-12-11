# SPDX-FileCopyrightText: © 2026 Rithika
# SPDX-License-Identifier: Apache-2.0

import os

import cocotb
from cocotb.clock import Clock
from cocotb.triggers import ClockCycles

GL_TEST = os.environ.get("GATES") == "yes"

CLK_NS = 100             # 10 MHz
SAMPLE = 192             # tb.v measures the audio level every 192 clocks
FS = 10e6 / SAMPLE       # 52083 Hz, the chip's sample rate
NV = 3                   # voices (notes at once)
# The chip reads the keys every 65536 clocks (6.6 ms). tb.v speeds this up to
# every 2048 clocks in RTL simulation; the gate-level netlist runs at full speed.
KEY_SCAN = 65536 if GL_TEST else 2048
# tb.v also makes notes fade 4x faster in RTL simulation.
ENV_SPEED = 1 if GL_TEST else 4

# Key bits: (ui_in mask, uio_in mask)
KEYS = {"C": (1 << 0, 0), "C#": (1 << 1, 0), "D": (1 << 2, 0), "D#": (1 << 3, 0),
        "E": (1 << 4, 0), "F": (1 << 5, 0), "F#": (1 << 6, 0), "G": (1 << 7, 0),
        "G#": (0, 1 << 0), "A": (0, 1 << 1), "A#": (0, 1 << 2), "B": (0, 1 << 3)}
SEMI = {n: i for i, n in enumerate(KEYS)}
UP, DOWN, SUSTAIN = 1 << 4, 1 << 5, 1 << 6

# 7-segment digits (segments g f e d c b a)
DIGIT = {1: 0b0000110, 2: 0b1011011, 3: 0b1001111, 4: 0b1100110,
         5: 0b1101101, 6: 0b1111101, 7: 0b0000111}


def freq(name, octave):
    midi = 12 * (octave + 1) + SEMI[name]
    return 440.0 * 2 ** ((midi - 69) / 12)


def ms(t):
    """Clock cycles in t milliseconds."""
    return int(t * 1e-3 * 10e6)


class Piano:
    def __init__(self, dut):
        self.dut = dut
        self.held = set()
        self.buttons = 0

    async def start(self):
        dut = self.dut
        cocotb.start_soon(Clock(dut.clk, CLK_NS, unit="ns").start())
        dut.ena.value = 1
        dut.ui_in.value = 0
        dut.uio_in.value = 0
        dut.rst_n.value = 0
        await ClockCycles(dut.clk, 10)
        dut.rst_n.value = 1
        await ClockCycles(dut.clk, 2)

    async def reset(self):
        self.dut.rst_n.value = 0
        await ClockCycles(self.dut.clk, 10)
        self.dut.rst_n.value = 1
        await ClockCycles(self.dut.clk, 2)

    def _drive(self):
        ui = uio = 0
        for k in self.held:
            ui |= KEYS[k][0]
            uio |= KEYS[k][1]
        self.dut.ui_in.value = ui
        self.dut.uio_in.value = uio | self.buttons

    async def scan(self):
        """Wait until the chip has read the inputs (twice, to be safe)."""
        await ClockCycles(self.dut.clk, 2 * KEY_SCAN + 2 * SAMPLE)

    async def wait_ms(self, t):
        """Wait t milliseconds of note-fade time."""
        await ClockCycles(self.dut.clk, ms(t) // ENV_SPEED)

    async def press(self, *keys):
        self.held |= set(keys)
        self._drive()
        await self.scan()

    async def release(self, *keys):
        self.held -= set(keys)
        self._drive()
        await self.scan()

    async def button(self, mask):
        self.buttons |= mask
        self._drive()
        await self.scan()
        self.buttons &= ~mask
        self._drive()
        await self.scan()

    async def set_sustain(self, on):
        self.buttons = (self.buttons | SUSTAIN) if on else (self.buttons & ~SUSTAIN)
        self._drive()
        await self.scan()

    def display(self):
        return int(self.dut.uo_out.value) & 0x7F

    async def record(self, n):
        """n samples of the filtered audio (see tb.v), centred on 0."""
        out = []
        for _ in range(n):
            await ClockCycles(self.dut.clk, SAMPLE)
            out.append(int(self.dut.level.value) - 96)
        return out


def loudness(x):
    mean = sum(x) / len(x)
    return (sum((v - mean) ** 2 for v in x) / len(x)) ** 0.5


def pitch(x):
    """Frequency from autocorrelation: find the delay at which the wave best
    matches itself (one period), then look for the match k periods later and
    divide by k, which makes the estimate k times more precise. Works even
    when the bright attack has strong overtones."""
    mean = sum(x) / len(x)
    x = [v - mean for v in x]
    n = len(x)
    max_lag = n // 2

    def corr(lag):
        return sum(x[i] * x[i + lag] for i in range(n - max_lag - 1))

    def peak_near(lag):
        """Refine a correlation peak between samples."""
        a, b, c = corr(lag - 1), corr(lag), corr(lag + 1)
        d = a - 2 * b + c
        return lag + (0.5 * (a - c) / d if d != 0 else 0.0)

    r = [corr(lag) for lag in range(max_lag + 2)]
    assert r[0] > 0, "no tone found"
    # first peak that is nearly as high as the best one (avoids octave errors)
    best = max(r[8:max_lag])
    p0 = next(L for L in range(8, max_lag + 1)
              if r[L] >= 0.8 * best and r[L] >= r[L - 1] and r[L] >= r[L + 1])
    k = max_lag // p0
    guess = int(round(k * peak_near(p0)))
    lag = max(range(guess - 2, min(guess + 3, max_lag + 1)), key=lambda L: r[L])
    return FS / (peak_near(lag) / k)


def check_pitch(dut, x, name, octave, tol=0.01):
    hz = pitch(x)
    want = freq(name, octave)
    dut._log.info(f"{name}{octave}: got {hz:.1f} Hz, expected {want:.1f} Hz")
    assert abs(hz - want) / want < tol, f"{name}{octave}: {hz:.1f} Hz vs {want:.1f} Hz"


def samples_for(name, octave, periods=14):
    return int(periods * FS / freq(name, octave)) + 20


@cocotb.test()
async def test_silence_and_display(dut):
    """After reset: octave 4 on the display and a silent audio pin."""
    p = Piano(dut)
    await p.start()
    assert p.display() == DIGIT[4]
    assert int(dut.uio_oe.value) == 0x80
    x = await p.record(64)
    assert loudness(x[4:]) < 2, f"expected silence, got {x}"


@cocotb.test()
async def test_note_and_octave_button(dut):
    """The octave-up button changes the display, and a key plays its note."""
    p = Piano(dut)
    await p.start()
    await p.button(UP)
    assert p.display() == DIGIT[5]
    await p.press("A")
    check_pitch(dut, await p.record(samples_for("A", 5)), "A", 5)
    await p.release("A")


@cocotb.test(skip=GL_TEST)
async def test_all_keys(dut):
    """Each of the 12 keys plays the right pitch."""
    p = Piano(dut)
    await p.start()
    for name in KEYS:
        await p.press(name)
        check_pitch(dut, await p.record(samples_for(name, 4)), name, 4)
        await p.release(name)
        await p.reset()   # silence the fading note before measuring the next


@cocotb.test(skip=GL_TEST)
async def test_octave_range(dut):
    """Octave buttons change the pitch, and stop at 1 and 7."""
    p = Piano(dut)
    await p.start()
    for _ in range(2):
        await p.button(DOWN)
    assert p.display() == DIGIT[2]
    await p.press("A")
    check_pitch(dut, await p.record(samples_for("A", 2)), "A", 2)
    await p.release("A")
    await p.wait_ms(200)
    for _ in range(2):
        await p.button(DOWN)
    assert p.display() == DIGIT[1], "octave should stop at 1"
    for _ in range(7):
        await p.button(UP)
    assert p.display() == DIGIT[7], "octave should stop at 7"
    await p.press("C")
    check_pitch(dut, await p.record(samples_for("C", 7, 20)), "C", 7)
    await p.release("C")
    await p.button(UP | DOWN)   # both at once do nothing
    assert p.display() == DIGIT[7]


@cocotb.test(skip=GL_TEST)
async def test_decay_release_and_sustain(dut):
    """A held note fades slowly, a released note quickly, sustain keeps it."""
    p = Piano(dut)
    await p.start()
    await p.press("A")
    early = loudness(await p.record(400 // ENV_SPEED))
    await p.wait_ms(300)
    later = loudness(await p.record(400 // ENV_SPEED))
    dut._log.info(f"held: {early:.1f}, 0.3 s later {later:.1f}")
    assert later < early * 0.95, "held note should fade"
    assert later > early * 0.4, "held note should still ring"

    await p.release("A")
    await p.wait_ms(150)
    gone = loudness(await p.record(400))
    dut._log.info(f"0.15 s after release: {gone:.1f}")
    assert gone < 2, "released note should stop"

    await p.set_sustain(True)
    await p.press("A")
    await p.release("A")
    await p.wait_ms(150)
    sus = loudness(await p.record(400))
    dut._log.info(f"0.15 s after release with sustain pedal: {sus:.1f}")
    assert sus > early * 0.5, "sustain should keep the note ringing"
    await p.set_sustain(False)
    await p.wait_ms(150)
    assert loudness(await p.record(400)) < 2, "pedal up should stop the note"


def voice_notes(dut):
    """The note held by each voice (read from inside the chip)."""
    return [(int(dut.user_project.vr[i].value) >> 34) & 0xF for i in range(NV)]


def ringing_voices(dut):
    return sum(1 for i in range(NV) if (int(dut.user_project.vr[i].value) >> 18) & 0xFFF)


@cocotb.test(skip=GL_TEST)
async def test_chord_and_voice_stealing(dut):
    """Three keys sound together; a fourth key takes over a voice and plays."""
    p = Piano(dut)
    await p.start()
    await p.press("C")
    one = loudness(await p.record(400))
    await p.release("C")
    await p.wait_ms(150)
    await p.press("C", "E", "G")
    x = await p.record(400)
    chord = loudness(x)
    dut._log.info(f"one note {one:.1f}, chord {chord:.1f}")
    assert chord > one * 1.3, "a chord should be louder than one note"
    assert max(abs(v) for v in x) <= 96, "mix must not overflow"
    assert sorted(voice_notes(dut)) == [0, 4, 7], f"voices hold {voice_notes(dut)}"

    # Another key while the chord is held: B must still sound
    await p.press("B")
    assert 11 in voice_notes(dut), f"B should take over a voice: {voice_notes(dut)}"
    await p.release("C", "E", "G", "B")
    await p.wait_ms(150)
    await p.press("D")
    check_pitch(dut, await p.record(samples_for("D", 4)), "D", 4)


@cocotb.test(skip=GL_TEST)
async def test_repeated_key_reuses_voice(dut):
    """Hitting the same key again restarts its own voice instead of a new one."""
    p = Piano(dut)
    await p.start()
    for _ in range(3):
        await p.press("E")
        await p.release("E")
    assert ringing_voices(dut) == 1, f"expected one ringing voice, got {ringing_voices(dut)}"
