#pragma once

#include "GameMode.h"

class Crash : public GameMode
{
public:
  explicit Crash(bool roundUpCrashRing = true, unsigned int sixChance = 17)
      : roundUpCrashRing(roundUpCrashRing), sixChance(sixChance) {}

  void handlePress() override;
  void handleShortPress() override { advance(true); }
  void handleLongPress() override { advance(true); }
  void update() override;

private:
  static constexpr unsigned int rows = PIXELSPERSEGMENT / 2 + 1;
  static constexpr unsigned int full = rows * NUMSEGMENTS;
  static constexpr unsigned long rowMs = 125;
  static constexpr unsigned long frameMs = 10;
  static constexpr unsigned long pulseCycleMs = 900;
  static constexpr unsigned int pulseMinimum = 0;

  bool running = false;
  bool won = false;
  bool lost = false;
  bool roundUpCrashRing;
  unsigned int sixChance;
  unsigned long started = 0;
  unsigned long lostAt = 0;
  unsigned long lastFrameAt = 0;
  unsigned int crashAt = 0;
  unsigned int displayed = 0;
  void advance(bool released);
  void updateLostPulse(bool force = false);
};
