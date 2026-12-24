#include "Stack.h"

Stack::Stack(unsigned int startInterval, unsigned int speedIncrease)
    : startInterval(startInterval), speedIncrease(speedIncrease), stepStarted(millis())
{
}

unsigned int Stack::movingMask() const
{
  unsigned int mask = 0;
  for (unsigned int offset = 0; offset < movingCount; ++offset)
    mask |= 1u << (movingStart + offset);
  return mask;
}

unsigned long Stack::currentInterval() const
{
  unsigned long interval = startInterval;
  for (unsigned int round = 0; round < movingRound && interval > 20; ++round)
    interval = interval * 100UL / (100UL + speedIncrease);
  return interval < 20 ? 20 : interval;
}

void Stack::startNextRound()
{
  movingCount = 0;
  for (unsigned int ring = 0; ring < NUMSEGMENTS; ++ring)
    if (standingMask & (1u << ring))
      ++movingCount;

  ++movingRound;
  movingStart = 0;
  direction = 1;
  stepStarted = millis();
  needsDraw = true;
}

void Stack::handlePress()
{
  if (lost)
  {
    lost = false;
    showingScore = true;
    needsDraw = true;
    draw();
    return;
  }
  if (showingScore)
  {
    resetGame();
    return;
  }
  if (showingFeedback)
  {
    if (stagesCleared == maxStages)
    {
      showingFeedback = false;
      showingScore = true;
      needsDraw = true;
      draw();
      return;
    }
    standingMask = feedbackMatchedMask;
    feedbackMatchedMask = 0;
    feedbackMissedMask = 0;
    showingFeedback = false;
    startNextRound();
    draw();
    return;
  }
  lockLayer();
}

void Stack::lockLayer()
{
  if (lost)
    return;

  const unsigned int moving = movingMask();
  if (standingMask == 0)
  {
    standingMask = moving;
    stagesCleared = 1;
    startNextRound();
  }
  else
  {
    const unsigned int previousStandingMask = standingMask;
    feedbackMatchedMask = previousStandingMask & moving;
    if (feedbackMatchedMask == 0)
    {
      failedMask = moving;
      lost = true;
      lostAt = millis();
    }
    else
    {
      ++stagesCleared;
      feedbackMissedMask = moving & ~previousStandingMask;
      feedbackStarted = millis();
      showingFeedback = true;
    }
  }
  needsDraw = true;
  draw();
}

void Stack::handleLongPress()
{
  resetGame();
}

void Stack::resetGame()
{
  standingMask = 0;
  failedMask = 0;
  feedbackMatchedMask = 0;
  feedbackMissedMask = 0;
  stagesCleared = 0;
  movingCount = initialCircleCount;
  movingStart = 0;
  direction = 1;
  movingRound = 0;
  stepStarted = millis();
  lost = false;
  showingFeedback = false;
  showingScore = false;
  needsDraw = true;
  draw();
}

void Stack::update()
{
  const unsigned long currentMillis = millis();
  if (showingFeedback)
  {
    if (needsDraw || currentMillis - lastFrameAt >= frameMs)
      draw();
    return;
  }

  if (showingScore)
  {
    if (needsDraw)
      draw();
    return;
  }

  if (lost)
  {
    if (needsDraw || currentMillis - lastFrameAt >= frameMs)
      draw();
    return;
  }

  if (currentMillis - stepStarted >= currentInterval())
  {
    const int nextStart = static_cast<int>(movingStart) + direction;
    const unsigned int maxStart = NUMSEGMENTS - movingCount;
    movingStart = static_cast<unsigned int>(nextStart);
    if (movingStart == 0 || movingStart == maxStart)
      direction = -direction;
    stepStarted = currentMillis;
    needsDraw = true;
  }

  if (needsDraw)
    draw();
}

void Stack::drawOverlap(unsigned int ring, unsigned int led, unsigned int secondaryBrightness)
{
  if (led % 2 == 0)
    lightDriver->setColor(ring, led, primaryR, primaryG, primaryB);
  else
    lightDriver->setColor(ring, led,
                          secondaryR * secondaryBrightness / 255,
                          secondaryG * secondaryBrightness / 255,
                          secondaryB * secondaryBrightness / 255);
}

void Stack::draw()
{
  if (showingScore)
  {
    drawScore();
    return;
  }

  const unsigned long currentMillis = millis();
  unsigned int pulseBrightness = 255;
  if (lost || showingFeedback)
  {
    const unsigned long pulseStarted = lost ? lostAt : feedbackStarted;
    const unsigned long phase = (currentMillis - pulseStarted) % pulseCycleMs;
    const unsigned long halfCycle = pulseCycleMs / 2;
    const unsigned long ramp = phase <= halfCycle ? phase : pulseCycleMs - phase;
    pulseBrightness = 255 * ramp / halfCycle;
  }

  const unsigned int moving = lost ? 0 : movingMask();
  const bool perfectHit = showingFeedback &&
                          feedbackMatchedMask == standingMask &&
                          feedbackMissedMask == 0;
  lightDriver->clearBuffer();
  for (unsigned int ring = 0; ring < NUMSEGMENTS; ++ring)
  {
    const unsigned int bit = 1u << ring;
    for (unsigned int led = 0; led < PIXELSPERSEGMENT; ++led)
    {
      if (lost)
      {
        if (standingMask & bit)
          lightDriver->setColor(ring, led, primaryR, primaryG, primaryB);
        else if (failedMask & bit)
          lightDriver->setColor(ring, led, pulseBrightness, 0, 0);
        else
          lightDriver->setColor(ring, led, 255, 0, 0);
      }
      else if (showingFeedback)
      {
        if (feedbackMatchedMask & bit)
          drawOverlap(ring, led, perfectHit ? pulseBrightness : 255);
        else if (feedbackMissedMask & bit)
          lightDriver->setColor(ring, led, pulseBrightness, 0, 0);
        else if (standingMask & bit)
          lightDriver->setColor(ring, led,
                                secondaryR * pulseBrightness / 255,
                                secondaryG * pulseBrightness / 255,
                                secondaryB * pulseBrightness / 255);
        else
          lightDriver->setColor(ring, led, 0, 0, 0);
      }
      else if ((moving & bit) && (standingMask & bit))
      {
        drawOverlap(ring, led, 255);
      }
      else if (moving & bit)
      {
        lightDriver->setColor(ring, led, primaryR, primaryG, primaryB);
      }
      else if (standingMask & bit)
      {
        lightDriver->setColor(ring, led, secondaryR, secondaryG, secondaryB);
      }
      else
      {
        lightDriver->setColor(ring, led, 0, 0, 0);
      }
    }
  }
  lightDriver->update();
  lastFrameAt = currentMillis;
  needsDraw = false;
}

void Stack::drawScore()
{
  lightDriver->clearBuffer();
  for (unsigned int ring = 0; ring < NUMSEGMENTS; ++ring)
  {
    for (unsigned int led = 0; led < PIXELSPERSEGMENT; ++led)
    {
      const unsigned int stage = ring * 3 + led * 3 / PIXELSPERSEGMENT;
      const unsigned int brightness = stage < stagesCleared ? 255 : 20;
      int red = 0;
      int green = 0;
      int blue = 0;
      if (stage < 6)
        green = 255;
      else if (stage < 12)
      {
        red = 255;
        green = 96;
      }
      else
        red = 255;

      lightDriver->setColor(ring, led,
                            red * brightness / 255,
                            green * brightness / 255,
                            blue * brightness / 255);
    }
  }
  lightDriver->update();
  lastFrameAt = millis();
  needsDraw = false;
}
