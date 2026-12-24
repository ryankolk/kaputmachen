#pragma once
#include <cassert>

constexpr int NUMSEGMENTS = 6, PIXELSPERSEGMENT = 14;
constexpr int primaryR = 255, primaryG = 0, primaryB = 255;
constexpr int secondaryR = 0, secondaryG = 255, secondaryB = 0;
extern unsigned long now;
extern int landing;
inline unsigned long millis() { return now; }
extern int crashRow;
extern int randomLowerBounds[16];
extern int randomLowerBoundCount;
inline int random(int bound)
{
  assert(landing >= 0 && landing < bound);
  return landing;
}
inline int random(int low, int bound)
{
  if (randomLowerBoundCount < 16)
    randomLowerBounds[randomLowerBoundCount++] = low;
  const int result = low == 2 ? crashRow : low;
  assert(result >= low && result < bound);
  return result;
}

struct LightDriver
{
  int green[6][14] = {};
  int red[6][14] = {}, blue[6][14] = {};
  int cycleCalls = 0, lastCycledRing = -1, lastCyclePosition = -1;
  int cyclePosition = 0;
  int allCycleCalls = 0, allCyclePosition = 0;
  void clearBuffer() { *this = {}; }
  void setColor(int ring, int led, int r, int g, int b)
  {
    assert(ring >= 0 && ring < 6 && led >= 0 && led < 14);
    red[ring][led] = r;
    green[ring][led] = g;
    blue[ring][led] = b;
  }
  void setColor(int ring, int r, int g, int b)
  {
    for (int led = 0; led < 14; ++led)
      setColor(ring, led, r, g, b);
  }
  bool cycleSegment(int ring, int r, int g, int b)
  {
    lastCycledRing = ring;
    lastCyclePosition = cyclePosition;
    ++cycleCalls;
    for (int led = 0; led < 14; ++led)
      setColor(ring, led, led == cyclePosition ? r : 0,
          led == cyclePosition ? g : 0, led == cyclePosition ? b : 0);
    cyclePosition = (cyclePosition + 1) % 14;
    return cyclePosition == 0;
  }
  void cycleAllSegments(int r, int g, int b)
  {
    ++allCycleCalls;
    for (int ring = 0; ring < 6; ++ring)
      for (int led = 0; led < 14; ++led)
        setColor(ring, led, led == allCyclePosition ? r : 0,
            led == allCyclePosition ? g : 0, led == allCyclePosition ? b : 0);
    allCyclePosition = (allCyclePosition + 1) % 14;
  }
  void update() {}
  void check(int ring, int count)
  {
    for (int i = 0; i < 14; ++i)
      assert(green[ring][i] == (i < count ? 255 : 0));
  }
};

struct GameMode
{
  LightDriver *lightDriver;
  virtual ~GameMode() = default;
  virtual void handlePress() {}
  virtual void handleShortPress() = 0;
  virtual void handleLongPress() = 0;
  virtual void update() = 0;
};
