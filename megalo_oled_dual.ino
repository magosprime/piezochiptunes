\
// OLED + Dual-voice MEGALOVANIA (SSD1306 I2C + Timers on D9/D11)
// Place this .ino and 'sans_head_64x48.h' in the same sketch folder.

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "sans_head_64x48.h"  // generated bitmap

// ---- OLED ----
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET   -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ---- Music (compact tables) ----
const uint16_t FREQ[] PROGMEM = {
  0, 9, 9, 10, 10, 11, 12, 12, 13, 14, 15, 15, 16, 17, 18, 19,
  21, 22, 23, 24, 26, 28, 29, 31, 33, 35, 37, 39, 41, 44, 46, 49,
  52, 55, 58, 62, 65, 69, 73, 78, 82, 87, 92, 98, 104, 110, 117, 123,
  131, 139, 147, 156, 165, 175, 185, 196, 208, 220, 233, 247, 262, 277, 294, 311,
  330, 349, 370, 392, 415, 440, 466, 494, 523, 554, 587, 622, 659, 698, 740, 784,
  831, 880, 932, 988, 1047, 1109, 1175, 1245, 1319, 1397, 1480, 1568, 1661, 1760, 1865, 1976,
  2093, 2217, 2349, 2489, 2637, 2794, 2960, 3136, 3322, 3520, 3729, 3951, 4186, 4435, 4699, 4978,
  5274, 5588, 5920, 6272, 6645, 7040, 7459, 7902, 8372, 8870, 9397, 9956, 10548, 11175, 11840, 12544
};

const uint8_t MIDI[] PROGMEM = {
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

const uint8_t DEN[] PROGMEM = {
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

static_assert(sizeof(MIDI)/sizeof(MIDI[0]) == sizeof(DEN)/sizeof(DEN[0]), "MIDI & DEN must match");

#define TEMPO_BPM   120
#define GAP_FRAC    0.12
#define HARM_SEMITONES 7

// Timing (integer arithmetic)
static inline unsigned msForDenom(uint8_t d, int bpm) {
  unsigned quarter = 60000UL / bpm;
  unsigned ms = (quarter * 4UL) / d;
  if (ms < 10) ms = 10;
  return ms;
}

// ---- Dual timers ----
#define PIN_VOICE_A 9
#define PIN_VOICE_B 11

void startToneT1(uint16_t freq) {
  if (!freq) { TCCR1A=0; TCCR1B=0; digitalWrite(PIN_VOICE_A,LOW); return; }
  pinMode(PIN_VOICE_A, OUTPUT);
  struct { uint16_t div; uint8_t cs; } opts[] = {
    {1, _BV(CS10)}, {8, _BV(CS11)}, {64, _BV(CS11)|_BV(CS10)},
    {256, _BV(CS12)}, {1024, _BV(CS12)|_BV(CS10)}
  };
  uint32_t ocr=0; uint8_t cs=0;
  for (uint8_t i=0;i<5;++i) { ocr=(F_CPU/(2UL*opts[i].div*freq))-1; if (ocr<=65535) { cs=opts[i].cs; break; } }
  if (!cs) { cs=_BV(CS12)|_BV(CS10); ocr=65535; }
  TCCR1A=_BV(COM1A0); TCCR1B=_BV(WGM12)|cs; OCR1A=(uint16_t)ocr;
}
void stopToneT1() { TCCR1A=0; TCCR1B=0; digitalWrite(PIN_VOICE_A,LOW); }

void startToneT2(uint16_t freq) {
  if (!freq) { TCCR2A=0; TCCR2B=0; digitalWrite(PIN_VOICE_B,LOW); return; }
  pinMode(PIN_VOICE_B, OUTPUT);
  struct { uint16_t div; uint8_t cs; } opts[] = {
    {1,_BV(CS20)}, {8,_BV(CS21)}, {32,_BV(CS21)|_BV(CS20)},
    {64,_BV(CS22)}, {128,_BV(CS22)|_BV(CS20)}, {256,_BV(CS22)|_BV(CS21)},
    {1024,_BV(CS22)|_BV(CS21)|_BV(CS20)}
  };
  uint32_t ocr=0; uint8_t cs=0;
  for (uint8_t i=0;i<7;++i) { ocr=(F_CPU/(2UL*opts[i].div*freq))-1; if (ocr<=255) { cs=opts[i].cs; break; } }
  if (!cs) { cs=_BV(CS22)|_BV(CS21)|_BV(CS20); ocr=255; }
  TCCR2A=_BV(COM2A0); TCCR2B=0; OCR2A=(uint8_t)ocr; TCCR2B=_BV(WGM21)|cs;
}
void stopToneT2() { TCCR2A=0; TCCR2B=0; digitalWrite(PIN_VOICE_B,LOW); }

// ---- Setup ----
void setup() {
  // OLED init (I2C on A4/A5). Address 0x3C is common on 0.96" yellow/blue OLEDs.
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { for(;;); }
  display.clearDisplay();
  // Draw head centered near top (yellow band is the top ~16px on many modules)
  int x = (SCREEN_WIDTH - SANS_W) / 2;
  int y = 2;
  display.drawBitmap(x, y, sans_head_bits, SANS_W, SANS_H, SSD1306_WHITE);
  display.display();

  // Music
  const size_t N = sizeof(MIDI)/sizeof(MIDI[0]);
  for (size_t i=0;i<N;++i) {
    uint8_t m0 = pgm_read_byte_near(&MIDI[i]);
    uint8_t d  = pgm_read_byte_near(&DEN[i]);
    uint8_t m1 = (m0==0)?0:(uint8_t)max(1, min(127, (int)m0 + HARM_SEMITONES));

    uint16_t fA = (m0==0)?0:pgm_read_word_near(&FREQ[m0]);
    uint16_t fB = (m1==0)?0:pgm_read_word_near(&FREQ[m1]);

    unsigned dur = msForDenom(d, TEMPO_BPM);
    unsigned on  = (unsigned)(dur * (1.0 - GAP_FRAC));

    startToneT1(fA);
    startToneT2(fB);
    delay(on);
    stopToneT1();
    stopToneT2();
    delay(dur - on);
  }
  stopToneT1(); stopToneT2();
}

void loop() {}
