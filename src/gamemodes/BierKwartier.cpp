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
  else if (currentState == State::TIMER)
  {
    // Go back to idle state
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
    unsigned long timeLeft = timerTime - (millis() - timerStart);
    if (millis() - timerStart > timerTime)
    {
      timeLeft = 0;
    }
    calculateLightsOn(timeLeft, timerTime);

    if (timeLeft == 0)
    {
      currentState = State::IDLE;
    }
    break;
  }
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
        // This segment has atleast some light
        for (int j = 0; j < 8; j++)
        {
          if ((double)timeLeftSegment > (lookup[j] * (double)timePerSegment))
          {
            // light up segment based
            // j=0 -> segment 7
            //  j=1 -> segment 6,8
            // j=2 -> segment 5,9
            //...
            // j=7 -> segment 0

            if (j == 0 || j == 7)
            {
              lightDriver->setColor(i, 7 - j, secondaryR, secondaryG, secondaryB);
            }
            else
            {
              lightDriver->setColor(i, 7 - j, secondaryR, secondaryG, secondaryB);
              lightDriver->setColor(i, 7 + j, secondaryR, secondaryG, secondaryB);
            }
          }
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
