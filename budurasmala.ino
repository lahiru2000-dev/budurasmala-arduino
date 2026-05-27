// ╔══════════════════════════════════════════════════════════╗
// ║              BUDURASMALA LED HALO                        ║
// ║                                                          ║
// ║  Hardware : Arduino Uno                                  ║
// ║  Strip    : 17 × WS2812B strips, 5 LEDs each            ║
// ║  Total    : 85 LEDs on pin 6                             ║
// ║  Wiring   : All strips chained DOUT → DIN               ║
// ║                                                          ║
// ║  HOW TO ADD A NEW PATTERN:                               ║
// ║    1. Write the function in correct .cpp file            ║
// ║    2. Declare it in patterns.h                           ║
// ║    3. Add name to patterns[] array below                 ║
// ║    4. Upload — done!                                     ║
// ╚══════════════════════════════════════════════════════════╝

#include <FastLED.h>
#include "config.h"
#include "patterns.h"

// ── Define all shared variables ───────────────────────────
CRGB leds[NUM_LEDS];

const CRGB BUDDHIST[5] = {
  CRGB(  0,  60, 255),   // Blue
  CRGB(255, 210,   0),   // Yellow
  CRGB(220,   0,   0),   // Red
  CRGB(230, 230, 230),   // White
  CRGB(255,  80,   0),   // Orange
};

int     chasePos     = 0;
int     waveOffset   = 0;
int     spiralOffset = 0;
int     breatheVal   = 0;
int     breatheDir   = 1;
uint8_t rainbowHue   = 0;
int     meteorPos    = 0;
int     bouncePos    = 0;
int     bounceDir    = 1;
int     pingPongPos  = 0;
int     pingPongDir  = 1;

// ╔══════════════════════════════════════════════════════════╗
// ║   PATTERN LIST — only edit this to add new patterns     ║
// ╚══════════════════════════════════════════════════════════╝
typedef void (*PatternFunc)();

PatternFunc patterns[] = {
  // Chase (patterns_chase.cpp)
  chaseInward,        // 0
  chaseOutward,       // 1
  bounceSweep,        // 2
  pingPongSpokes,     // 3
  alternateChase,     // 4
  // Color (patterns_color.cpp)
  rainbowPattern,     // 5
  buddhaBurst,        // 6
  colorWipe,          // 7
  gradientFlow,       // 8
  buddhistWave,       // 9
  // Effects (patterns_effects.cpp)
  spiralBoom,         // 10
  leftToRightSweep,   // 11
  meteorShower,       // 12
  explosionBurst,     // 13
  twinkleStar,        // 14
  // Ambient (patterns_ambient.cpp)
  breatheAll,         // 15
  breatheAlternate,   // 16
  candleFlicker,      // 17
  gentlePulse,        // 18
  oceanWave,          // 19
  // ADD NEW PATTERNS HERE:
  // myNewPattern,    // 20
};

const int NUM_PATTERNS = sizeof(patterns) / sizeof(patterns[0]);

int           patternMode       = 0;
unsigned long lastStep          = 0;
unsigned long lastPatternChange = 0;

void resetState() {
  chasePos=0; waveOffset=0; spiralOffset=0;
  breatheVal=0; breatheDir=1; meteorPos=0;
  bouncePos=0; bounceDir=1; pingPongPos=0; pingPongDir=1;
}

void setup() {
  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(DEFAULT_BRIGHTNESS);
  FastLED.clear();
  FastLED.show();
}

void loop() {
  if (millis() - lastPatternChange > PATTERN_INTERVAL) {
    patternMode = (patternMode + 1) % NUM_PATTERNS;
    lastPatternChange = millis();
    resetState();
    FastLED.clear();
  }
  if (millis() - lastStep >= SPEED) {
    lastStep = millis();
    patterns[patternMode]();
    FastLED.show();
  }
}
