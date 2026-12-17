#ifndef MODE1_H
#define MODE1_H

#include "GameMode.h"

class KaputtMachen : public GameMode
{
public:
  void handleShortPress();

  void handleLongPress();

  void update();

private:
  enum class State
  {
    IDLE,
    SETUP,
    RUNNING,
    CYCLING
  };

  State currentState = State::IDLE;

  unsigned int finalValue;
  unsigned int runtimes;
  const int minDelay = 50;      // Minimum delay in milliseconds
  const int maxDelay = 40;      // Maximum delay in milliseconds
  const int initialDelay = 200; // Initial delay in milliseconds
  int currentDelay = initialDelay;
  unsigned int currentSegment = 0;
  unsigned int fade = 0;
  int segs[NUMSEGMENTS] = {0, 0, 0, 0, 0, 0};

  unsigned long previousMillis = 0;
  unsigned long interval = maxDelay;

  void LightUpSegment(int segment, int fade, int r, int g, int b, bool on);
  unsigned int cycleRun = 0;
};

#endif // MODE1_H