#define DEFINE_GLOBAL_VARS
#include "main.h"
#include <EEPROM.h>

#include "server.h"
// #include "light.h"
#include <ArduinoOTA.h>

#include "Button.h"
#include "LightDriver.h"

#include "gamemodes/KaputtMachen.h"
#include "gamemodes/BierKwartier.h"

LightDriver *lightDriver;
Button *button;
GameMode *currentGameMode = nullptr;

unsigned int gamemode = 0;

void setGameMode(unsigned int mode)
{
  if (currentGameMode)
  {
    delete currentGameMode;
    currentGameMode = nullptr;
  }

  switch (mode)
  {
  case 0:
    currentGameMode = new KaputtMachen();
    break;
  case 1:
    currentGameMode = new BierKwartier();
    break;
  default:
    return; // Invalid mode, do nothing
    break;
  }

  currentGameMode->setLightDriver(lightDriver);
  button->setShortPressCallback([]
                                { currentGameMode->handleShortPress(); });
  button->setLongPressCallback([]
                               { currentGameMode->handleLongPress(); });

  gamemode = mode;
}
const int bootCounterAddress = 0;
const int bootThreshold = 6;
const unsigned long bootResetTime = 60000; // 1 minute
void setup()
{
  prefs.begin("kaputtmachen", false);

  EEPROM.begin(512);

  // Read boot counter
  int bootCounter = EEPROM.read(bootCounterAddress);
  bootCounter++;
  EEPROM.write(bootCounterAddress, bootCounter);
  EEPROM.commit();

  // Check for bootloop
  if (bootCounter > bootThreshold)
  {
    EEPROM.write(bootCounterAddress, 0);
    EEPROM.commit();
    Serial.println("Bootloop detected! Taking corrective action.");
    WiFi.mode(WIFI_AP);
    WiFi.softAPConfig(IPAddress(4, 3, 2, 1), IPAddress(4, 3, 2, 1), IPAddress(255, 255, 255, 0));
    WiFi.softAP("KaputMachen", "12345678", 1, false);
    ArduinoOTA.onStart([]()
                       { Serial.println("Start"); });
    ArduinoOTA.onEnd([]()
                     { Serial.println("\nEnd"); });
    ArduinoOTA.onProgress([](unsigned int progress, unsigned int total)
                          { Serial.printf("Progress: %u%%\r", (progress / (total / 100))); });
    ArduinoOTA.onError([](ota_error_t error)
                       {
    Serial.printf("Error[%u]: ", error);
    if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
    else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
    else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
    else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
    else if (error == OTA_END_ERROR) Serial.println("End Failed"); });
    ArduinoOTA.begin();
    // Take corrective action, e.g., enter safe mode or halt the system
    while (true)
    {
      ArduinoOTA.handle();
      delay(20);
    }
  }

  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(IPAddress(4, 3, 2, 1), IPAddress(4, 3, 2, 1), IPAddress(255, 255, 255, 0));
  WiFi.softAP("KaputMachen", "12345678", 1, false);

  initServer();
  Serial.begin(115200);

  lightDriver = new LightDriver();
  button = new Button();
  // setupLight();
  // test = 0;
  ws.onEvent(wsEvent);

  ArduinoOTA.onStart([]()
                     { Serial.println("Start"); });
  ArduinoOTA.onEnd([]()
                   { Serial.println("\nEnd"); });
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total)
                        { Serial.printf("Progress: %u%%\r", (progress / (total / 100))); });
  ArduinoOTA.onError([](ota_error_t error)
                     {
    Serial.printf("Error[%u]: ", error);
    if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
    else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
    else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
    else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
    else if (error == OTA_END_ERROR) Serial.println("End Failed"); });
  ArduinoOTA.begin();

  // get the gamemode, primary rgb and secodary rgb from preferences
  gamemode = prefs.getUInt("gamemode", 0);
  primaryR = prefs.getUInt("primaryR", 255);
  primaryG = prefs.getUInt("primaryG", 255);
  primaryB = prefs.getUInt("primaryB", 0);
  secondaryR = prefs.getUInt("secondaryR", 255);
  secondaryG = prefs.getUInt("secondaryG", 255);
  secondaryB = prefs.getUInt("secondaryB", 0);
  bri = prefs.getUInt("bri", 200);

  setGameMode(gamemode);
}
int test1 = 0;
void loop()
{
  // if (!test1)
  // {
  //   if (currentGameMode)
  //   {
  //     currentGameMode->handleShortPress();
  //     test1 = 1;
  //   }
  // }
  button->checkPress();
  // lightDriver->update();

  if (currentGameMode)
    currentGameMode->update();

  handleWs();

  // Reset boot counter after 1 minute
  static unsigned long bootResetStartTime = millis();
  static bool bootCounterReset = false;
  if (millis() - bootResetStartTime > bootResetTime && !bootCounterReset)
  {
    EEPROM.write(bootCounterAddress, 0);
    EEPROM.commit();
    bootCounterReset = true;
  }
  ArduinoOTA.handle();
}