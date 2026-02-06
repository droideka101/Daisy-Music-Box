#include <Arduino.h>

#define MELODY_BUZZER 9   // PB1 (Timer1)
#define BASS_BUZZER   3   // PD3 (Timer2)

// ---------------- TEMPO ----------------
#define BPM 120

unsigned long noteLengthMs(uint8_t noteVal) {
  return (60000UL / BPM) * 4 / noteVal;
}

// ---------------- MELODY ----------------
int melodyNotes[] = { 440, 494, 523, 0, 523 };
uint8_t melodyDur[] = { 4, 4, 2, 4, 2 };

// ---------------- BASS ----------------
int bassNotes[] = { 110, 110, 98, 0 };
uint8_t bassDur[] = { 2, 2, 2, 2 };

const int melodyLen = sizeof(melodyNotes) / sizeof(int);
const int bassLen   = sizeof(bassNotes) / sizeof(int);

volatile bool melodyToggle = false;
volatile bool bassToggle   = false;

unsigned long melodyNext = 0;
unsigned long bassNext   = 0;

int melodyIndex = 0;
int bassIndex   = 0;

// ---------------- TIMER SETUP ----------------
void setTimer1Freq(int freq) {
  if (freq <= 0) {
    TIMSK1 &= ~_BV(OCIE1A);
    return;
  }
  OCR1A = (16000000 / (2 * 8 * freq)) - 1;
  TIMSK1 |= _BV(OCIE1A);
}

void setTimer2Freq(int freq) {
  if (freq <= 0) {
    TIMSK2 &= ~_BV(OCIE2A);
    return;
  }
  OCR2A = (16000000 / (2 * 64 * freq)) - 1;
  TIMSK2 |= _BV(OCIE2A);
}

void setup() {
  pinMode(MELODY_BUZZER, OUTPUT);
  pinMode(BASS_BUZZER, OUTPUT);

  // -------- TIMER1 (MELODY) --------
  TCCR1A = 0;
  TCCR1B = _BV(WGM12) | _BV(CS11); // CTC, prescaler 8

  // -------- TIMER2 (BASS) --------
  TCCR2A = _BV(WGM21);
  TCCR2B = _BV(CS22); // prescaler 64

  setTimer1Freq(melodyNotes[0]);
  setTimer2Freq(bassNotes[0]);

  melodyNext = millis() + noteLengthMs(melodyDur[0]);
  bassNext   = millis() + noteLengthMs(bassDur[0]);
}

void loop() {
  unsigned long now = millis();

  if (now >= melodyNext) {
    melodyIndex = (melodyIndex + 1) % melodyLen;
    setTimer1Freq(melodyNotes[melodyIndex]);
    melodyNext = now + noteLengthMs(melodyDur[melodyIndex]);
  }

  if (now >= bassNext) {
    bassIndex = (bassIndex + 1) % bassLen;
    setTimer2Freq(bassNotes[bassIndex]);
    bassNext = now + noteLengthMs(bassDur[bassIndex]);
  }
}

// ---------------- ISRs ----------------
ISR(TIMER1_COMPA_vect) {
  PORTB ^= _BV(PORTB1); // Pin 9 toggle
}

ISR(TIMER2_COMPA_vect) {
  PORTD ^= _BV(PORTD3); // Pin 3 toggle
}
