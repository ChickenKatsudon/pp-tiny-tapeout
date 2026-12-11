## How it works

This is a small electric piano. It can play **3 notes at once** and has a soft,
bell-like "tine" sound that rings out and fades, like the electric pianos of the
70s and 80s.

- **12 keys** cover one octave (C to B). Two buttons move the keyboard **up or
  down an octave** (octaves 1 to 7, shown on the 7-segment display), and a
  **sustain pedal** input keeps notes ringing after you let go.
- Every 192 clock cycles (52 kHz) the chip makes one audio sample. Those 192
  cycles are split into 3 slots of 64, one per voice. The 3 voices sit in a ring
  of registers that turns by one each slot, so one shared circuit (a sine table
  and a small shift-and-add multiplier) computes all three voices in turn.
- Each voice is a tiny **FM synthesizer**: a sine wave whose phase is bent by
  another sine wave of the same pitch. The bending is strong just after a key is
  hit (bright attack) and dies away faster than the volume, so the note mellows
  as it rings.
- The **volume envelope** jumps to full when a key is hit, fades slowly
  (about 1.7 s time constant) while the key or pedal is held, and fades quickly
  (about 50 ms) when you let go.
- When all 3 voices are busy, a new key takes over one of them.
  Hitting a key that is still ringing re-strikes its own voice.
- The voices are mixed by playing each one's output in turn during the next
  slot, through a 1-bit **sigma-delta (PDM)** stage running at 10 MHz. Smoothing that stream with a resistor and capacitor gives the audio.
- Keys and buttons are read every 6.6 ms, which also filters out button bounce.

## How to test

1. Select the project in the Tiny Tapeout Commander app (or with the demo
   board's MicroPython SDK) and set the clock to **10 MHz**. Reset it.
2. The 7-segment display shows **4** (the starting octave).
3. Flip one of the 8 input switches (C to G) on: you hear that note. Flip a few on
   together to play a chord (up to 3 notes).
4. Press OCTAVE_UP / OCTAVE_DOWN to change octave; the display follows.
5. Hold SUSTAIN while releasing keys and the notes keep ringing.

### Pins

| Pin | What it does |
|-----|--------------|
| ui[0]..ui[7] | Keys C, C#, D, D#, E, F, F#, G (1 = pressed) |
| uio[0]..uio[3] | Keys G#, A, A#, B (inputs, 1 = pressed) |
| uio[4] | Octave up button (one step per press) |
| uio[5] | Octave down button (one step per press) |
| uio[6] | Sustain pedal (1 = pedal down) |
| uio[7] | Audio out (1-bit PDM) |
| uo[7] | Audio out (same signal) |
| uo[0]..uo[6] | 7-segment display: current octave number |

### Wiring on the demo board

- **Keys C to G:** the demo board's 8 DIP switches are already on ui[0..7].
- **Keys G# to B, octave buttons, sustain:** push buttons (or a foot switch for
  sustain) from the bidirectional (uio) Pmod header pins to 3.3 V, each with a
  10 kΩ pull-down resistor to ground, so the pin reads 0 when not pressed.
- **Sound:** either plug in an audio Pmod that takes its signal from uio[7]
  (the Tiny Tapeout audio Pmod pin), or build a simple filter on the audio pin:

  ```
  uo[7] or uio[7] ---[ 1 kΩ ]---+---> to amplifier / powered speaker / headphones
                                |
                              [10 nF]
                                |
                               GND
  ```

  For headphones, put a 10 µF capacitor in series to block the DC, and keep the
  volume low at first.

## External hardware

- 4 push buttons for keys G#, A, A#, B, 2 push buttons for octave up/down, and
  an optional sustain switch or foot pedal (with 10 kΩ pull-down resistors).
- An audio Pmod, or a 1 kΩ resistor + 10 nF capacitor and an amplified speaker
  or headphones.
