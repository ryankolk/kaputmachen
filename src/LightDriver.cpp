#include "LightDriver.h"
#include "main.h"
LightDriver::LightDriver() : numCircles(NUMSEGMENTS), ledsPerCircle(PIXELSPERSEGMENT), totalLeds(PIXELSPERSEGMENT * NUMSEGMENTS)
{
  leds = new CRGB[totalLeds];
  idleColors = new CRGB[numCircles];
  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, (PIXELSPERSEGMENT * NUMSEGMENTS));
  FastLED.setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(50);
  for (int i = 0; i < numCircles; ++i)
  {
    idleColors[i] = CRGB::Black;
  }
  for (int i = 0; i < PIXELSPERSEGMENT * NUMSEGMENTS; i++)
  {
    leds[i].r = 0;
    leds[i].g = 0;
    leds[i].b = 0;
  }

  FastLED.show();
}

void LightDriver::setColor(int circleIndex, int r, int g, int b)
{
  if (circleIndex < 0 || circleIndex >= numCircles)
    return;

  for (int i = 0; i < ledsPerCircle; i++)
  {
    leds[circleIndex * ledsPerCircle + i] = CRGB(r, g, b);
  }
}

void LightDriver::setColor(int circleIndex, int lightIndex, int r, int g, int b)
{
  if (circleIndex < 0 || circleIndex >= numCircles)
    return;
  if (lightIndex < 0 || lightIndex >= ledsPerCircle)
    return;
  leds[circleIndex * ledsPerCircle + lightIndex] = CRGB(r, g, b);
}

void LightDriver::setIdleColor(int circleIndex, int r, int g, int b)
{
  if (circleIndex < 0 || circleIndex >= numCircles)
    return;

  idleColors[circleIndex] = CRGB(r, g, b);
}

// void LightDriver::setAnimation(int circleIndex, void (*animationFunc)(CRGB *, int))
// {
//   if (circleIndex < 0 || circleIndex >= numCircles)
//     return;

//   animations[circleIndex] = animationFunc;
// }

void LightDriver::applyIdleColors()
{
  for (int i = 0; i < numCircles; ++i)
  {
    setColor(i, idleColors[i].r, idleColors[i].g, idleColors[i].b);
  }
}

void LightDriver::update()
{
  // applyIdleColors();
  FastLED.show();
}

void LightDriver::clearBuffer()
{
  position = 0;
  // applyIdleColors();
  FastLED.clear();
}

double getBrightness(int pos)
{
  double x = (double)pos / 35;
  if (x < 1)
  {
    return pow(x, 2);
  }
  else if (x < 3) // 35*3 = 105
  {
    return -1 * pow(x - 2, 2) + 2;
  }
  else if (x < 4)
  {
    return pow((x - 4), 2);
  }
  else
  {
    return 0;
  }
}
bool LightDriver::cycleSegment(int circleIndex, int r, int g, int b)
{
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= 10)
  {
    for (int i = 0; i < PIXELSPERSEGMENT; i++)
    {
      leds[((circleIndex)*PIXELSPERSEGMENT) + i].r = r * getBrightness(((i * 20) + position) % 140) / 2;
      leds[((circleIndex)*PIXELSPERSEGMENT) + i].g = g * getBrightness(((i * 20) + position) % 140) / 2;
      leds[((circleIndex)*PIXELSPERSEGMENT) + i].b = b * getBrightness(((i * 20) + position) % 140) / 2;
    }
    position++;
    position %= 140;
    if (position == 0)
    {
      return 1;
    }
    FastLED.show();
    previousMillis = currentMillis;
  }
  return 0;
}

void LightDriver::cycleAllSegments(int r, int g, int b)
{
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis < 10)
    return;

  for (int i = 0; i < ledsPerCircle; ++i)
  {
    const double brightness = getBrightness((i * 20 + position) % 140) / 2;
    const CRGB color(r * brightness, g * brightness, b * brightness);
    for (int circle = 0; circle < numCircles; ++circle)
    {
      leds[circle * ledsPerCircle + i] = color;
    }
  }
  position = (position + 1) % 140;
  FastLED.show();
  previousMillis = currentMillis;
}