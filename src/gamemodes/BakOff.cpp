#include "BakOff.h"

BakOff::BakOff(unsigned int timeLimitSeconds)
    : timeLimitMs(timeLimitSeconds * 1000UL),
      remainingMs{timeLimitMs, timeLimitMs}
{
}

void BakOff::handlePress()
{
  const unsigned long currentMillis = millis();
  if (state == State::READY)
  {
    spinStep = 0;
    spinSteps = random(3, 5) * NUMSEGMENTS + random(NUMSEGMENTS);
    spinIntervalMs = initialSpinIntervalMs;
    spinStepStarted = currentMillis;
    state = State::SPINNING;
    drawSpin(0);
    return;
  }

  if (state == State::SELECTED)
  {
    state = State::RUNNING;
    turnStarted = currentMillis;
    drawTimer(remainingMs[activePlayer], activePlayer);
    return;
  }

  if (state != State::RUNNING)
    return;

  const unsigned long elapsed = currentMillis - turnStarted;
  if (elapsed >= remainingMs[activePlayer])
  {
    remainingMs[activePlayer] = 0;
    finish(activePlayer);
    return;
  }

  remainingMs[activePlayer] -= elapsed;
  activePlayer = 1 - activePlayer;
  turnStarted = currentMillis;
  drawTimer(remainingMs[activePlayer], activePlayer);
}

void BakOff::handleLongPress()
{
  resetGame();
}

void BakOff::update()
{
  const unsigned long currentMillis = millis();
  switch (state)
  {
  case State::READY:
    if (needsDraw)
      drawReady();
    break;
  case State::SPINNING:
  {
    const unsigned long elapsed = currentMillis - spinStepStarted;
    if (elapsed < spinIntervalMs)
    {
      if (currentMillis - lastFrameAt >= frameMs)
        drawSpin(elapsed * 255 / spinIntervalMs);
    }
    else if (spinStep < spinSteps)
    {
      ++spinStep;
      spinStepStarted = currentMillis;
      spinIntervalMs = initialSpinIntervalMs +
                       spinStep * spinIntervalIncreaseMs / spinSteps;
    }
    else
    {
      activePlayer = spinStep % NUMSEGMENTS % 2;
      state = State::SELECTED;
      selectionStarted = currentMillis;
      drawSelectionFlash(0);
    }
    break;
  }
  case State::SELECTED:
    if (currentMillis - lastFrameAt >= frameMs)
    {
      const unsigned long phase =
          (currentMillis - selectionStarted) % flickerCycleMs;
      const unsigned long ramp =
          phase <= flickerFadeMs ? phase : flickerCycleMs - phase;
      drawSelectionFlash(ramp * 255 / flickerFadeMs);
    }
    break;
  case State::RUNNING:
  {
    const unsigned long elapsed = currentMillis - turnStarted;
    if (elapsed >= remainingMs[activePlayer])
    {
      remainingMs[activePlayer] = 0;
      finish(activePlayer);
    }
    else if (currentMillis - lastFrameAt >= frameMs)
    {
      drawTimer(remainingMs[activePlayer] - elapsed, activePlayer);
    }
    break;
  }
  case State::WON:
    if (currentMillis - lastFrameAt >= frameMs)
      drawWinner();
    break;
  }
}

void BakOff::resetGame()
{
  remainingMs[0] = timeLimitMs;
  remainingMs[1] = timeLimitMs;
  activePlayer = 0;
  winner = 0;
  winnerRemainingMs = 0;
  spinStep = 0;
  spinSteps = 0;
  state = State::READY;
  needsDraw = true;
  drawReady();
}

void BakOff::drawReady()
{
  lightDriver->clearBuffer();
  for (unsigned int ring = 0; ring < NUMSEGMENTS; ++ring)
    for (unsigned int led = 0; led < PIXELSPERSEGMENT; ++led)
      setPlayerColor(ring, led, ring % 2, 255);
  lightDriver->update();
  lastFrameAt = millis();
  needsDraw = false;
}

void BakOff::drawSpin(unsigned int fade)
{
  const unsigned int currentRing = spinStep % NUMSEGMENTS;
  const unsigned int previousRing =
      (currentRing + NUMSEGMENTS - 1) % NUMSEGMENTS;
  lightDriver->clearBuffer();
  for (unsigned int led = 0; led < PIXELSPERSEGMENT; ++led)
  {
    setPlayerColor(currentRing, led, currentRing % 2, fade);
    setPlayerColor(previousRing, led, previousRing % 2, 255 - fade);
  }
  lightDriver->update();
  lastFrameAt = millis();
}

void BakOff::drawSelectionFlash(unsigned int brightness)
{
  lightDriver->clearBuffer();
  for (unsigned int ring = 0; ring < NUMSEGMENTS; ++ring)
    for (unsigned int led = 0; led < PIXELSPERSEGMENT; ++led)
      setPlayerColor(ring, led, activePlayer, brightness);
  lightDriver->update();
  lastFrameAt = millis();
}

void BakOff::drawTimer(unsigned long timeLeft, unsigned int player,
                       unsigned int restBrightness, bool solidProgress)
{
  const unsigned int pairCount = PIXELSPERSEGMENT / 2;
  const unsigned int progressSteps = pairCount + 1;
  const unsigned long timePerRing = timeLimitMs / NUMSEGMENTS;
  const unsigned long elapsedTime =
      timeLeft >= timeLimitMs ? 0 : timeLimitMs - timeLeft;
  lightDriver->clearBuffer();
  if (restBrightness)
    for (unsigned int ring = 0; ring < NUMSEGMENTS; ++ring)
      for (unsigned int led = 0; led < PIXELSPERSEGMENT; ++led)
        setPlayerColor(ring, led, player, restBrightness);

  for (unsigned int ring = 0; ring < NUMSEGMENTS; ++ring)
  {
    const unsigned int countdownOrder = NUMSEGMENTS - 1 - ring;
    const unsigned long ringStart = timePerRing * countdownOrder;
    const unsigned long ringEnd = ringStart + timePerRing;
    if (elapsedTime >= ringEnd)
      continue;

    if (elapsedTime <= ringStart)
    {
      for (unsigned int led = 0; led < PIXELSPERSEGMENT; ++led)
        setPlayerColor(ring, led, player, 255);
    }
    else
    {
      const unsigned long ringTimeLeft = ringEnd - elapsedTime;
      const double progress = static_cast<double>(ringTimeLeft) *
                              progressSteps / timePerRing;
      for (unsigned int step = 0; step < progressSteps; ++step)
      {
        const double ledProgress = progress - step;
        if (ledProgress <= 0)
          continue;
        const unsigned int brightness =
            solidProgress || ledProgress >= 1
                ? 255
                : static_cast<unsigned int>(ledProgress * 255);
        if (step == 0)
        {
          setPlayerColor(ring, 0, player, brightness);
        }
        else if (step < pairCount)
        {
          const unsigned int innerLed = step;
          const unsigned int outerLed = PIXELSPERSEGMENT - step;
          setPlayerColor(ring, innerLed, player, brightness);
          setPlayerColor(ring, outerLed, player, brightness);
        }
        else
        {
          setPlayerColor(ring, pairCount, player, brightness);
        }
      }
    }
  }
  lightDriver->update();
  lastFrameAt = millis();
}

void BakOff::finish(unsigned int loser)
{
  winner = 1 - loser;
  winnerRemainingMs = remainingMs[winner];
  finishedAt = millis();
  state = State::WON;
  drawWinner();
}

void BakOff::drawWinner()
{
  const unsigned long currentMillis = millis();
  const unsigned long phase =
      (currentMillis - finishedAt) % flickerCycleMs;
  const unsigned long ramp =
      phase <= flickerFadeMs ? phase : flickerCycleMs - phase;
  drawTimer(winnerRemainingMs, winner,
            ramp * 255 / flickerFadeMs, true);
}

void BakOff::setPlayerColor(unsigned int ring, unsigned int led,
                            unsigned int player, unsigned int brightness)
{
  const int red = player == 0 ? primaryR : secondaryR;
  const int green = player == 0 ? primaryG : secondaryG;
  const int blue = player == 0 ? primaryB : secondaryB;
  lightDriver->setColor(ring, led,
                        red * brightness / 255,
                        green * brightness / 255,
                        blue * brightness / 255);
}
