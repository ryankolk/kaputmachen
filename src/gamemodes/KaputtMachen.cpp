#include "KaputtMachen.h"

// KaputtMachen::KaputtMachen()
// {
//   lightDriver->clearBuffer();
//   lightDriver->update();
// }

void KaputtMachen::LightUpSegment(int segment, int brightness, int r, int g, int b, bool on)
{
  int fadedR = r * brightness / 30;
  int fadedG = g * brightness / 30;
  int fadedB = b * brightness / 30;

  int minR = on ? secondaryR : 0; // TODO: Replace with actual min values
  int minG = on ? secondaryG : 0; // TODO: Replace with actual min values
  int minB = on ? secondaryB : 0; // TODO: Replace with actual min values

  lightDriver->setColor(segment, (fadedR < minR) ? minR : fadedR, (fadedG < minG) ? minG : fadedG, (fadedB < minB) ? minB : fadedB);
}

void KaputtMachen::handleLongPress()
{
  handleShortPress();
}

void KaputtMachen::handleShortPress()
{
  // only allow when in idle or cycling state, not when running
  if (currentState == State::IDLE || currentState == State::CYCLING)
  {
    currentState = State::SETUP;
  }
}

void KaputtMachen::update()
{
  switch (currentState)
  {
  case State::IDLE:
    lightDriver->update();
    break;
  case State::SETUP:
    cycleRun = 0;
    randomSeed(millis());
    currentSegment = ((finalValue + 1) % NUMSEGMENTS);
    finalValue = random(0, NUMSEGMENTS);
    runtimes = random(3, 5);
    currentDelay = initialDelay;
    // setup the game
    currentState = State::RUNNING;
    break;
  case State::RUNNING:
    if (currentSegment >= NUMSEGMENTS * runtimes + finalValue + 1)
    {
      // Round is over
      if (segs[finalValue] == 0)
      {
        segs[finalValue] = 1;
        currentState = State::IDLE;
      }
      else
      {
        segs[finalValue] = 0;
        currentState = State::CYCLING;
      }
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
      for (int i = 0; i < NUMSEGMENTS; i++)
      {
        if ((currentSegment % NUMSEGMENTS) == i)
        {
          // Light up the current segment
          LightUpSegment((currentSegment % NUMSEGMENTS), fade, primaryR, primaryG, primaryB, segs[i] == 1);
        }
        else if (((currentSegment - 1) % NUMSEGMENTS) == i)
        {
          // Fade out the previous segment
          LightUpSegment(((currentSegment - 1) % NUMSEGMENTS), 30 - fade, primaryR, primaryG, primaryB, segs[i] == 1);
        }
        else
        {
          // Turn off all other segments (or idle color)
          LightUpSegment(i, 30, 0, 0, 0, segs[i] == 1);
        }
      }
      lightDriver->update();
      if (currentMillis - previousMillis >= interval)
      {
        fade = 0;
        previousMillis = currentMillis;
        currentSegment++;
        interval = maxDelay + currentSegment * (initialDelay - maxDelay) / (NUMSEGMENTS * runtimes + finalValue);
      }
    }
    // run the game
    break;
  case State::CYCLING:
    bool run = lightDriver->cycleSegment(finalValue, secondaryR, secondaryG, secondaryB); // TODO replace with actual values
    // cycle the finalValue segment and set the state to IDLE when done
    if (run == 1)
    {
      cycleRun++;
      // if (cycleRun >= 3)
      // {
      //   currentState = State::IDLE;
      // }
      lightDriver->setColor(finalValue, 0, 0, 0);
    }
    break;
  }
}