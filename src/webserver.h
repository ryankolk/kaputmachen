#ifndef KAPUT_WEBSERVER_H
#define KAPUT_WEBSERVER_H
#define SET_F(x) (const char *)F(x)
#define WLED_FS LittleFS
#include "main.h"
#include "html/interface.h"
static const char s_content_enc[] PROGMEM = "Content-Encoding";
void initServer();
void registerRoute(String url, uint8_t *data, size_t length, const String &mimetype);
bool handleIfNoneMatchCacheHeader(AsyncWebServerRequest *request);
void setStaticContentCacheHeaders(AsyncWebServerResponse *response);

#endif // KAPUT_WEBSERVER_H
