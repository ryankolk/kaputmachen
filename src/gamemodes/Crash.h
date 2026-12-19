#pragma once

#include "GameMode.h"

class Crash : public GameMode
{
public:
  void handlePress() override;
  void handleShortPress() override { advance(true); }
  void handleLongPress() override { advance(true); }
  void update() override { advance(false); }

private:
  static constexpr unsigned int rows = PIXELSPERSEGMENT / 2 + 1;
  static constexpr unsigned int full = rows * NUMSEGMENTS;
  static constexpr unsigned long rowMs = 125;

  bool running = false;
  unsigned long started = 0;
  unsigned int crashAt = 0;
  unsigned int displayed = 0;
  void advance(bool released);
};
