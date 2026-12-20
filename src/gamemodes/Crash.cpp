#include "Crash.h"

void Crash::handlePress()
{
  // One safe draw in six. Every other round ends before the last row.
  crashAt = random(6) == 0 ? full + 1 : random(2, full + 1);
  started = millis();
  running = true;
  displayed = 0;
  advance(false);
}

void Crash::advance(bool released)
{
  if (!running)
    return;

  // The bottom LED lights immediately. Compare before scoring a release
  // so a delayed frame cannot skip over the predetermined crash point.
  const unsigned long reached = 1 + (millis() - started) / rowMs;
  const bool crashed = reached >= crashAt && crashAt <= full;
  running = !released && !crashed && reached < full;
  if (running && reached == displayed)
    return;

  if (crashed)
  {
    displayed = ((crashAt + rows - 1) / rows) * rows;
  }
  else
  {
    displayed = reached >= full ? full : reached;
  }
  if (!running && !crashed)
    displayed -= displayed % rows;

  lightDriver->clearBuffer();
  const unsigned int crashRing = (crashAt - 1) / rows;
  for (unsigned int ring = 0; ring < NUMSEGMENTS; ++ring)
  {
    for (unsigned int led = 0; led < PIXELSPERSEGMENT; ++led)
    {
      // Count up the two sides together: 0, (1,13), (2,12), ... 7.
      const unsigned int row = led < rows ? led : PIXELSPERSEGMENT - led;
      if (crashed && ring <= crashRing)
        lightDriver->setColor(ring, led, 255, 0, 0);
      else if (ring * rows + row < displayed)
      {
        if (running)
          lightDriver->setColor(ring, led, primaryR, primaryG, primaryB);
        else
          lightDriver->setColor(ring, led, secondaryR, secondaryG, secondaryB);
      }
    }
  }
  lightDriver->update();
}
