#include "webserver.h"
#define VERSION 1
int cacheInvalidate = 0;

bool isIp(String str)
{
  for (size_t i = 0; i < str.length(); i++)
  {
    int c = str.charAt(i);
    if (c != '.' && (c < '0' || c > '9'))
    {
      return false;
    }
  }
  return true;
}

bool captivePortal(AsyncWebServerRequest *request)
{
  if (ON_STA_FILTER(request))
    return false; // only serve captive in AP mode
  String hostH;
  if (!request->hasHeader(F("Host")))
    return false;
  hostH = request->getHeader(F("Host"))->value();

  if (!isIp(hostH) && hostH.indexOf(F("wled.me")) < 0 && hostH.indexOf(cmDNS) < 0)
  {
    AsyncWebServerResponse *response = request->beginResponse(302);
    response->addHeader(F("Location"), F("http://4.3.2.1"));
    request->send(response);
    return true;
  }
  return false;
}

static String getContentType(AsyncWebServerRequest *request, String filename)
{
  if (request->hasArg("download"))
    return "application/octet-stream";
  else if (filename.endsWith(".htm"))
    return "text/html";
  else if (filename.endsWith(".html"))
    return "text/html";
  else if (filename.endsWith(".css"))
    return "text/css";
  else if (filename.endsWith(".js"))
    return "application/javascript";
  else if (filename.endsWith(".json"))
    return "application/json";
  else if (filename.endsWith(".png"))
    return "image/png";
  else if (filename.endsWith(".gif"))
    return "image/gif";
  else if (filename.endsWith(".jpg"))
    return "image/jpeg";
  else if (filename.endsWith(".ico"))
    return "image/x-icon";
  //  else if(filename.endsWith(".xml")) return "text/xml";
  //  else if(filename.endsWith(".pdf")) return "application/x-pdf";
  //  else if(filename.endsWith(".zip")) return "application/x-zip";
  //  else if(filename.endsWith(".gz")) return "application/x-gzip";
  return "text/plain";
}

bool handleFileRead(AsyncWebServerRequest *request, String path)
{
  if (path.endsWith("/"))
    path += "index.htm";
  if (path.indexOf("sec") > -1)
    return false;
  String contentType = getContentType(request, path);
  /*String pathWithGz = path + ".gz";
  if(WLED_FS.exists(pathWithGz)){
    request->send(WLED_FS, pathWithGz, contentType);
    return true;
  }*/
  if (WLED_FS.exists(path))
  {
    request->send(WLED_FS, path, contentType);
    return true;
  }
  return false;
}

void serveIndex(AsyncWebServerRequest *request)
{
  if (handleFileRead(request, F("/index.htm")))
    return;

  if (handleIfNoneMatchCacheHeader(request))
    return;

  AsyncWebServerResponse *response;
  response = request->beginResponse_P(200, "text/html", INDEX, INDEX_length);

  response->addHeader(FPSTR(s_content_enc), "gzip");
  setStaticContentCacheHeaders(response);
  request->send(response);
}

#define JSON_PATH_FXDATA 6

void registerRoute(String url, const uint8_t *data, size_t length, const String &mimetype)
{
  server.on(url, HTTP_GET, [mimetype, data, length](AsyncWebServerRequest *request)
            {
    if (handleIfNoneMatchCacheHeader(request)) return;
    AsyncWebServerResponse *response = request->beginResponse_P(200, mimetype, data, length);
    response->addHeader(FPSTR(s_content_enc),"gzip");
    setStaticContentCacheHeaders(response);
    request->send(response); });
}

void initServer()
{
  // CORS compatiblity
  DefaultHeaders::Instance().addHeader(F("Access-Control-Allow-Origin"), "*");
  DefaultHeaders::Instance().addHeader(F("Access-Control-Allow-Methods"), "*");
  DefaultHeaders::Instance().addHeader(F("Access-Control-Allow-Headers"), "*");

  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request)
            {
    if (captivePortal(request)) return;
    serveIndex(request); });
  registerRoutes();
  // server.on(SET_F("/bootstrap-icons-BOrJxb.woff"), HTTP_GET, [](AsyncWebServerRequest *request)
  //           {
  //   if (handleIfNoneMatchCacheHeader(request)) return;
  //   AsyncWebServerResponse *response = request->beginResponse_P(200, "font/woff", BOOTSTRAP_ICONS_BORJXB, BOOTSTRAP_ICONS_BORJXB_length);
  //   response->addHeader(FPSTR(s_content_enc),"gzip");
  //   setStaticContentCacheHeaders(response);
  //   request->send(response); });

  // server.on(SET_F("/bootstrap-icons-BtvjY1.woff2"), HTTP_GET, [](AsyncWebServerRequest *request)
  //           {
  //   if (handleIfNoneMatchCacheHeader(request)) return;
  //   AsyncWebServerResponse *response = request->beginResponse_P(200, "font/woff2", BOOTSTRAP_ICONS_BTVJY1, BOOTSTRAP_ICONS_BTVJY1_length);
  //   response->addHeader(FPSTR(s_content_enc),"gzip");
  //   setStaticContentCacheHeaders(response);
  //   request->send(response); });

  // server.on(SET_F("/index-BBx0LM.css"), HTTP_GET, [](AsyncWebServerRequest *request)
  //           {
  //   if (handleIfNoneMatchCacheHeader(request)) return;
  //   AsyncWebServerResponse *response = request->beginResponse_P(200, "text/css", INDEX_BBX0LM, INDEX_BBX0LM_length);
  //   response->addHeader(FPSTR(s_content_enc),"gzip");
  //   setStaticContentCacheHeaders(response);
  //   request->send(response); });

  // server.on(SET_F("/index-D-50i8.js"), HTTP_GET, [](AsyncWebServerRequest *request)
  //           {
  //   if (handleIfNoneMatchCacheHeader(request)) return;
  //   AsyncWebServerResponse *response = request->beginResponse_P(200, "application/javascript", INDEX_D_50I8, INDEX_D_50I8_length);
  //   response->addHeader(FPSTR(s_content_enc),"gzip");
  //   setStaticContentCacheHeaders(response);
  //   request->send(response); });

  // server.on(SET_F("/vite.svg"), HTTP_GET, [](AsyncWebServerRequest *request)
  //           {
  //   if (handleIfNoneMatchCacheHeader(request)) return;
  //   AsyncWebServerResponse *response = request->beginResponse_P(200, "text/svg", VITE, VITE_length);
  //   response->addHeader(FPSTR(s_content_enc),"gzip");
  //   setStaticContentCacheHeaders(response);
  //   request->send(response); });

  server.on(SET_F("/json"), HTTP_GET, [](AsyncWebServerRequest *request)
            {
              // serveJson(request);
            });
#define JSON_BUFFER_SIZE 10240
  AsyncCallbackJsonWebHandler *handler = new AsyncCallbackJsonWebHandler(F("/json"), [](AsyncWebServerRequest *request)
                                                                         {
    if (!requestJSONBufferLock(14)) {
      request->send(503);
      return;
    }

    DeserializationError error = deserializeJson(doc, (uint8_t*)(request->_tempObject), request->contentLength());
    JsonObject root = doc.as<JsonObject>();
    if (error || root.isNull()) {
      releaseJSONBufferLock();
      request->send(400, "application/json", F("{\"error\":9}")); // ERR_JSON
      return;
    }
    const bool hasMode = root.containsKey("gamemode");
    const bool hasSegments = root.containsKey("enabledSegments");
    const unsigned int segments = root["enabledSegments"] | enabledSegments;
    const bool hasLevels = root.containsKey("levels");
    const bool hasBierMinRoll = root.containsKey("bierMinRoll");
    const bool hasCrashRoundUp = root.containsKey("crashRoundUp");
    const bool hasCrashSixChance = root.containsKey("crashSixChance");
    const bool hasStackStartInterval = root.containsKey("stackStartInterval");
    const bool hasStackSpeedIncrease = root.containsKey("stackSpeedIncrease");
    const bool hasBakOffTime = root.containsKey("bakOffTime");
    const unsigned int mode = root["gamemode"] | gamemode;
    const unsigned int target = root["levels"] | levels;
    const unsigned int requestedBierMinRoll = root["bierMinRoll"] | bierMinRoll;
    const bool requestedCrashRoundUp = root["crashRoundUp"] | crashRoundUp;
    const unsigned int requestedCrashSixChance = root["crashSixChance"] | crashSixChance;
    const unsigned int requestedStackStartInterval = root["stackStartInterval"] | stackStartInterval;
    const unsigned int requestedStackSpeedIncrease = root["stackSpeedIncrease"] | stackSpeedIncrease;
    const unsigned int requestedBakOffTime = root["bakOffTime"] | bakOffTime;
    if ((hasMode && (!root["gamemode"].is<unsigned int>() || mode > bakOffMode)) ||
        (hasSegments && (!root["enabledSegments"].is<unsigned int>() || !segments || segments > allSegments)) ||
        (hasLevels && (!root["levels"].is<unsigned int>() || target < 1 || target > PIXELSPERSEGMENT)) ||
        (hasBierMinRoll && (!root["bierMinRoll"].is<unsigned int>() ||
                            requestedBierMinRoll < 1 || requestedBierMinRoll > NUMSEGMENTS)) ||
        (hasCrashRoundUp && !root["crashRoundUp"].is<bool>()) ||
        (hasCrashSixChance && (!root["crashSixChance"].is<unsigned int>() ||
                               requestedCrashSixChance > 100)) ||
        (hasStackStartInterval && (!root["stackStartInterval"].is<unsigned int>() ||
                                   requestedStackStartInterval < 100 ||
                                   requestedStackStartInterval > 1000)) ||
        (hasStackSpeedIncrease && (!root["stackSpeedIncrease"].is<unsigned int>() ||
                                   requestedStackSpeedIncrease < 5 ||
                                   requestedStackSpeedIncrease > 100)) ||
        (hasBakOffTime && (!root["bakOffTime"].is<unsigned int>() ||
                           requestedBakOffTime < minBakOffTime ||
                           requestedBakOffTime > maxBakOffTime))) {
      releaseJSONBufferLock();
      request->send(400, "application/json", F("{\"error\":\"Invalid game settings\"}"));
      return;
    }

    if(root["primary"]){
      primaryR = root["primary"]["r"];
      primaryG = root["primary"]["g"];
      primaryB = root["primary"]["b"];

      prefs.putUInt("primaryR", primaryR);
      prefs.putUInt("primaryG", primaryG);
      prefs.putUInt("primaryB", primaryB);
    }

    if(root["secondary"]){
      secondaryR = root["secondary"]["r"];
      secondaryG = root["secondary"]["g"];
      secondaryB = root["secondary"]["b"];

      prefs.putUInt("secondaryR", secondaryR);
      prefs.putUInt("secondaryG", secondaryG);
      prefs.putUInt("secondaryB", secondaryB);
    }
    if(root["bri"]){
      bri = root["bri"];

      prefs.putUInt("bri", bri);
    }

    const bool segmentsChanged = segments != enabledSegments;
    if (segmentsChanged) {
      enabledSegments = segments;
      prefs.putUInt("enabledSegments", enabledSegments);
    }
    const bool levelsChanged = target != levels;
    if (levelsChanged) {
      levels = target;
      prefs.putUInt("levels", levels);
    }
    const bool bierMinRollChanged = requestedBierMinRoll != bierMinRoll;
    if (bierMinRollChanged) {
      bierMinRoll = requestedBierMinRoll;
      prefs.putUInt("bierMinRoll", bierMinRoll);
    }
    const bool crashRoundUpChanged = requestedCrashRoundUp != crashRoundUp;
    if (crashRoundUpChanged) {
      crashRoundUp = requestedCrashRoundUp;
      prefs.putUInt("crashRoundUp", crashRoundUp ? 1 : 0);
    }
    const bool crashSixChanceChanged = requestedCrashSixChance != crashSixChance;
    if (crashSixChanceChanged) {
      crashSixChance = requestedCrashSixChance;
      prefs.putUInt("crashSixChance", crashSixChance);
    }
    const bool stackStartIntervalChanged = requestedStackStartInterval != stackStartInterval;
    if (stackStartIntervalChanged) {
      stackStartInterval = requestedStackStartInterval;
      prefs.putUInt("stackStartInterval", stackStartInterval);
    }
    const bool stackSpeedIncreaseChanged = requestedStackSpeedIncrease != stackSpeedIncrease;
    if (stackSpeedIncreaseChanged) {
      stackSpeedIncrease = requestedStackSpeedIncrease;
      prefs.putUInt("stackSpeedIncrease", stackSpeedIncrease);
    }
    const bool bakOffTimeChanged = requestedBakOffTime != bakOffTime;
    if (bakOffTimeChanged) {
      bakOffTime = requestedBakOffTime;
      prefs.putUInt("bakOffTime", bakOffTime);
    }
    if (mode != gamemode) {
      gamemode = mode;
      prefs.putUInt("gamemode", gamemode);
    }
    if (hasMode || (levelsChanged && mode == levelMode) ||
        (segmentsChanged && (mode == 0 || mode == levelMode)) ||
        (bierMinRollChanged && mode == 1) ||
        ((crashRoundUpChanged || crashSixChanceChanged) && mode == crashMode) ||
        ((stackStartIntervalChanged || stackSpeedIncreaseChanged) && mode == stackMode) ||
        (bakOffTimeChanged && mode == bakOffMode))
      gameRestartRequested = true;
    releaseJSONBufferLock();
    request->send(200, "application/json", F("{\"success\":true}")); }, JSON_BUFFER_SIZE);
  server.addHandler(handler);
  server.addHandler(&ws);

  server.on(SET_F("/test"), HTTP_GET, [](AsyncWebServerRequest *request)
            {
    test = 1;
    AsyncWebServerResponse *response = request->beginResponse(200);
    request->send(response); });

  server.begin();

  server.onNotFound([](AsyncWebServerRequest *request)
                    {
    DEBUG_PRINTLN("Not-Found HTTP call:");
    DEBUG_PRINTLN("URI: " + request->url());
    if (captivePortal(request)) return;

    //make API CORS compatible
    if (request->method() == HTTP_OPTIONS)
    {
      AsyncWebServerResponse *response = request->beginResponse(200);
      response->addHeader(F("Access-Control-Max-Age"), F("7200"));
      request->send(response);
      return;
    }

    // if(handleSet(request, request->url())) return;
    if(handleFileRead(request, request->url())) return;
    // AsyncWebServerResponse *response = request->beginResponse_P(404, "text/html", PAGE_404, PAGE_404_length);
    // response->addHeader(FPSTR(s_content_enc),"gzip");
    // setStaticContentCacheHeaders(response);
    // request->send(response);
    AsyncWebServerResponse *response = request->beginResponse(200);
    request->send(response); });
}

bool handleIfNoneMatchCacheHeader(AsyncWebServerRequest *request)
{
  AsyncWebHeader *header = request->getHeader("If-None-Match");
  if (header && header->value() == String(VERSION))
  {
    request->send(304);
    return true;
  }
  return false;
}

void setStaticContentCacheHeaders(AsyncWebServerResponse *response)
{
  char tmp[12];
// https://medium.com/@codebyamir/a-web-developers-guide-to-browser-caching-cc41f3b73e7c
#ifndef WLED_DEBUG
  // this header name is misleading, "no-cache" will not disable cache,
  // it just revalidates on every load using the "If-None-Match" header with the last ETag value
  response->addHeader(F("Cache-Control"), "no-cache");
#else
  response->addHeader(F("Cache-Control"), "no-store,max-age=0"); // prevent caching if debug build
#endif
  sprintf_P(tmp, PSTR("%8d-%02x"), VERSION, cacheInvalidate);
  response->addHeader(F("ETag"), tmp);
}