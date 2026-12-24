#pragma once

#include "GameMode.h"

class Stack : public GameMode
{
public:
  Stack(unsigned int startInterval, unsigned int speedIncrease);

  void handlePress() override;
  void handleShortPress() override {}
  void handleLongPress() override;
  void update() override;

private:
  static constexpr unsigned int initialCircleCount = 3;
  static constexpr unsigned int maxStages = 18;
  static constexpr unsigned long frameMs = 25;
  static constexpr unsigned long pulseCycleMs = 900;

  const unsigned int startInterval;
  const unsigned int speedIncrease;
  unsigned int standingMask = 0;
  unsigned int failedMask = 0;
  unsigned int feedbackMatchedMask = 0;
  unsigned int feedbackMissedMask = 0;
  unsigned int stagesCleared = 0;
  unsigned int movingCount = initialCircleCount;
  unsigned int movingStart = 0;
  int direction = 1;
  unsigned int movingRound = 0;
  unsigned long stepStarted = 0;
  unsigned long lostAt = 0;
  unsigned long feedbackStarted = 0;
  unsigned long lastFrameAt = 0;
  bool lost = false;
  bool showingFeedback = false;
  bool showingScore = false;
  bool needsDraw = true;

  unsigned int movingMask() const;
  unsigned long currentInterval() const;
  void startNextRound();
  void lockLayer();
  void resetGame();
  void drawOverlap(unsigned int ring, unsigned int led, unsigned int secondaryBrightness);
  void draw();
  void drawScore();
};
