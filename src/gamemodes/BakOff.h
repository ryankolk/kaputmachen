#pragma once

#include "GameMode.h"

class BakOff : public GameMode
{
public:
  explicit BakOff(unsigned int timeLimitSeconds = 120);

  void handlePress() override;
  void handleShortPress() override {}
  void handleLongPress() override;
  void update() override;

private:
  enum class State
  {
    READY,
    SPINNING,
    SELECTED,
    RUNNING,
    WON
  };

  static constexpr unsigned long frameMs = 10;
  static constexpr unsigned long flickerFadeMs = 600;
  static constexpr unsigned long flickerCycleMs = 2 * flickerFadeMs;
  static constexpr unsigned long initialSpinIntervalMs = 40;
  static constexpr unsigned long spinIntervalIncreaseMs = 160;

  const unsigned long timeLimitMs;
  unsigned long remainingMs[2];
  unsigned long selectionStarted = 0;
  unsigned long spinStepStarted = 0;
  unsigned long turnStarted = 0;
  unsigned long finishedAt = 0;
  unsigned long lastFrameAt = 0;
  unsigned long winnerRemainingMs = 0;
  unsigned int activePlayer = 0;
  unsigned int winner = 0;
  unsigned int spinStep = 0;
  unsigned int spinSteps = 0;
  unsigned long spinIntervalMs = initialSpinIntervalMs;
  State state = State::READY;
  bool needsDraw = true;

  void resetGame();
  void drawReady();
  void drawSpin(unsigned int fade);
  void drawSelectionFlash(unsigned int brightness);
  void drawTimer(unsigned long timeLeft, unsigned int player,
                 unsigned int restBrightness = 0,
                 bool solidProgress = false);
  void finish(unsigned int loser);
  void drawWinner();
  void setPlayerColor(unsigned int ring, unsigned int led,
                      unsigned int player, unsigned int brightness);
};
