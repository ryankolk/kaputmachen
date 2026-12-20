#include "KaputtMachen.h"

void KaputtMachen::handleLongPress()
{
  spinning = false;
  triggeredRingSpinning = false;
  for (auto &hit : hits)
    hit = 0;
  draw();
}

void KaputtMachen::handleShortPress()
{
  if (spinning)
    return;

  // A short press during the trigger animation starts the next round.
  triggeredRingSpinning = false;

  // Full rings remain in the spin so landing on one can keep it rolling.
  count = 0;
  for (unsigned int ring = 0; ring < NUMSEGMENTS; ++ring)
    if (enabled & (1u << ring))
      candidates[count++] = ring;
  if (!count)
    return;

  step = 0;
  lastStep = random(3, 5) * count + random(count);
  interval = 40;
  stepStart = millis();
  spinning = true;
}

void KaputtMachen::draw(unsigned int fade)
{
  for (unsigned int ring = 0; ring < NUMSEGMENTS; ++ring)
  {
    // Round up each boundary so every hit adds LEDs, including the last.
    const unsigned int filled = (hits[ring] * PIXELSPERSEGMENT + levels - 1) / levels;
    unsigned int intensity = 0;
    if (spinning)
    {
      if (ring == candidates[step % count])
        intensity = fade;
      else if (ring == candidates[(step + count - 1) % count])
        intensity = 255 - fade;
    }

    for (unsigned int led = 0; led < PIXELSPERSEGMENT; ++led)
    {
      const int base = led < filled ? 255 - intensity : 0;
      lightDriver->setColor(ring, led,
          (secondaryR * base + primaryR * intensity) / 255,
          (secondaryG * base + primaryG * intensity) / 255,
          (secondaryB * base + primaryB * intensity) / 255);
    }
  }
  lightDriver->update();
}

void KaputtMachen::update()
{
  if (triggeredRingSpinning)
  {
    lightDriver->cycleSegment(triggeredRing, secondaryR, secondaryG, secondaryB);
    return;
  }

  if (!spinning)
    return;

  const unsigned long elapsed = millis() - stepStart;
  if (elapsed < interval)
  {
    draw(elapsed * 255 / interval);
    return;
  }
  if (step < lastStep)
  {
    ++step;
    stepStart = millis();
    interval = 40 + step * 160 / lastStep;
    return;
  }

  const unsigned int ring = candidates[lastStep % count];
  if (hits[ring] >= levels)
  {
    hits[ring] = 0;
    spinning = false;
    triggeredRing = ring;
    triggeredRingSpinning = true;
    draw();
    return;
  }

  ++hits[ring];
  spinning = false;
  draw();
}
