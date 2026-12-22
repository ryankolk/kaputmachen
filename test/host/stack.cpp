#include "gamemodes/Stack.h"

unsigned long now = 0;

int main()
{
  LightDriver lights;
  Stack game(300, 20);
  game.lightDriver = &lights;
  game.update();
  for (int ring = 0; ring < 6; ++ring)
    for (int led = 0; led < 14; ++led)
      assert(lights.blue[ring][led] == (ring < 3 ? 255 : 0));

  now += 300;
  game.update();
  for (int ring = 0; ring < 6; ++ring)
    for (int led = 0; led < 14; ++led)
    {
      assert(lights.blue[ring][led] == (ring >= 1 && ring <= 3 ? 255 : 0));
      assert(lights.green[ring][led] == 0);
    }

  game.handlePress();
  game.handleShortPress();
  for (int led = 0; led < 14; ++led)
  {
    assert(lights.blue[0][led] == 255);
    for (int ring = 1; ring <= 2; ++ring)
    {
      if (led % 2 == 0)
      {
        assert(lights.blue[ring][led] == 255);
        assert(lights.green[ring][led] == 0);
      }
      else
      {
        assert(lights.blue[ring][led] == 0);
        assert(lights.green[ring][led] == 255);
      }
    }
    assert(lights.green[3][led] == 255);
  }

  game.handlePress();
  game.handleShortPress();
  for (int led = 0; led < 14; ++led)
  {
    assert(lights.red[0][led] == 0);
    for (int ring = 1; ring <= 2; ++ring)
    {
      if (led % 2 == 0)
        assert(lights.blue[ring][led] == 255);
      else
        assert(lights.green[ring][led] == 255);
    }
    assert(lights.red[3][led] == 0 && lights.green[3][led] == 0);
  }
  now += 450;
  game.update();
  assert(lights.red[0][0] == 255);
  assert(lights.blue[1][0] == 255 && lights.blue[2][0] == 255);
  assert(lights.green[1][7] == 255 && lights.green[2][7] == 255);
  assert(lights.green[3][0] == 255);
  assert(lights.red[3][0] == 0 && lights.blue[3][0] == 0);
  now += 1000;
  game.update();
  assert(lights.red[0][0] > 0 && lights.red[0][0] < 255);
  assert(lights.blue[0][0] == 0);
  assert(lights.blue[1][0] == 255 && lights.green[1][7] == 255);
  assert(lights.green[3][0] > 0 && lights.green[3][0] < 255);
  assert(lights.red[3][0] == 0 && lights.blue[3][0] == 0);
  game.handlePress();
  game.handleShortPress();
  for (int led = 0; led < 14; ++led)
  {
    assert(lights.blue[0][led] == 255);
    if (led % 2 == 0)
      assert(lights.blue[1][led] == 255);
    else
      assert(lights.green[1][led] == 255);
    assert(lights.green[2][led] == 255);
  }
  now += 207;
  game.update();
  assert(lights.blue[0][0] == 255 && lights.blue[1][0] == 255);
  assert(lights.green[1][7] == 255);
  now += 1;
  game.update();
  assert(lights.blue[1][0] == 255 && lights.blue[2][0] == 255);
  assert(lights.green[1][7] == 255 && lights.green[2][7] == 255);
  now += 208;
  game.update();
  assert(lights.blue[2][0] == 255 && lights.blue[3][0] == 255);
  assert(lights.green[2][7] == 255);

  game.handlePress();
  game.handleShortPress();
  assert(lights.blue[1][0] == 0 && lights.green[1][7] == 0);
  assert(lights.blue[2][0] == 255 && lights.green[2][7] == 255);
  assert(lights.red[3][0] == 0);

  now += 450;
  game.update();
  assert(lights.red[3][0] == 255);
  assert(lights.green[1][0] == 255 && lights.blue[2][0] == 255);
  assert(lights.green[2][7] == 255);
  now += 1000;
  game.update();
  assert(lights.red[3][0] > 0 && lights.red[3][0] < 255);
  assert(lights.blue[2][0] == 255 && lights.green[2][7] == 255);
  assert(lights.green[1][0] > 0 && lights.green[1][0] < 255);
  assert(lights.red[1][0] == 0 && lights.blue[1][0] == 0);
  assert(lights.blue[0][0] == 0);
  game.handlePress();
  game.handleShortPress();
  assert(lights.blue[0][0] == 255 && lights.green[2][0] == 255);

  for (int step = 0; step < 3; ++step)
  {
    now += 173;
    game.update();
  }
  game.handlePress();
  for (int led = 0; led < 14; ++led)
  {
    assert(lights.red[2][led] == 255 && lights.blue[2][led] == 255);
    assert(lights.green[2][led] == 0);
    for (int ring = 0; ring < 6; ++ring)
    {
      if (ring == 3)
        assert(lights.red[ring][led] == 0);
      else if (ring != 2)
        assert(lights.red[ring][led] == 255);
      assert(lights.green[ring][led] == 0);
      if (ring != 2)
        assert(lights.blue[ring][led] == 0);
    }
  }
  now += 450;
  game.update();
  for (int ring = 0; ring < 6; ++ring)
  {
    if (ring == 2)
      assert(lights.red[ring][0] == 255 && lights.blue[ring][0] == 255);
    else
    {
      assert(lights.red[ring][0] == 255);
      assert(lights.green[ring][0] == 0 && lights.blue[ring][0] == 0);
    }
  }
  now += 450;
  game.update();
  assert(lights.red[2][0] == 255 && lights.blue[2][0] == 255);
  assert(lights.red[3][0] == 0);
  assert(lights.red[0][0] == 255 && lights.red[5][0] == 255);

  game.handlePress();
  for (int ring = 0; ring < 6; ++ring)
    for (int led = 0; led < 14; ++led)
      assert(lights.blue[ring][led] == (ring < 3 ? 255 : 0));

  game.handlePress();
  game.handlePress();
  for (int ring = 0; ring < 6; ++ring)
    for (int led = 0; led < 14; ++led)
    {
      assert(lights.green[ring][led] == 0);
      if (ring < 3 && led % 2 == 0)
        assert(lights.blue[ring][led] == 255);
      else
        assert(lights.blue[ring][led] == 0);
    }
  now += 450;
  game.update();
  for (int ring = 0; ring < 6; ++ring)
    for (int led = 0; led < 14; ++led)
    {
      if (ring < 3 && led % 2 == 0)
      {
        assert(lights.red[ring][led] == 255 && lights.blue[ring][led] == 255);
        assert(lights.green[ring][led] == 0);
      }
      else
        assert(lights.green[ring][led] == (ring < 3 ? 255 : 0));
    }
}
