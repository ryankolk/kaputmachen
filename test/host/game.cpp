#include "gamemodes/KaputtMachen.h"
#include "gamemodes/Crash.h"

unsigned long now = 0;
int landing = 0;
int crashRow = 0;

void spin(KaputtMachen &game, int index)
{
  landing = index;
  game.handleShortPress();
  for (int i = 0; i < 400; ++i)
  {
    now += 10;
    game.update();
  }
}

void testKaputtMachen()
{
  LightDriver lights;
  for (int target = 1; target <= 14; ++target)
  {
    KaputtMachen game(target, 63);
    game.lightDriver = &lights;
    for (int hit = 1; hit <= target; ++hit)
    {
      spin(game, 2);
      lights.check(2, 14 - (target - hit) * 14 / target);
    }
    game.handleShortPress();
    for (int i = 0; i < 1000; ++i)
    {
      now += 10;
      game.update();
    }
    assert(lights.lastCycledRing == 2 && lights.cycleCalls > 0);
    for (int led = 0; led < 14; ++led)
    {
      for (int ring = 0; ring < 6; ++ring)
        if (ring != 2)
          assert(!lights.red[ring][led] && !lights.green[ring][led] && !lights.blue[ring][led]);
    }
  }

  KaputtMachen game(3, 0b100001);
  game.lightDriver = &lights;
  spin(game, 1);
  spin(game, 0);
  spin(game, 1);
  lights.check(0, 5);
  lights.check(5, 10);
  spin(game, 1);
  spin(game, 0);
  spin(game, 0);
  spin(game, 0); // Nothing eligible.
  lights.check(0, 14);
  lights.check(5, 14);
  for (int i = 1; i < 5; ++i)
    lights.check(i, 0);
  game.handleLongPress();
  for (int i = 0; i < 6; ++i)
    lights.check(i, 0);
  spin(game, 1);
  lights.check(5, 5);
  game.handleShortPress();
  game.handleLongPress();
  now += 5000;
  game.update();
  lights.check(5, 0);
}

void testKaputtMachenFullRingSpin()
{
  const int levelTargets[] = {1, 3};
  for (const int levels : levelTargets)
  {
    LightDriver lights;
    KaputtMachen game(levels, 0b11);
    game.lightDriver = &lights;
    landing = 0;
    for (int hit = 0; hit < levels; ++hit)
      spin(game, 0);
    lights.check(0, 14);

    game.handleShortPress();
    for (int i = 0; i < 900; ++i)
    {
      now += 10;
      game.update();
    }

    // The full first ring rotates locally; no other ring should animate.
    assert(lights.lastCycledRing == 0 && lights.cycleCalls > 0);
    for (int ring = 1; ring < 6; ++ring)
      for (int led = 0; led < 14; ++led)
        assert(!lights.red[ring][led] && !lights.green[ring][led] && !lights.blue[ring][led]);

    const int priorCalls = lights.cycleCalls;
    const int priorPosition = lights.lastCyclePosition;
    now += 80;
    game.update();
    assert(lights.cycleCalls == priorCalls + 1);
    assert(lights.lastCycledRing == 0 && lights.lastCyclePosition != priorPosition);

    // The next short press launches a fresh roll and can fill the other ring.
    landing = 1;
    spin(game, 1);
    lights.check(0, 0);
    lights.check(1, 14 - (levels - 1) * 14 / levels);
  }
}

void testCrash()
{
  LightDriver lights;
  Crash game;
  game.lightDriver = &lights;
  landing = 0;
  game.handlePress();
  assert(!lights.blue[0][0] && !lights.blue[0][1]);
  now += 60;
  game.update();
  assert(lights.blue[0][0] > 0 && lights.blue[0][0] < 255);
  assert(!lights.blue[0][1] && !lights.blue[0][13]);
  now += 65;
  game.update();
  assert(lights.blue[0][0] == 255);
  assert(!lights.blue[0][1] && !lights.blue[0][13]);
  now += 60;
  game.update();
  assert(lights.blue[0][1] > 0 && lights.blue[0][1] < 255);
  now += 65;
  game.update();
  assert(lights.blue[0][1] == 255 && lights.blue[0][13] == 255);
  assert(!lights.blue[0][2]);
  game.handleShortPress();
  lights.check(0, 0);
  assert(!lights.red[0][0]);

  landing = 1;
  crashRow = 13;
  game.handlePress();
  now += 1499;
  game.handleLongPress();
  lights.check(0, 14);
  lights.check(1, 0);
  game.handlePress();
  now += 1500;
  game.handleLongPress();
  for (int led = 0; led < 14; ++led)
  {
    assert(lights.red[0][led] == 255);
    assert(!lights.green[0][led] && !lights.blue[0][led]);
    assert(lights.red[1][led] == 255);
    assert(!lights.green[1][led] && !lights.blue[1][led]);
  }
  lights.check(2, 0);

  // Exhaust the six possible draws, including a skipped final frame.
  for (landing = 0; landing < 6; ++landing)
  {
    crashRow = 17;
    game.handlePress();
    now += 9000;
    game.update();
    game.handleLongPress();
    for (int i = 0; i < 6; ++i)
    {
      lights.check(i, landing == 0 ? 14 : 0);
      for (int led = 0; led < 14; ++led)
      {
        assert(lights.red[i][led] == (landing != 0 && i <= 2 ? 255 : 0));
        assert(!lights.blue[i][led]);
      }
    }
    if (landing == 0)
    {
      const int previousCalls = lights.allCycleCalls;
      now += 10;
      game.update();
      assert(lights.allCycleCalls == previousCalls + 1);
      for (int ring = 0; ring < 6; ++ring)
        assert(lights.green[ring][lights.allCyclePosition - 1] == 255);
    }
    else
    {
      const int previousCalls = lights.allCycleCalls;
      game.update();
      assert(lights.allCycleCalls == previousCalls);
    }
  }
}

void testCrashWinCompletesFadeOnTime()
{
  LightDriver lights;
  Crash game;
  game.lightDriver = &lights;
  landing = 0;
  game.handlePress();

  now += 46 * 125;
  game.update();
  now += 60;
  game.update();
  assert(lights.blue[5][6] > 0 && lights.blue[5][6] < 255);
  assert(lights.blue[5][7] > 0 && lights.blue[5][7] < 255);

  now += 65;
  game.update();
  lights.check(5, 14);
}

int main()
{
  testKaputtMachen();
  testKaputtMachenFullRingSpin();
  testCrash();
  testCrashWinCompletesFadeOnTime();
}
