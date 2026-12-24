#pragma once

#include "header.h"

class Player;
class PlayerManager;
class Room;
class RoomManager;
class MessageRouter;
class GameManager;
class Game;

using HandlerCallback = std::function<bool(rapidjson::Value& args, Player* player)>;

class Handler
{
public:
    Handler();

    virtual void addAllHandlerCallback() = 0;

    template <typename Object, typename Method>
    void addCommand(const std::string& name, Object object, Method method)
    {
        MessageRouter::getInstance().addHandlerCallback(
            name, bind(method, object, std::placeholders::_1, std::placeholders::_2));
    }

    void cleanResponse()
    {
        buffer.Clear();
        response.Reset(buffer);
    }

protected:
    rapidjson::StringBuffer buffer;
    rapidjson::Writer<rapidjson::StringBuffer> response;

    RoomManager& roomManager;
    PlayerManager& playerManager;
    MessageRouter& messageRouter;
    GameManager& gameManager;
};
