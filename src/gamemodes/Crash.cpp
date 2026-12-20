#include "Crash.h"

void Crash::handlePress()
{
  // One safe draw in six. Every other round ends before the last row.
  won = false;
  crashAt = random(6) == 0 ? full + 1 : random(2, full + 1);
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
    displayed = ((crashAt + rows - 1) / rows) * rows;
  }
  else
  {
    displayed = reached >= full ? full : reached;
  }
  won = !crashed && reached >= full;
  if (!running && !crashed)
    displayed -= displayed % rows;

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
      if (crashed && ring <= crashRing)
        lightDriver->setColor(ring, led, 255, 0, 0);
      else if (position < completeRows)
      {
        if (running)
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
