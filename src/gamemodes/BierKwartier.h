#ifndef MODE2_H
#define MODE2_H

#include "GameMode.h"

class BierKwartier : public GameMode
{
public:
  explicit BierKwartier(int minimumThrow = 0) : minThrow(minimumThrow) {}

  void handleShortPress();

  void handleLongPress();

  void update();

private:
  enum class State
  {
    IDLE,
    SETUP,
    ROLL,
    TIMER,
    END
  };

  const int minThrow;

  unsigned long timerStart = 0;
  unsigned long timerTime = 900000; // 900000; // 15 minutes
  unsigned long endStarted = 0;
  unsigned long lastEndFrameAt = 0;

  State currentState = State::IDLE;

  unsigned int finalValue;
  unsigned int runtimes;
  const int minDelay = 50;      // Minimum delay in milliseconds
  const int maxDelay = 40;      // Maximum delay in milliseconds
  const int initialDelay = 200; // Initial delay in milliseconds
  int currentDelay = initialDelay;
  unsigned int currentSegment = 0;
  unsigned int rollLength = 0;
  unsigned int fade = 0;
  int segs[NUMSEGMENTS] = {0, 0, 0, 0, 0, 0};

  unsigned long previousMillis = 0;
  unsigned long interval = maxDelay;

  void LightUpSegment(int segment, int fade, int r, int g, int b);
  void calculateLightsOn(unsigned long timeLeft, unsigned long totalTime);
  void updateEndPulse();
  unsigned int cycleRun = 0;
};

#endif // MODE1_H