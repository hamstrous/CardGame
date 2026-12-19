#pragma once

#include "header.h"

class Player;
class Room;

using HandlerCallback = std::function<bool(rapidjson::Value& arg, Player* player)>;

class Handler
{
public:
    Handler() = delete;

    static void createCallback() {};

    static void addAllHandlerCallback();

protected:

};
