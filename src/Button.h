#ifndef BUTTON_H
#define BUTTON_H

#include <functional>

class Button
{
public:
  using Callback = std::function<void()>;

  Button();
  bool heldAtBoot() const;

  void setPressCallback(Callback cb) { pressCallback = cb; }

  void setShortPressCallback(Callback cb)
  {
    shortPressCallback = cb;
  }

  void setLongPressCallback(Callback cb)
  {
    longPressCallback = cb;
  }

  void checkPress(bool immediateRelease = false);

private:
  Callback pressCallback;
  Callback shortPressCallback;
  Callback longPressCallback;

  int buttonState;
  int lastButtonState;
  unsigned long lastDebounceTime;
  unsigned long pressStartTime;
  const unsigned long debounceDelay = 50; // Debounce delay in milliseconds
};

#endif // BUTTON_H