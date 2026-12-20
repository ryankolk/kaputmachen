#pragma once

#include "GameMode.h"

class KaputtMachen : public GameMode
{
public:
  KaputtMachen(unsigned int levels, unsigned int enabled)
      : levels(levels), enabled(enabled) {}

  void handleShortPress() override;
  void handleLongPress() override;
  void update() override;

private:
  const unsigned int levels;
  const unsigned int enabled;
  unsigned int hits[NUMSEGMENTS] = {};
  unsigned int candidates[NUMSEGMENTS] = {};
  unsigned int count = 0;
  unsigned int step = 0;
  unsigned int lastStep = 0;
  unsigned long stepStart = 0;
  unsigned long interval = 0;
  bool spinning = false;
  bool triggeredRingSpinning = false;
  unsigned int triggeredRing = 0;

  void draw(unsigned int fade = 0);
};
