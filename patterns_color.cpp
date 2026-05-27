#include "config.h"
#include "patterns.h"

// ── Rainbow: full HSV rainbow flows across all spokes ─
void rainbowPattern() {
  for (int s = 0; s < NUM_SPOKES; s++) {
    for (int l = 0; l < LEDS_PER_SPOKE; l++) {
      uint8_t hue   = rainbowHue + s*(256/NUM_SPOKES) + l*20;
      uint8_t bright = map(l, 0, LEDS_PER_SPOKE-1, 40, 255);
      setLed(s, l, bright, CHSV(hue, 255, 255));
    }
  }
  rainbowHue += 2;
}

// ── Buddha Burst: Buddhist colors pulse outward ───────
void buddhaBurst() {
  for (int s = 0; s < NUM_SPOKES; s++) {
    for (int l = 0; l < LEDS_PER_SPOKE; l++) {
      int colorIdx   = (l + chasePos) % 5;
      uint8_t bright = map(l, 0, LEDS_PER_SPOKE-1, 60, 255);
      setLed(s, l, bright, BUDDHIST[colorIdx]);
    }
  }
  chasePos = (chasePos + 1) % 5;
}

// ── Color Wipe: fills then wipes each Buddhist color ──
void colorWipe() {
  static int fillCount = 0;
  static int colorIdx  = 0;
  static bool wiping   = false;
  clearAll();
  if (!wiping) {
    for (int i = 0; i < fillCount && i < NUM_LEDS; i++)
      setLed(i/LEDS_PER_SPOKE, i%LEDS_PER_SPOKE, 200, BUDDHIST[colorIdx]);
    if (++fillCount > NUM_LEDS) { wiping=true; fillCount=0; }
  } else {
    int totalOn = NUM_LEDS - fillCount;
    for (int i = 0; i < totalOn; i++)
      setLed(i/LEDS_PER_SPOKE, i%LEDS_PER_SPOKE, 200, BUDDHIST[colorIdx]);
    if (++fillCount > NUM_LEDS) { wiping=false; fillCount=0; colorIdx=(colorIdx+1)%5; }
  }
}

// ── Gradient Flow: smooth color flows spoke to spoke ──
void gradientFlow() {
  for (int s = 0; s < NUM_SPOKES; s++) {
    uint8_t hue = rainbowHue + s*(256/NUM_SPOKES);
    for (int l = 0; l < LEDS_PER_SPOKE; l++) {
      uint8_t bright = map(l, 0, LEDS_PER_SPOKE-1, 50, 220);
      setLed(s, l, bright, CHSV(hue + l*5, 240, 255));
    }
  }
  rainbowHue++;
}

// ── Buddhist Wave: rolling Buddhist color wave ────────
void buddhistWave() {
  for (int s = 0; s < NUM_SPOKES; s++) {
    int colorIdx  = (s + waveOffset) % 5;
    int nextColor = (colorIdx + 1) % 5;
    uint8_t blendAmt = beatsin8(10, 0, 255);
    CRGB color = blend(BUDDHIST[colorIdx], BUDDHIST[nextColor], blendAmt);
    for (int l = 0; l < LEDS_PER_SPOKE; l++) {
      uint8_t bright = map(l, 0, LEDS_PER_SPOKE-1, 60, 220);
      setLed(s, l, bright, color);
    }
  }
  static unsigned long lastWave = 0;
  if (millis() - lastWave > 300) { waveOffset=(waveOffset+1)%5; lastWave=millis(); }
}
