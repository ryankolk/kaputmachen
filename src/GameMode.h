#ifndef GAMEMODE_H
#define GAMEMODE_H

#include "LightDriver.h"
#include "Button.h"
#include "main.h"
class GameMode
{
public:
  virtual ~GameMode() {}

  virtual void handlePress() {}
  virtual void handleShortPress() = 0;
  virtual void handleLongPress() = 0;
  virtual void update() = 0;

  void setLightDriver(LightDriver *driver)
  {
    driver->clearBuffer(); // Clear the buffer before setting the driver
    driver->update(); // Ensure the driver is ready
    lightDriver = driver;
  }

protected:
  LightDriver *lightDriver;
};

#endif // GAMEMODE_H