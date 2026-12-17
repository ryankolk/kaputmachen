#ifndef WLED_FCN_DECLARE_H
#define WLED_FCN_DECLARE_H

/*
 * All globally accessible functions are declared here
 */

template <typename DestType>
bool getJsonValue(const JsonVariant &element, DestType &destination)
{
  if (element.isNull())
  {
    return false;
  }

  destination = element.as<DestType>();
  return true;
}

template <typename DestType, typename DefaultType>
bool getJsonValue(const JsonVariant &element, DestType &destination, const DefaultType defaultValue)
{
  if (!getJsonValue(element, destination))
  {
    destination = defaultValue;
    return false;
  }

  return true;
}

// colors.cpp
//  similar to NeoPixelBus NeoGammaTableMethod but allows dynamic changes (superseded by NPB::NeoGammaDynamicTableMethod)
class NeoGammaWLEDMethod
{
public:
  static uint8_t Correct(uint8_t value);                               // apply Gamma to single channel
  static uint32_t Correct32(uint32_t color);                           // apply Gamma to RGBW32 color (WLED specific, not used by NPB)
  static void calcGammaTable(float gamma);                             // re-calculates & fills gamma table
  static inline uint8_t rawGamma8(uint8_t val) { return gammaT[val]; } // get value from Gamma table (WLED specific, not used by NPB)
private:
  static uint8_t gammaT[];
};
#define gamma32(c) NeoGammaWLEDMethod::Correct32(c)
#define gamma8(c) NeoGammaWLEDMethod::rawGamma8(c)
uint32_t color_blend(uint32_t, uint32_t, uint16_t, bool b16 = false);
uint32_t color_add(uint32_t, uint32_t, bool fast = false);
uint32_t color_fade(uint32_t c1, uint8_t amount, bool video = false);
inline uint32_t colorFromRgbw(byte *rgbw) { return uint32_t((byte(rgbw[3]) << 24) | (byte(rgbw[0]) << 16) | (byte(rgbw[1]) << 8) | (byte(rgbw[2]))); }
void colorHStoRGB(uint16_t hue, byte sat, byte *rgb); // hue, sat to rgb
void colorKtoRGB(uint16_t kelvin, byte *rgb);
void colorCTtoRGB(uint16_t mired, byte *rgb);   // white spectrum to rgb
void colorXYtoRGB(float x, float y, byte *rgb); // only defined if huesync disabled TODO
void colorRGBtoXY(byte *rgb, float *xy);        // only defined if huesync disabled TODO
void colorFromDecOrHexString(byte *rgb, char *in);
bool colorFromHexString(byte *rgb, const char *in);
uint32_t colorBalanceFromKelvin(uint16_t kelvin, uint32_t rgb);
uint16_t approximateKelvinFromRGB(uint32_t rgb);
void setRandomColor(byte *rgb);

// ir.cpp
void applyRepeatActions();
byte relativeChange(byte property, int8_t amount, byte lowerBoundary = 0, byte higherBoundary = 0xFF);
void decodeIR(uint32_t code);
void decodeIR24(uint32_t code);
void decodeIR24OLD(uint32_t code);
void decodeIR24CT(uint32_t code);
void decodeIR40(uint32_t code);
void decodeIR44(uint32_t code);
void decodeIR21(uint32_t code);
void decodeIR6(uint32_t code);
void decodeIR9(uint32_t code);
void decodeIRJson(uint32_t code);

void initIR();
void handleIR();

// json.cpp
#include "ESPAsyncWebServer.h"
#include "json/ArduinoJson-v6.h"
#include "json/AsyncJson-v6.h"
#define CALL_MODE_DIRECT_CHANGE 1
// bool deserializeSegment(JsonObject elem, byte it, byte presetId = 0);
// bool deserializeState(JsonObject root);
// void serializeSegment(JsonObject& root, Segment& seg, byte id, bool forPreset = false, bool segmentBounds = true);
void serializeState(JsonObject root);
// void serializeInfo(JsonObject root);
// void serializeModeNames(JsonArray root);
// void serializeModeData(JsonArray root);
// void serveJson(AsyncWebServerRequest* request);

// led.cpp
void setValuesFromSegment(uint8_t s);
void setValuesFromMainSeg();
void setValuesFromFirstSelectedSeg();
void resetTimebase();
void toggleOnOff();
void applyBri();
void applyFinalBri();
void applyValuesToSelectedSegs();
void colorUpdated(byte callMode);
void stateUpdated(byte callMode);
void updateInterfaces(uint8_t callMode);
void handleTransitions();
void handleNightlight();
byte scaledBri(byte in);

#ifdef WLED_ENABLE_LOXONE
// lx_parser.cpp
bool parseLx(int lxValue, byte *rgbw);
void parseLxJson(int lxValue, byte segId, bool secondary);
#endif

// mqtt.cpp
bool initMqtt();
void publishMqtt();

// ntp.cpp
void handleTime();
void handleNetworkTime();
void sendNTPPacket();
bool checkNTPResponse();
void updateLocalTime();
void getTimeString(char *out);
bool checkCountdown();
void setCountdown();
byte weekdayMondayFirst();
void checkTimers();
void calculateSunriseAndSunset();
void setTimeFromAPI(uint32_t timein);

// overlay.cpp
void handleOverlayDraw();
void _overlayAnalogCountdown();
void _overlayAnalogClock();

// playlist.cpp
void shufflePlaylist();
void unloadPlaylist();
int16_t loadPlaylist(JsonObject playlistObject, byte presetId = 0);
void handlePlaylist();
void serializePlaylist(JsonObject obj);

// presets.cpp
void initPresetsFile();
void handlePresets();
bool applyPreset(byte index, byte callMode = CALL_MODE_DIRECT_CHANGE);
void applyPresetWithFallback(uint8_t presetID, uint8_t callMode, uint8_t effectID = 0, uint8_t paletteID = 0);
inline bool applyTemporaryPreset() { return applyPreset(255); };
void savePreset(byte index, const char *pname = nullptr, JsonObject saveobj = JsonObject());
inline void saveTemporaryPreset() { savePreset(255); };
void deletePreset(byte index);
bool getPresetName(byte index, String &name);

// network.cpp
int getSignalQuality(int rssi);
void WiFiEvent(WiFiEvent_t event);

// util.cpp
int getNumVal(const String *req, uint16_t pos);
// void parseNumber(const char* str, byte* val, byte minv=0, byte maxv=255);
// bool getVal(JsonVariant elem, byte* val, byte minv=0, byte maxv=255);
// bool updateVal(const char* req, const char* key, byte* val, byte minv=0, byte maxv=255);
// bool oappend(const char* txt); // append new c string to temp buffer efficiently
// bool oappendi(int i);          // append new number to temp buffer efficiently
// void sappend(char stype, const char* key, int val);
// void sappends(char stype, const char* key, char* val);
// void prepareHostname(char* hostname);
bool isAsterisksOnly(const char *str, byte maxLen);
bool requestJSONBufferLock(uint8_t module = 255);
void releaseJSONBufferLock();
uint16_t crc16(const unsigned char *data_p, size_t length);

// RAII guard class for the JSON Buffer lock
// Modeled after std::lock_guard
class JSONBufferGuard
{
  bool holding_lock;

public:
  inline JSONBufferGuard(uint8_t module = 255) : holding_lock(requestJSONBufferLock(module)){};
  inline ~JSONBufferGuard()
  {
    if (holding_lock)
      releaseJSONBufferLock();
  };
  inline JSONBufferGuard(const JSONBufferGuard &) = delete; // Noncopyable
  inline JSONBufferGuard &operator=(const JSONBufferGuard &) = delete;
  inline JSONBufferGuard(JSONBufferGuard &&r) : holding_lock(r.holding_lock) { r.holding_lock = false; }; // but movable
  inline JSONBufferGuard &operator=(JSONBufferGuard &&r)
  {
    holding_lock |= r.holding_lock;
    r.holding_lock = false;
    return *this;
  };
  inline bool owns_lock() const { return holding_lock; }
  explicit inline operator bool() const { return owns_lock(); };
  inline void release()
  {
    if (holding_lock)
      releaseJSONBufferLock();
    holding_lock = false;
  }
};

#ifdef WLED_ADD_EEPROM_SUPPORT
// wled_eeprom.cpp
void applyMacro(byte index);
void deEEP();
void deEEPSettings();
void clearEEPROM();
#endif

// wled_math.cpp
#ifndef WLED_USE_REAL_MATH
template <typename T>
T atan_t(T x);
float cos_t(float phi);
float sin_t(float x);
float tan_t(float x);
float acos_t(float x);
float asin_t(float x);
float floor_t(float x);
float fmod_t(float num, float denom);
#else
#include <math.h>
#define sin_t sin
#define cos_t cos
#define tan_t tan
#define asin_t asin
#define acos_t acos
#define atan_t atan
#define fmod_t fmod
#define floor_t floor
#endif

// wled_serial.cpp
void handleSerial();
void updateBaudRate(uint32_t rate);

// wled_server.cpp
bool isIp(String str);
void createEditHandler(bool enable);
bool captivePortal(AsyncWebServerRequest *request);
void initServer();
void serveIndexOrWelcome(AsyncWebServerRequest *request);
void serveIndex(AsyncWebServerRequest *request);
String msgProcessor(const String &var);
void serveMessage(AsyncWebServerRequest *request, uint16_t code, const String &headl, const String &subl = "", byte optionT = 255);
String dmxProcessor(const String &var);
void serveSettings(AsyncWebServerRequest *request, bool post = false);
void serveSettingsJS(AsyncWebServerRequest *request);

// ws.cpp
void handleWs();
void wsEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len);
void sendDataWs(AsyncWebSocketClient *client = nullptr);

// xml.cpp
void XML_response(AsyncWebServerRequest *request, char *dest = nullptr);
void URL_response(AsyncWebServerRequest *request);
void getSettingsJS(byte subPage, char *dest);

#endif