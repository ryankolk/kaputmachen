#include "Button.h"
#include <Arduino.h>

constexpr int buttonPin = 13;
// Preserve the original short/long press timing on this board.
constexpr int pressedState = HIGH;
const unsigned long longPressThreshold = 1000; // Threshold for long press in milliseconds

Button::Button()
{
  pinMode(buttonPin, INPUT_PULLUP);
  lastButtonState = !pressedState;
  lastDebounceTime = 0;
  buttonState = !pressedState;
}

bool Button::heldAtBoot() const
{
  if (digitalRead(buttonPin) != pressedState)
    return false;
  delay(debounceDelay);
  return digitalRead(buttonPin) == pressedState;
}

void Button::checkPress(bool immediateRelease)
{
  int reading = digitalRead(buttonPin);
  unsigned long currentTime = millis();

  if (reading != lastButtonState)
  {
    lastDebounceTime = currentTime;
  }

  // A timed game scores the first release edge. The next press still needs debounce.
  if ((immediateRelease && reading != pressedState) || currentTime - lastDebounceTime > debounceDelay)
  {
    if (reading != buttonState)
    {
      buttonState = reading;

      if (buttonState == pressedState)
      {
        // Button pressed
        pressStartTime = currentTime;
        if (pressCallback)
          pressCallback();
      }
      else
      {
        // Button released
        unsigned long pressDuration = currentTime - pressStartTime;
        if (pressDuration >= longPressThreshold)
        {
          if (longPressCallback)
            longPressCallback();
        }
        else
        {
          if (shortPressCallback)
            shortPressCallback();
        }
      }
    }
  }

  lastButtonState = reading;
}