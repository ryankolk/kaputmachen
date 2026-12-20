#pragma once

#include "GameMode.h"

class Crash : public GameMode
{
public:
  void handlePress() override;
  void handleShortPress() override { advance(true); }
  void handleLongPress() override { advance(true); }
  void update() override;

private:
  static constexpr unsigned int rows = PIXELSPERSEGMENT / 2 + 1;
  static constexpr unsigned int full = rows * NUMSEGMENTS;
  static constexpr unsigned long rowMs = 125;
  static constexpr unsigned long frameMs = 10;

  bool running = false;
  bool won = false;
  unsigned long started = 0;
  unsigned long lastFrameAt = 0;
  unsigned int crashAt = 0;
  unsigned int displayed = 0;
  void advance(bool released);
};
