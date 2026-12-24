#include "BierKwartier.h"

// KaputtMachen::KaputtMachen()
// {
//   lightDriver->clearBuffer();
//   lightDriver->update();
// }

void BierKwartier::LightUpSegment(int segment, int brightness, int r, int g, int b)
{
  int fadedR = r * brightness / 30;
  int fadedG = g * brightness / 30;
  int fadedB = b * brightness / 30;

  lightDriver->setColor(segment, fadedR, fadedG, fadedB);
}

// void BierKwartier::LightUpSegment(int segment, int brightness, int r, int g, int b)
// {
//   int fadedR = r * brightness / 30;
//   int fadedG = g * brightness / 30;
//   int fadedB = b * brightness / 30;

//   lightDriver->setColor(segment, fadedR, fadedG, fadedB);
// }

void BierKwartier::handleLongPress()
{
  if (currentState == State::IDLE || currentState == State::ROLL)
  {
    currentState = State::TIMER;
    timerStart = millis();
  }
  else if (currentState == State::TIMER || currentState == State::END)
  {
    lightDriver->clearBuffer();
    currentState = State::IDLE;
  }
}

void BierKwartier::handleShortPress()
{
  // only allow when in idle or cycling state, not when running
  if (currentState == State::IDLE)
  {
    currentState = State::SETUP;
  }
}

void BierKwartier::update()
{
  switch (currentState)
  {
  case State::IDLE:
    lightDriver->update();
    break;
  case State::SETUP:
    currentSegment = 0;
    finalValue = random(minThrow, NUMSEGMENTS);
    runtimes = random(2, 7);
    rollLength = (NUMSEGMENTS - minThrow) * runtimes + (finalValue - minThrow) + 1;
    currentDelay = initialDelay;
    // setup the game
    currentState = State::ROLL;
    break;
  case State::ROLL:
    if (currentSegment >= rollLength)
    {
      // if (segs[finalValue] == 0)
      // {
      //   segs[finalValue] = 1;
      currentState = State::IDLE;
      // }
    }
    else
    {
      unsigned long currentMillis = millis();
      // Light up the current segment
      if (currentMillis - previousMillis >= interval / 40)
      {
        if (fade < 30)
          fade += 1;
        if (fade > 30)
        {
          fade = 30;
        }
      }
      lightDriver->clearBuffer();
      const unsigned int currentValue = minThrow + currentSegment % (NUMSEGMENTS - minThrow);
      for (unsigned int i = 0; i < NUMSEGMENTS; i++)
      {
        if (i < minThrow)
        {
          LightUpSegment(i, 30, primaryR, primaryG, primaryB);
        }
        else if (currentValue == i)
        {
          // Light up the current segment
          LightUpSegment(currentValue, fade, primaryR, primaryG, primaryB);
        }
        else if (currentValue > i)
        {
          // Light previous segments
          LightUpSegment(i, 30, primaryR, primaryG, primaryB);
        }
        else
        {
          // Turn off all other segments (or idle color)
          LightUpSegment(i, 30, 0, 0, 0);
        }
      }
      lightDriver->update();
      if (currentMillis - previousMillis >= interval)
      {
        fade = 0;
        previousMillis = currentMillis;
        currentSegment++;
        interval = maxDelay + currentSegment * (initialDelay - maxDelay) / (rollLength - 1);
      }
    }
    // run the game
    break;
  case State::TIMER:
  {
    const unsigned long currentMillis = millis();
    const unsigned long elapsed = currentMillis - timerStart;
    if (elapsed >= timerTime)
    {
      currentState = State::END;
      endStarted = currentMillis;
      updateEndPulse();
    }
    else
    {
      calculateLightsOn(timerTime - elapsed, timerTime);
    }
    break;
  }
  case State::END:
    updateEndPulse();
    break;
  }
}

void BierKwartier::updateEndPulse()
{
  constexpr unsigned long pulseCycleMs = 900;
  constexpr unsigned long frameMs = 10;
  const unsigned long currentMillis = millis();
  if (currentMillis - lastEndFrameAt < frameMs)
    return;

  const unsigned long phase = (currentMillis - endStarted) % pulseCycleMs;
  const unsigned long halfCycle = pulseCycleMs / 2;
  const unsigned long ramp = phase <= halfCycle ? phase : pulseCycleMs - phase;
  const int brightness = 255 * ramp / halfCycle;

  lightDriver->clearBuffer();
  for (unsigned int ring = 0; ring < NUMSEGMENTS; ++ring)
    for (unsigned int led = 0; led < PIXELSPERSEGMENT; ++led)
      lightDriver->setColor(ring, led, brightness, 0, 0);
  lightDriver->update();
  lastEndFrameAt = currentMillis;
}

// double lookup[] = {0.9, 0.8, 0.7, 0.6, 0.5, 0.4, 0.3, 0};
// double lookup[] = {0.85, 0.75, 0.61, 0.39, 0.25, 0.15, 0};

// double lookup[] = {0.96, 0.85, 0.69, 0.5, 0.31, 0.15, 0.04, 0};
double lookup[] = {0.875, 0.75, 0.635, 0.5, 0.375, 0.25, 0.125, 0};

void BierKwartier::calculateLightsOn(unsigned long timeLeft, unsigned long totalTime)
{
  lightDriver->clearBuffer();
  unsigned long timePerSegment = totalTime / 6;
  for (int i = 0; i < 6; i++)
  {
    if (timeLeft > timePerSegment * i)
    {
      if (timeLeft > timePerSegment * (i + 1))
      {
        // segment fully lit up
        // lightDriver->setColor(i, 0, primaryR, primaryG, primaryB);
        lightDriver->setColor(i, secondaryR, secondaryG, secondaryB);
      }
      else
      {
        // lightDriver->setColor(i, 0, primaryR, primaryG, primaryB);
        unsigned long timeLeftSegment = timeLeft - (timePerSegment * i);
        for (int j = 0; j < 8; j++)
        {
          const double fadeStart = j == 0 ? 1.0 : lookup[j - 1];
          const double fadeEnd = lookup[j];
          const double remaining = (double)timeLeftSegment / timePerSegment;
          unsigned int brightness = 0;
          if (remaining >= fadeStart)
          {
            brightness = 255;
          }
          else if (remaining > fadeEnd)
          {
            brightness = (remaining - fadeEnd) * 255 / (fadeStart - fadeEnd);
          }

          const int red = secondaryR * brightness / 255;
          const int green = secondaryG * brightness / 255;
          const int blue = secondaryB * brightness / 255;
          lightDriver->setColor(i, 7 - j, red, green, blue);
          if (j > 0 && j < 7)
            lightDriver->setColor(i, 7 + j, red, green, blue);
        }
      }
    }
    else
    {
      // Segment is off
    }
  }
  lightDriver->update();
  // Divide totaltime over 6 segments (in this case each semgment has 225 seconds)
  // divide segments over numofleds/2+1 ()
}
