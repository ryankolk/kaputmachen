#include "main.h"

#define WS_LIVE_INTERVAL 40

#define WS_SEND_WS_INTERVAL 500
unsigned long wsLastLiveTime = 0;
unsigned long wsLastEventTime = 0;
uint16_t wsLiveClientId = 0;

void wsEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len)
{
  if (type == WS_EVT_CONNECT)
  {
    // client connected
    DEBUG_PRINTLN(F("WS client connected."));
    sendDataWs(client);
  }
  else if (type == WS_EVT_DISCONNECT)
  {
    // client disconnected
    if (client->id() == wsLiveClientId)
      wsLiveClientId = 0;
    DEBUG_PRINTLN(F("WS client disconnected."));
  }
  else if (type == WS_EVT_DATA)
  {
    // data packet
    AwsFrameInfo *info = (AwsFrameInfo *)arg;
    if (info->final && info->index == 0 && info->len == len)
    {
      // the whole message is in a single frame and we got all of its data (max. 1450 bytes)
      if (info->opcode == WS_TEXT)
      {
        if (len > 0 && len < 10 && data[0] == 'p')
        {
          // application layer ping/pong heartbeat.
          // client-side socket layer ping packets are unanswered (investigate)
          client->text(F("pong"));
          return;
        }

        bool verboseResponse = false;
        if (!requestJSONBufferLock(11))
          return;

        DeserializationError error = deserializeJson(doc, data, len);
        JsonObject root = doc.as<JsonObject>();
        if (error || root.isNull())
        {
          releaseJSONBufferLock();
          return;
        }
        if (root["v"] && root.size() == 1)
        {
          // if the received value is just "{"v":true}", send only to this client
          verboseResponse = true;
        }
        else if (root.containsKey("lv"))
        {
          wsLiveClientId = root["lv"] ? client->id() : 0;
        }
        else
        {
          // verboseResponse = deserializeState(root);
        }
        releaseJSONBufferLock(); // will clean fileDoc

        if (!interfaceUpdateCallMode)
        { // individual client response only needed if no WS broadcast soon
          if (verboseResponse)
          {
            // sendDataWs(client);
            client->text(F("{\"success\":true}"));
          }
          else
          {
            // we have to send something back otherwise WS connection closes
            client->text(F("{\"success\":true}"));
          }
          // force broadcast in 500ms after updating client
          // lastInterfaceUpdate = millis() - (INTERFACE_UPDATE_COOLDOWN -500); // ESP8266 does not like this
        }
      }
    }
    else
    {
      // message is comprised of multiple frames or the frame is split into multiple packets
      // if(info->index == 0){
      // if (!wsFrameBuffer && len < 4096) wsFrameBuffer = new uint8_t[4096];
      //}

      // if (wsFrameBuffer && len < 4096 && info->index + info->)
      //{

      //}

      if ((info->index + len) == info->len)
      {
        if (info->final)
        {
          if (info->message_opcode == WS_TEXT)
          {
            client->text(F("{\"error\":9}")); // ERR_JSON we do not handle split packets right now
          }
        }
      }
      DEBUG_PRINTLN(F("WS multipart message."));
    }
  }
  else if (type == WS_EVT_ERROR)
  {
    // error was received from the other end
    DEBUG_PRINTLN(F("WS error."));
  }
  else if (type == WS_EVT_PONG)
  {
    // pong message was received (in response to a ping request maybe)
    DEBUG_PRINTLN(F("WS pong."));
  }
}

void sendDataWs(AsyncWebSocketClient *client)
{
  if (!ws.count() || !requestJSONBufferLock(12))
    return;

  serializeState(doc.createNestedObject("state"));
  AsyncWebSocketBuffer buffer(measureJson(doc));
  if (buffer)
    serializeJson(doc, buffer.data(), buffer.size());
  releaseJSONBufferLock();

  if (!buffer)
    return;
  if (client)
    client->text(std::move(buffer));
  else
    ws.textAll(std::move(buffer));
}

bool sendLiveLedsWs(uint32_t wsClient)
{
  AsyncWebSocketClient *wsc = ws.client(wsClient);
  if (!wsc || wsc->queueLength() > 0)
    return false; // only send if queue free

  constexpr size_t count = PIXELSPERSEGMENT * NUMSEGMENTS;
  AsyncWebSocketBuffer buffer(2 + count * 3);
  if (!buffer)
    return false;

  buffer.data()[0] = 'L';
  buffer.data()[1] = 1;
  const CRGB *leds = FastLED.leds();
  for (size_t i = 0; i < count; ++i)
  {
    buffer.data()[2 + 3 * i] = leds[i].r;
    buffer.data()[3 + 3 * i] = leds[i].g;
    buffer.data()[4 + 3 * i] = leds[i].b;
  }
  wsc->binary(std::move(buffer));
  return true;
}

void handleWs()
{
  if (millis() - wsLastLiveTime > WS_LIVE_INTERVAL)
  {
#ifdef ESP8266
    ws.cleanupClients(3);
#else
    ws.cleanupClients();
#endif
    bool success = true;
    if (wsLiveClientId)
      success = sendLiveLedsWs(wsLiveClientId);
    wsLastLiveTime = millis();
    if (!success)
      wsLastLiveTime -= 20; // try again in 20ms if failed due to non-empty WS queue
  }

  if (millis() - wsLastEventTime > WS_SEND_WS_INTERVAL)
  {
#ifdef ESP8266
    ws.cleanupClients(3);
#else
    ws.cleanupClients();
#endif
    if (wsLiveClientId)
      sendDataWs();
    wsLastEventTime = millis();
  }
}
