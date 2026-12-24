#pragma once

#include "header.h"
#include "handler/Handler.h"

class MessageRouter
{
public:
    // Singleton

    static MessageRouter& getInstance();

    void routeMessage(ix::WebSocket* ws, const ix::WebSocketMessagePtr& msg);

    void routeMessageWithCallback(ix::WebSocket* ws, const ix::WebSocketMessagePtr& msg);

    void addHandlerCallback(std::string cmd, HandlerCallback callback);

private:
    std::map<std::string, HandlerCallback> _handlerCallbackMap;

};
