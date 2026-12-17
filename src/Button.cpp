#include "Button.h"
#include <Arduino.h>

const int buttonPin = 13;                      // Define the pin where the button is connected
const unsigned long longPressThreshold = 1000; // Threshold for long press in milliseconds

Button::Button()
{
  pinMode(buttonPin, INPUT_PULLUP);
  lastButtonState = LOW;
  lastDebounceTime = 0;
  buttonState = LOW;
}

void Button::checkPress()
{
  int reading = digitalRead(buttonPin);
  unsigned long currentTime = millis();

  if (reading != lastButtonState)
  {
    lastDebounceTime = currentTime;
  }

  if ((currentTime - lastDebounceTime) > debounceDelay)
  {
    if (reading != buttonState)
    {
      buttonState = reading;

      if (buttonState == HIGH)
      {
        // Button pressed
        pressStartTime = currentTime;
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