#ifndef MAIN_H
#define MAIN_H
#define CALL_MODE_INIT 0 // no updates on init, can be used to disable updates
#define JSON_PATH_FXDATA 6

typedef struct Segment
{
  int r;
  int g;
  int b;
  int brightness;
} segment;

#ifndef DEFINE_GLOBAL_VARS
#define GLOBAL extern
#define _INIT(x)
#define _INIT_N(x)
#else
#define GLOBAL
#define _INIT(x) = x
#define UNPACK(...) __VA_ARGS__
#define _INIT_N(x) UNPACK x
#endif
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>
#include <ESPAsyncTCP.h>
#include <LittleFS.h>
#include <ESPAsyncWebServer.h>
#include "json/ArduinoJson-v6.h"
#include "json/AsyncJson-v6.h"
#include <FastLED.h>
#include <Preferences.h>
#include "fcn_declare.h"

constexpr unsigned int levelMode = 2;
constexpr unsigned int crashMode = 3;
constexpr unsigned int stackMode = 4;
constexpr unsigned int bakOffMode = 5;
constexpr unsigned int defaultLevels = 3;
constexpr unsigned int defaultBierMinRoll = 1;
constexpr unsigned int defaultCrashSixChance = 17;
constexpr unsigned int defaultStackStartInterval = 300;
constexpr unsigned int defaultStackSpeedIncrease = 20;
constexpr unsigned int defaultBakOffTime = 120;
constexpr unsigned int minBakOffTime = 30;
constexpr unsigned int maxBakOffTime = 900;
GLOBAL unsigned int gamemode _INIT(0);
GLOBAL unsigned int levels _INIT(defaultLevels);
GLOBAL unsigned int bierMinRoll _INIT(defaultBierMinRoll);
GLOBAL bool crashRoundUp _INIT(true);
GLOBAL unsigned int crashSixChance _INIT(defaultCrashSixChance);
GLOBAL unsigned int stackStartInterval _INIT(defaultStackStartInterval);
GLOBAL unsigned int stackSpeedIncrease _INIT(defaultStackSpeedIncrease);
GLOBAL unsigned int bakOffTime _INIT(defaultBakOffTime);
GLOBAL bool gameRestartRequested _INIT(false);

GLOBAL Preferences prefs;

GLOBAL int test _INIT(1);
GLOBAL int primaryR _INIT(255);
GLOBAL int primaryG _INIT(255);
GLOBAL int primaryB _INIT(0);
GLOBAL int secondaryR _INIT(255);
GLOBAL int secondaryG _INIT(255);
GLOBAL int secondaryB _INIT(0);
GLOBAL int bri _INIT(200);

GLOBAL char cmDNS[33] _INIT("test.local");
GLOBAL AsyncWebServer server _INIT_N(((80)));

GLOBAL StaticJsonDocument<10240> doc;
GLOBAL volatile uint8_t jsonBufferLock _INIT(0);
GLOBAL JsonDocument *fileDoc;

GLOBAL AsyncWebSocket ws _INIT_N((("/ws")));

#define DEBUG_PRINT(x) Serial.print(x)
#define DEBUG_PRINTLN(x) Serial.println(x)
#define DEBUG_PRINTF(x...) Serial.printf(x)

GLOBAL byte interfaceUpdateCallMode _INIT(CALL_MODE_INIT);

#define LED_PIN 14
#define NUMSEGMENTS 6
constexpr unsigned int allSegments = (1u << NUMSEGMENTS) - 1;
GLOBAL unsigned int enabledSegments _INIT(allSegments);
#define PIXELSPERSEGMENT 14 // Popular NeoPixel ring size

extern CRGB pixels[PIXELSPERSEGMENT * NUMSEGMENTS];
#endif // MAIN_H