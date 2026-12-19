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
    spin(game, 2); // Candidate 2 now maps to ring 3.
    lights.check(2, 14);
    lights.check(3, 14 - (target - 1) * 14 / target);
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

void testCrash()
{
  LightDriver lights;
  Crash game;
  game.lightDriver = &lights;
  landing = 0;
  game.handlePress();
  assert(lights.blue[0][0] && !lights.blue[0][1]);
  now += 125;
  game.update();
  assert(lights.blue[0][1] && lights.blue[0][13] && !lights.blue[0][2]);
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
  assert(lights.red[0][0] && !lights.blue[0][0]);

  // Exhaust the six possible draws, including a skipped final frame.
  for (landing = 0; landing < 6; ++landing)
  {
    crashRow = 48;
    game.handlePress();
    now += 9000;
    game.update();
    game.handleLongPress();
    for (int i = 0; i < 6; ++i)
    {
      lights.check(i, landing == 0 ? 14 : 0);
      assert(lights.red[i][0] == (landing == 0 ? 0 : 255));
    }
  }
}

int main()
{
  testKaputtMachen();
  testCrash();
}
