#define DEFINE_GLOBAL_VARS
#include "main.h"
#include <ArduinoOTA.h>
#include <EEPROM.h>
#include <memory>
#include "webserver.h"
#include "gamemodes/KaputtMachen.h"
#include "gamemodes/BierKwartier.h"
#include "gamemodes/Crash.h"
#include "gamemodes/Stack.h"
#include "gamemodes/BakOff.h"

namespace
{
constexpr int bootCounterAddress = 0;
constexpr int bootThreshold = 6;
constexpr unsigned long bootResetTime = 60000;
bool recovery = false;
Button *button;
LightDriver *lights;
std::unique_ptr<GameMode> game;

void startGame()
{
  // Switch only between frames, never inside an async HTTP callback.
  gameRestartRequested = false;
  if (gamemode == 1)
    game.reset(new BierKwartier(bierMinRoll - 1));
  else if (gamemode == crashMode)
    game.reset(new Crash(crashRoundUp, crashSixChance));
  else if (gamemode == stackMode)
    game.reset(new Stack(stackStartInterval, stackSpeedIncrease));
  else if (gamemode == bakOffMode)
    game.reset(new BakOff(bakOffTime));
  else
    game.reset(new KaputtMachen(gamemode == levelMode ? levels : 1, enabledSegments));
  game->setLightDriver(lights);
}

bool bootLoopDetected()
{
  EEPROM.begin(512);
  const int count = EEPROM.read(bootCounterAddress);
  const bool repeated = count != 0xff && count >= bootThreshold;
  EEPROM.write(bootCounterAddress, repeated ? 0 : (count == 0xff ? 1 : count + 1));
  EEPROM.commit();
  return repeated;
}

void startOTA()
{
  const IPAddress ip(4, 3, 2, 1);
  WiFi.persistent(false);
  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(ip, ip, IPAddress(255, 255, 255, 0));
  WiFi.softAP(recovery ? "KaputMachen-Recovery" : "KaputMachen", "12345678");
  ArduinoOTA.setPort(8266);
  ArduinoOTA.onStart([] { Serial.println("OTA started"); });
  ArduinoOTA.onEnd([] { Serial.println("OTA finished"); });
  ArduinoOTA.onError([](ota_error_t error) { Serial.printf("OTA error %u\n", error); });
  ArduinoOTA.begin();
}
}

void setup()
{
  Serial.begin(115200);
  static Button gameButton;
  button = &gameButton;
  // Manual recovery must work even when flash-backed settings are broken.
  recovery = button->heldAtBoot() || bootLoopDetected();
  startOTA();
  if (recovery)
    return;

  prefs.begin("kaputtmachen", false);
  gamemode = prefs.getUInt("gamemode", 0);
  if (gamemode > bakOffMode)
    gamemode = 0;
  enabledSegments = prefs.getUInt("enabledSegments", allSegments);
  if (!enabledSegments || enabledSegments > allSegments)
    enabledSegments = allSegments;
  levels = prefs.getUInt("levels", defaultLevels);
  if (levels < 1 || levels > PIXELSPERSEGMENT)
    levels = defaultLevels;
  bierMinRoll = prefs.getUInt("bierMinRoll", defaultBierMinRoll);
  if (bierMinRoll < 1 || bierMinRoll > NUMSEGMENTS)
    bierMinRoll = defaultBierMinRoll;
  crashRoundUp = prefs.getUInt("crashRoundUp", 1) != 0;
  crashSixChance = prefs.getUInt("crashSixChance", defaultCrashSixChance);
  if (crashSixChance > 100)
    crashSixChance = defaultCrashSixChance;
  stackStartInterval = prefs.getUInt("stackStartInterval", defaultStackStartInterval);
  if (stackStartInterval < 100 || stackStartInterval > 1000)
    stackStartInterval = defaultStackStartInterval;
  stackSpeedIncrease = prefs.getUInt("stackSpeedIncrease", defaultStackSpeedIncrease);
  if (stackSpeedIncrease < 5 || stackSpeedIncrease > 100)
    stackSpeedIncrease = defaultStackSpeedIncrease;
  bakOffTime = prefs.getUInt("bakOffTime", defaultBakOffTime);
  if (bakOffTime < minBakOffTime || bakOffTime > maxBakOffTime)
    bakOffTime = defaultBakOffTime;
  primaryR = prefs.getUInt("primaryR", 255);
  primaryG = prefs.getUInt("primaryG", 255);
  primaryB = prefs.getUInt("primaryB", 0);
  secondaryR = prefs.getUInt("secondaryR", 255);
  secondaryG = prefs.getUInt("secondaryG", 255);
  secondaryB = prefs.getUInt("secondaryB", 0);
  bri = prefs.getUInt("bri", 200);

  static LightDriver driver;
  lights = &driver;
  startGame();
  button->setPressCallback([] { game->handlePress(); });
  button->setShortPressCallback([] { game->handleShortPress(); });
  button->setLongPressCallback([] { game->handleLongPress(); });
  ws.onEvent(wsEvent);
  initServer();
}

void loop()
{
  ArduinoOTA.handle();
  if (recovery)
  {
    delay(1);
    return;
  }

  if (gameRestartRequested)
    startGame();
  button->checkPress(gamemode == crashMode);
  game->update();
  handleWs();

  static bool bootCounterReset = false;
  if (!bootCounterReset && millis() >= bootResetTime)
  {
    EEPROM.write(bootCounterAddress, 0);
    EEPROM.end();
    bootCounterReset = true;
  }
}
