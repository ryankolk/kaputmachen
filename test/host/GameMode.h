#pragma once
#include <cassert>

constexpr int NUMSEGMENTS = 6, PIXELSPERSEGMENT = 14;
constexpr int primaryR = 255, primaryG = 0, primaryB = 255;
constexpr int secondaryR = 0, secondaryG = 255, secondaryB = 0;
extern unsigned long now;
extern int landing;
inline unsigned long millis() { return now; }
extern int crashRow;
inline int random(int bound)
{
  assert(landing >= 0 && landing < bound);
  return landing;
}
inline int random(int low, int bound)
{
  const int result = low == 2 ? crashRow : low;
  assert(result >= low && result < bound);
  return result;
}

struct LightDriver
{
  int green[6][14] = {};
  int red[6][14] = {}, blue[6][14] = {};
  void clearBuffer() { *this = {}; }
  void setColor(int ring, int led, int r, int g, int b)
  {
    assert(ring >= 0 && ring < 6 && led >= 0 && led < 14);
    red[ring][led] = r;
    green[ring][led] = g;
    blue[ring][led] = b;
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
