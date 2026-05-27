#include "config.h"
#include "patterns.h"

// ── Chase Inward: outer tip → inner base ──────────────
void chaseInward() {
  for (int s = 0; s < NUM_SPOKES; s++) {
    for (int l = 0; l < LEDS_PER_SPOKE; l++) {
      int dist = ((LEDS_PER_SPOKE-1-l) - chasePos + LEDS_PER_SPOKE*10) % LEDS_PER_SPOKE;
      uint8_t b = dist==0 ? 255 : dist<LEDS_PER_SPOKE ? map(dist,1,LEDS_PER_SPOKE-1,200,20) : 10;
      setLed(s, l, b, spokeColor(s));
    }
  }
  chasePos = (chasePos + 1) % LEDS_PER_SPOKE;
}

// ── Chase Outward: inner base → outer tip ─────────────
void chaseOutward() {
  for (int s = 0; s < NUM_SPOKES; s++) {
    for (int l = 0; l < LEDS_PER_SPOKE; l++) {
      int dist = (l - chasePos + LEDS_PER_SPOKE*10) % LEDS_PER_SPOKE;
      uint8_t b = dist==0 ? 255 : dist<LEDS_PER_SPOKE ? map(dist,1,LEDS_PER_SPOKE-1,200,20) : 10;
      setLed(s, l, b, spokeColor(s));
    }
  }
  chasePos = (chasePos + 1) % LEDS_PER_SPOKE;
}

// ── Bounce Sweep: dot bounces back and forth ──────────
void bounceSweep() {
  for (int s = 0; s < NUM_SPOKES; s++) {
    for (int l = 0; l < LEDS_PER_SPOKE; l++) {
      int d = abs(l - bouncePos);
      uint8_t b = d==0 ? 255 : d==1 ? 120 : d==2 ? 40 : 8;
      setLed(s, l, b, spokeColor(s));
    }
  }
  bouncePos += bounceDir;
  if (bouncePos >= LEDS_PER_SPOKE-1) bounceDir = -1;
  if (bouncePos <= 0)                 bounceDir =  1;
}

// ── Ping Pong Spokes: column bounces left ↔ right ─────
void pingPongSpokes() {
  for (int s = 0; s < NUM_SPOKES; s++) {
    int d = abs(s - pingPongPos);
    uint8_t sb = d==0 ? 255 : d==1 ? 160 : d==2 ? 60 : 8;
    for (int l = 0; l < LEDS_PER_SPOKE; l++) {
      uint8_t lb = map(l, 0, LEDS_PER_SPOKE-1, 60, 255);
      setLed(s, l, scale8(sb, lb), spokeColor(s));
    }
  }
  pingPongPos += pingPongDir;
  if (pingPongPos >= NUM_SPOKES-1) pingPongDir = -1;
  if (pingPongPos <= 0)             pingPongDir =  1;
}

// ── Alternate Chase: odd/even spokes opposite ─────────
void alternateChase() {
  for (int s = 0; s < NUM_SPOKES; s++) {
    for (int l = 0; l < LEDS_PER_SPOKE; l++) {
      int dist;
      if (s % 2 == 0)
        dist = ((LEDS_PER_SPOKE-1-l) - chasePos + LEDS_PER_SPOKE*10) % LEDS_PER_SPOKE;
      else
        dist = (l - chasePos + LEDS_PER_SPOKE*10) % LEDS_PER_SPOKE;
      uint8_t b = dist==0 ? 255 : dist<LEDS_PER_SPOKE ? map(dist,1,LEDS_PER_SPOKE-1,180,15) : 8;
      setLed(s, l, b, spokeColor(s));
    }
  }
  chasePos = (chasePos + 1) % LEDS_PER_SPOKE;
}
