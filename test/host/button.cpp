#include <Arduino.h>
#include <cassert>
#include "Button.h"

unsigned long now = 0;
int pin = LOW;

int main()
{
  Button button;
  assert(!button.heldAtBoot());
  pin = HIGH;
  assert(button.heldAtBoot());

  int presses = 0;
  button.setPressCallback([&] { ++presses; });
  int shortPresses = 0, longPresses = 0;
  button.setShortPressCallback([&] { ++shortPresses; });
  button.setLongPressCallback([&] { ++longPresses; });
  auto settle = [&](int value) {
    pin = value;
    button.checkPress();
    delay(51);
    button.checkPress();
  };
  settle(LOW);
  delay(2000);
  settle(HIGH);
  settle(LOW);
  assert(shortPresses == 1 && longPresses == 0);
  settle(HIGH);
  delay(1000);
  settle(LOW);
  assert(presses == 2 && shortPresses == 1 && longPresses == 1);
  settle(HIGH);
  assert(presses == 3);
  pin = LOW;
  button.checkPress(true);
  assert(shortPresses == 2);
  settle(LOW);
  assert(shortPresses == 2);
}
