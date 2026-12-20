#include "Crash.h"

void Crash::handlePress()
{
  won = false;
  lost = false;
  crashAt = random(100) < sixChance ? full + 1 : random(2, full + 1);
  started = millis();
  running = true;
  displayed = 0;
  advance(false);
}

void Crash::update()
{
  if (won)
  {
    lightDriver->cycleAllSegments(secondaryR, secondaryG, secondaryB);
    return;
  }
  if (lost)
  {
    if (!roundUpCrashRing)
      updateLostPulse();
    return;
  }
  advance(false);
}

void Crash::advance(bool released)
{
  if (!running)
    return;

  const unsigned long currentMillis = millis();
  const unsigned long elapsed = currentMillis - started;
  const unsigned long reached = 1 + elapsed / rowMs;
  const bool crashed = reached >= crashAt && crashAt <= full;
  running = !released && !crashed && reached < full;
  if (running && reached == displayed && currentMillis - lastFrameAt < frameMs)
    return;

  if (crashed)
  {
    displayed = roundUpCrashRing
                    ? ((crashAt + rows - 1) / rows) * rows
                    : crashAt - 1;
    lost = true;
    lostAt = currentMillis;
  }
  else
  {
    displayed = reached >= full ? full : reached;
  }
  won = !crashed && reached >= full;
  if (!running && !crashed)
    displayed -= displayed % rows;

  if (crashed && !roundUpCrashRing)
  {
    updateLostPulse(true);
    return;
  }

  const unsigned int currentRow = reached - 1;
  const unsigned int completeRows = running ? currentRow : displayed;
  const int fadeBrightness = elapsed % rowMs * 255 / rowMs;
  lightDriver->clearBuffer();
  const unsigned int crashRing = (crashAt - 1) / rows;
  for (unsigned int ring = 0; ring < NUMSEGMENTS; ++ring)
  {
    for (unsigned int led = 0; led < PIXELSPERSEGMENT; ++led)
    {
      // Count up the two sides together: 0, (1,13), (2,12), ... 7.
      const unsigned int row = led < rows ? led : PIXELSPERSEGMENT - led;
      const unsigned int position = ring * rows + row;
      // Overlap the final safe row's fade to preserve the original win time.
      const bool fadingLastSafeRow = running && crashAt > full &&
                                     reached == full - 1 && position == full - 1;
      if (crashed && roundUpCrashRing && ring <= crashRing)
        lightDriver->setColor(ring, led, 255, 0, 0);
      else if (position < completeRows)
      {
        if (crashed)
          lightDriver->setColor(ring, led, 255, 0, 0);
        else if (running)
          lightDriver->setColor(ring, led, primaryR, primaryG, primaryB);
        else
          lightDriver->setColor(ring, led, secondaryR, secondaryG, secondaryB);
      }
      else if (running && (position == currentRow || fadingLastSafeRow))
      {
        lightDriver->setColor(ring, led,
                              primaryR * fadeBrightness / 255,
                              primaryG * fadeBrightness / 255,
                              primaryB * fadeBrightness / 255);
      }
    }
  }
  lightDriver->update();
  lastFrameAt = currentMillis;
}

void Crash::updateLostPulse(bool force)
{
  const unsigned long currentMillis = millis();
  if (!force && currentMillis - lastFrameAt < frameMs)
    return;

  const unsigned long phase = (currentMillis - lostAt) % pulseCycleMs;
  const unsigned long halfCycle = pulseCycleMs / 2;
  const unsigned long ramp = phase <= halfCycle ? phase : pulseCycleMs - phase;
  const int pulseBrightness = pulseMinimum + (255 - pulseMinimum) * ramp / halfCycle;

  lightDriver->clearBuffer();
  for (unsigned int ring = 0; ring < NUMSEGMENTS; ++ring)
  {
    for (unsigned int led = 0; led < PIXELSPERSEGMENT; ++led)
    {
      const unsigned int row = led < rows ? led : PIXELSPERSEGMENT - led;
      const unsigned int position = ring * rows + row;
      const int brightness = position < displayed ? 255 : pulseBrightness;
      lightDriver->setColor(ring, led, brightness, 0, 0);
    }
  }
  lightDriver->update();
  lastFrameAt = currentMillis;
}
