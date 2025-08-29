\
/*
  Metro Mini (ATmega328P) — Dual-voice chiptune piezos on D9 & D11
  Voice A: D9 (Timer1 / OC1A, 16-bit)
  Voice B: D11 (Timer2 / OC2A, 8-bit)

  This file was generated from your uploaded lists:
    - megalovania_melody.py (len=344)
    - megalovania_durations_corrected.py (len=344)

  Wiring:
    Piezo #1 (+) -> D9 through 220–1k resistor; (-) -> GND
    Piezo #2 (+) -> D11 through 220–1k resistor; (-) -> GND
*/

#include <Arduino.h>
#include <avr/pgmspace.h>

#define PIN_VOICE_A 9    // OC1A
#define PIN_VOICE_B 11   // OC2A

#define TEMPO_BPM   120
#define GAP_FRAC    0.12 // fraction of note as silent gap
#define HARM_SEMITONES  7 // +7 = perfect fifth; try -12 for octave down

const uint16_t midi[] PROGMEM = {
  50, 50, 62, 57, 0, 56, 55, 53, 50, 53, 55, 48, 48, 62, 57, 0,
  56, 55, 53, 50, 53, 55, 47, 47, 62, 57, 0, 56, 55, 53, 50, 53,
  55, 46, 46, 62, 57, 0, 56, 55, 53, 50, 53, 55, 50, 50, 62, 57,
  0, 56, 55, 53, 50, 53, 55, 48, 48, 62, 57, 0, 56, 55, 53, 50,
  53, 55, 47, 47, 62, 57, 0, 56, 55, 53, 50, 53, 55, 46, 46, 62,
  57, 0, 56, 55, 53, 50, 53, 55, 62, 62, 74, 69, 0, 68, 67, 65,
  62, 65, 67, 60, 60, 74, 69, 0, 68, 67, 65, 62, 65, 67, 59, 59,
  74, 69, 0, 68, 67, 65, 62, 65, 67, 58, 58, 74, 69, 0, 68, 67,
  65, 62, 65, 67, 62, 62, 74, 69, 0, 68, 67, 65, 62, 65, 67, 60,
  60, 74, 69, 0, 68, 67, 65, 62, 65, 67, 59, 59, 74, 69, 0, 68,
  67, 65, 62, 65, 67, 58, 58, 74, 69, 0, 68, 67, 65, 62, 65, 67,
  65, 65, 65, 65, 65, 62, 62, 62, 65, 65, 65, 67, 68, 67, 65, 62,
  65, 67, 0, 65, 65, 65, 67, 68, 69, 72, 69, 74, 74, 74, 69, 74,
  72, 65, 65, 65, 65, 65, 62, 62, 62, 65, 65, 65, 65, 62, 65, 64,
  62, 60, 0, 67, 64, 62, 62, 62, 62, 53, 55, 58, 60, 62, 65, 72,
  0, 65, 62, 65, 67, 68, 67, 65, 62, 68, 67, 65, 62, 65, 65, 65,
  68, 69, 72, 69, 68, 67, 65, 62, 64, 65, 67, 69, 72, 73, 68, 68,
  67, 65, 67, 53, 55, 57, 65, 64, 62, 64, 65, 67, 64, 69, 69, 67,
  65, 63, 61, 63, 0, 65, 62, 65, 67, 68, 67, 65, 62, 68, 67, 65,
  62, 65, 65, 65, 68, 69, 72, 69, 68, 67, 65, 62, 64, 65, 67, 69,
  72, 73, 68, 68, 67, 65, 67, 53, 55, 57, 65, 64, 62, 64, 65, 67,
  64, 69, 69, 67, 65, 63, 61, 63
};

const uint8_t denoms[] PROGMEM = {
  16, 16, 8, 6, 32, 8, 8, 8, 16, 16, 16, 16, 16, 8, 6, 32,
  8, 8, 8, 16, 16, 16, 16, 16, 8, 6, 32, 8, 8, 8, 16, 16,
  16, 16, 16, 8, 6, 32, 8, 8, 8, 16, 16, 16, 16, 16, 8, 6,
  32, 8, 8, 8, 16, 16, 16, 16, 16, 8, 6, 32, 8, 8, 8, 16,
  16, 16, 16, 16, 8, 6, 32, 8, 8, 8, 16, 16, 16, 16, 16, 8,
  6, 32, 8, 8, 8, 16, 16, 16, 16, 16, 8, 6, 32, 8, 8, 8,
  16, 16, 16, 16, 16, 8, 6, 32, 8, 8, 8, 16, 16, 16, 16, 16,
  8, 6, 32, 8, 8, 8, 16, 16, 16, 16, 16, 8, 6, 32, 8, 8,
  8, 16, 16, 16, 16, 16, 8, 6, 32, 8, 8, 8, 16, 16, 16, 8,
  16, 8, 8, 8, 8, 4, 16, 8, 16, 8, 8, 8, 16, 16, 16, 16,
  16, 8, 8, 16, 8, 8, 8, 8, 8, 8, 8, 8, 16, 16, 16, 2,
  8, 16, 8, 8, 8, 8, 4, 16, 8, 16, 8, 8, 8, 8, 8, 16,
  8, 16, 8, 8, 8, 8, 8, 8, 8, 16, 8, 15, 8, 8, 2, 3,
  16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 8, 2, 16, 8,
  16, 8, 16, 16, 16, 16, 16, 16, 8, 8, 8, 8, 8, 8, 16, 16,
  16, 2, 8, 8, 8, 8, 4, 4, 4, 4, 4, 4, 2, 8, 8, 8,
  8, 2, 2, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
  8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
  8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
  8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
  8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
  8, 8, 8, 8, 8, 8, 8, 8
};

static_assert(sizeof(midi)/sizeof(midi[0]) == sizeof(denoms)/sizeof(denoms[0]), "midi & denoms must match");

// ------ Helpers ------
static inline unsigned midiToFreq(uint16_t m) {
  if (m == 0) return 0;
  double f = 440.0 * pow(2.0, ((int)m - 69) / 12.0);
  return (unsigned)(f + 0.5);
}
static inline unsigned msForDenom(uint8_t d, int bpm) {
  double q = 60000.0 / bpm;           // quarter-note ms
  double ms = q * (4.0 / (double)d);  // 4=quarter, 8=eighth, ...
  if (ms < 10) ms = 10;
  return (unsigned)(ms + 0.5);
}

// ------ Timer1 (D9 / OC1A) control ------
void startToneT1(unsigned freq) {
  if (freq == 0) { TCCR1A = 0; TCCR1B = 0; digitalWrite(PIN_VOICE_A, LOW); return; }
  pinMode(PIN_VOICE_A, OUTPUT);
  struct { uint16_t div; uint8_t cs; } opts[] = {
    {1,   _BV(CS10)},
    {8,   _BV(CS11)},
    {64,  _BV(CS11)|_BV(CS10)},
    {256, _BV(CS12)},
    {1024,_BV(CS12)|_BV(CS10)}
  };
  uint32_t ocr = 0; uint8_t csBits = 0;
  for (uint8_t i=0; i<5; ++i) {
    ocr = (F_CPU / (2UL * opts[i].div * freq)) - 1;
    if (ocr <= 65535UL) { csBits = opts[i].cs; break; }
  }
  if (!csBits) { csBits = _BV(CS12)|_BV(CS10); ocr = 65535; }
  TCCR1A = _BV(COM1A0);                  // Toggle OC1A on compare
  TCCR1B = _BV(WGM12) | csBits;          // CTC mode
  OCR1A  = (uint16_t)ocr;
}

void stopToneT1() { TCCR1A = 0; TCCR1B = 0; digitalWrite(PIN_VOICE_A, LOW); }

// ------ Timer2 (D11 / OC2A) control ------
void startToneT2(unsigned freq) {
  if (freq == 0) { TCCR2A = 0; TCCR2B = 0; digitalWrite(PIN_VOICE_B, LOW); return; }
  pinMode(PIN_VOICE_B, OUTPUT);
  struct { uint16_t div; uint8_t cs; } opts[] = {
    {1,    _BV(CS20)},
    {8,    _BV(CS21)},
    {32,   _BV(CS21)|_BV(CS20)},
    {64,   _BV(CS22)},
    {128,  _BV(CS22)|_BV(CS20)},
    {256,  _BV(CS22)|_BV(CS21)},
    {1024, _BV(CS22)|_BV(CS21)|_BV(CS20)}
  };
  uint32_t ocr = 0; uint8_t csBits = 0;
  for (uint8_t i=0; i<7; ++i) {
    ocr = (F_CPU / (2UL * opts[i].div * (uint32_t)freq)) - 1;
    if (ocr <= 255UL) { csBits = opts[i].cs; break; }
  }
  if (!csBits) { csBits = _BV(CS22)|_BV(CS21)|_BV(CS20); ocr = 255; }
  TCCR2A = _BV(COM2A0);                 // Toggle OC2A on compare
  TCCR2B = 0;
  OCR2A  = (uint8_t)ocr;
  TCCR2B = _BV(WGM21) | csBits;         // CTC mode
}

void stopToneT2() { TCCR2A = 0; TCCR2B = 0; digitalWrite(PIN_VOICE_B, LOW); }

void setup() {
  pinMode(PIN_VOICE_A, OUTPUT);
  pinMode(PIN_VOICE_B, OUTPUT);

  const size_t N = sizeof(midi)/sizeof(midi[0]);
  for (size_t i=0; i<N; ++i) {
    uint16_t m0   = pgm_read_word_near(&midi[i]);
    uint8_t  dnom = pgm_read_byte_near(&denoms[i]);

    // Voice A (lead)
    unsigned fA = midiToFreq(m0);

    // Voice B (simple harmony)
    uint16_t m1 = (m0 == 0) ? 0 : (uint16_t)max(1, min(127, (int)m0 + HARM_SEMITONES));
    unsigned fB = midiToFreq(m1);

    unsigned dur = msForDenom(dnom, TEMPO_BPM);
    unsigned onMs = (unsigned)(dur * (1.0 - GAP_FRAC));

    // Start both voices
    startToneT1(fA);
    startToneT2(fB);

    // Hold note, then gate off
    delay(onMs);
    stopToneT1();
    stopToneT2();

    // Gap before next note
    delay(dur - onMs);
  }

  stopToneT1();
  stopToneT2();
}

void loop() {}
