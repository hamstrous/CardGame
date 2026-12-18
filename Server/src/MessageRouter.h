#pragma once

#include "header.h"

#include <string>

class MessageRouter
{
public:

    static void routeMessage(ix::WebSocket& ws, const ix::WebSocketMessagePtr& msg);

private:



};
