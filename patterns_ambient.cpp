#include "config.h"
#include "patterns.h"

// ── Breathe All: all spokes breathe together ──────────
void breatheAll() {
  breatheVal += breatheDir * 5;
  if (breatheVal >= 255) { breatheVal=255; breatheDir=-1; }
  if (breatheVal <=   0) { breatheVal=0;   breatheDir= 1; }
  for (int s = 0; s < NUM_SPOKES; s++)
    for (int l = 0; l < LEDS_PER_SPOKE; l++)
      setLed(s, l, map(l,0,LEDS_PER_SPOKE-1,20,breatheVal), spokeColor(s));
}

// ── Breathe Alternate: odd/even spokes opposite ───────
void breatheAlternate() {
  breatheVal += breatheDir * 4;
  if (breatheVal >= 255) { breatheVal=255; breatheDir=-1; }
  if (breatheVal <=   0) { breatheVal=0;   breatheDir= 1; }
  for (int s = 0; s < NUM_SPOKES; s++) {
    uint8_t bv = (s%2==0) ? breatheVal : (255-breatheVal);
    for (int l = 0; l < LEDS_PER_SPOKE; l++)
      setLed(s, l, map(l,0,LEDS_PER_SPOKE-1,15,bv), spokeColor(s));
  }
}

// ── Candle Flicker: warm candle flame effect ──────────
void candleFlicker() {
  for (int s = 0; s < NUM_SPOKES; s++) {
    uint8_t flicker = random8(120, 255);
    for (int l = 0; l < LEDS_PER_SPOKE; l++)
      setLed(s, l, map(l,0,LEDS_PER_SPOKE-1,30,flicker), CHSV(random8(5,25),220,255));
  }
}

// ── Gentle Pulse: each spoke pulses at different rate ─
void gentlePulse() {
  for (int s = 0; s < NUM_SPOKES; s++) {
    uint8_t bpm    = 6 + (s%4)*2;
    uint8_t pulseV = beatsin8(bpm, 20, 240, 0, s*15);
    for (int l = 0; l < LEDS_PER_SPOKE; l++)
      setLed(s, l, map(l,0,LEDS_PER_SPOKE-1,pulseV/4,pulseV), spokeColor(s));
  }
}

// ── Ocean Wave: slow calming blue-green wave ──────────
void oceanWave() {
  for (int s = 0; s < NUM_SPOKES; s++) {
    uint8_t waveVal = beatsin8(8, 30, 255, 0, s*(256/NUM_SPOKES));
    uint8_t hue     = 140 + beatsin8(5, 0, 20, 0, s*10);
    for (int l = 0; l < LEDS_PER_SPOKE; l++)
      setLed(s, l, map(l,0,LEDS_PER_SPOKE-1,waveVal/4,waveVal), CHSV(hue,240,255));
  }
}
