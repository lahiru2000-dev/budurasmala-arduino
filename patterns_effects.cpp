#include "config.h"
#include "patterns.h"

// ── Spiral Boom: rainbow diagonal spiral ──────────────
void spiralBoom() {
  for (int s = 0; s < NUM_SPOKES; s++) {
    for (int l = 0; l < LEDS_PER_SPOKE; l++) {
      int diag = (s*2 + l) % NUM_SPOKES;
      int dist = (diag - spiralOffset + NUM_SPOKES*10) % NUM_SPOKES;
      uint8_t bright = dist==0 ? 255
                     : dist<3 ? map(dist,1,2,180,70)
                     : dist<6 ? map(dist,3,5,50,10) : 5;
      setLed(s, l, bright, CHSV(rainbowHue + s*15 + l*10, 255, 255));
    }
  }
  spiralOffset = (spiralOffset+1) % NUM_SPOKES;
  rainbowHue  += 3;
}

// ── Left to Right Sweep: column sweeps L → R ─────────
void leftToRightSweep() {
  for (int s = 0; s < NUM_SPOKES; s++) {
    int dist = (s - waveOffset + NUM_SPOKES*10) % NUM_SPOKES;
    uint8_t sb = dist==0?255 : dist==1?180 : dist==2?90 : dist==3?35 : 8;
    for (int l = 0; l < LEDS_PER_SPOKE; l++) {
      uint8_t lb = map(l, 0, LEDS_PER_SPOKE-1, 60, 255);
      setLed(s, l, scale8(sb, lb), spokeColor(s));
    }
  }
  waveOffset = (waveOffset+1) % NUM_SPOKES;
}

// ── Meteor Shower: meteors streak outer → inner ───────
void meteorShower() {
  for (int i = 0; i < NUM_LEDS; i++) leds[i].fadeToBlackBy(60);
  for (int s = 0; s < NUM_SPOKES; s++) {
    int pos = (meteorPos + s*2) % (LEDS_PER_SPOKE*2);
    if (pos < LEDS_PER_SPOKE) {
      int lp = LEDS_PER_SPOKE - 1 - pos;
      if (lp >= 0)   setLed(s, lp,   255, CRGB(255,255,200));
      if (lp+1 < LEDS_PER_SPOKE) setLed(s, lp+1, 120, spokeColor(s));
      if (lp+2 < LEDS_PER_SPOKE) setLed(s, lp+2,  40, spokeColor(s));
    }
  }
  meteorPos = (meteorPos+1) % (LEDS_PER_SPOKE*2);
}

// ── Explosion Burst: burst explodes from center ───────
void explosionBurst() {
  for (int s = 0; s < NUM_SPOKES; s++) {
    for (int l = 0; l < LEDS_PER_SPOKE; l++) {
      int d = abs(l - chasePos);
      uint8_t b = d==0?255 : d==1?150 : d==2?50 : 5;
      uint8_t hue = map(l, 0, LEDS_PER_SPOKE-1, 45, 0);
      setLed(s, l, b, CHSV(hue, 255, 255));
    }
  }
  chasePos = (chasePos+1) % LEDS_PER_SPOKE;
}

// ── Twinkle Star: random LEDs twinkle like stars ──────
void twinkleStar() {
  for (int i = 0; i < NUM_LEDS; i++) leds[i].fadeToBlackBy(15);
  if (random8() < 60) {
    int s=random8(NUM_SPOKES), l=random8(LEDS_PER_SPOKE);
    setLed(s, l, random8(150,255), spokeColor(s));
  }
  if (random8() < 20) {
    int s=random8(NUM_SPOKES), l=random8(LEDS_PER_SPOKE);
    setLed(s, l, 255, CRGB::White);
  }
}
