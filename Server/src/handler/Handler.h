#pragma once

#include "header.h"

class Player;
class PlayerManager;
class Room;
class RoomManager;
class MessageRouter;

using HandlerCallback = std::function<bool(rapidjson::Value& arg, Player* player)>;

class Handler
{
public:
    Handler();

    virtual void addAllHandlerCallback() = 0;

protected:
    rapidjson::StringBuffer buffer;
    rapidjson::Writer<rapidjson::StringBuffer> response;

    RoomManager& roomManager;
    PlayerManager& playerManager;
    MessageRouter& messageRouter;
};
