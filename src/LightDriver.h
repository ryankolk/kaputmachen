#ifndef LIGHTDRIVER_H
#define LIGHTDRIVER_H

#include <FastLED.h>

class LightDriver
{
public:
  LightDriver();

  void setColor(int circleIndex, int r, int g, int b);
  void setColor(int circleIndex, int lightIndex, int r, int g, int b);
  bool cycleSegment(int circleIndex, int r, int g, int b);
  void cycleAllSegments(int r, int g, int b);
  void setIdleColor(int circleIndex, int r, int g, int b);
  // void setAnimation(int circleIndex, void (*animationFunc)(CRGB *, int));
  void update();
  void clearBuffer();

private:
  CRGB *leds;
  int numCircles;
  int ledsPerCircle;
  int totalLeds;
  CRGB *idleColors;
  void (**animations)(CRGB *, int);

  void applyIdleColors();
  unsigned long previousMillis = 0;
  unsigned int position = 0;
};

#endif // LIGHTDRIVER_H

// #ifndef ANIMATIONS_H
// #define ANIMATIONS_H

// #include <FastLED.h>

// void exampleAnimation(CRGB *leds, int numLeds)
// {
//   static uint8_t hue = 0;
//   for (int i = 0; i < numLeds; ++i)
//   {
//     leds[i] = CHSV(hue++, 255, 255);
//   }
//   FastLED.delay(20);
// }

// #endif // ANIMATIONS_H