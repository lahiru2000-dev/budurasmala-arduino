#pragma once
#include <FastLED.h>

// ╔══════════════════════════════════════════════════════╗
// ║   BUDURASMALA CONFIG — only edit this for hardware   ║
// ╚══════════════════════════════════════════════════════╝

#define LED_PIN         6
#define NUM_SPOKES      17
#define LEDS_PER_SPOKE  5
#define NUM_LEDS        (NUM_SPOKES * LEDS_PER_SPOKE)  // 85

#define SPEED              60    // ms per frame
#define PATTERN_INTERVAL   9000  // ms before next pattern

// USB power keep ≤120. External PSU: up to 255
#define DEFAULT_BRIGHTNESS  120

extern const CRGB BUDDHIST[5];
extern CRGB leds[NUM_LEDS];

extern int     chasePos;
extern int     waveOffset;
extern int     spiralOffset;
extern int     breatheVal;
extern int     breatheDir;
extern uint8_t rainbowHue;
extern int     meteorPos;
extern int     bouncePos;
extern int     bounceDir;
extern int     pingPongPos;
extern int     pingPongDir;

inline int idx(int s, int l)            { return s * LEDS_PER_SPOKE + l; }
inline CRGB spokeColor(int s)           { return BUDDHIST[s % 5]; }
inline void setLed(int s, int l, uint8_t bright, CRGB color) {
  color.nscale8(bright);
  leds[idx(s, l)] = color;
}
inline void clearAll() { fill_solid(leds, NUM_LEDS, CRGB::Black); }
