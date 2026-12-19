#include "RoomHandler.h"

#include "manager/MessageRouter.h"
#include "manager/RoomManager.h"
#include "data/Player.h"
#include "data/Room.h"

void RoomHandler::createCallback()
{
    addCreateRoom();
    addJoinRoom();
    addDelta();
}

void RoomHandler::addCreateRoom()
{
    std::string cmd = "createRoom";
    HandlerCallback callback = [](rapidjson::Value& arg, Player* player) -> bool
    {
        auto& roomManager = RoomManager::getInstance();
        rapidjson::StringBuffer sb;
        rapidjson::Writer<rapidjson::StringBuffer> response(sb);

        auto room = roomManager.createRoom();
        room->addPlayer(player);

        if (arg.HasMember("gameID"))
        {
        }
        else if (arg.HasMember("state"))
        {
        }
        else
        {
            // Empty room
        }
        response.StartObject();
        response.Key("cmd");
        response.String("room");
        response.Key("arg");
        response.StartObject();
        response.Key("roomID");
        response.String(room->roomID.c_str());
        response.EndObject();
        response.EndObject();
        // auto returnMessage = std::format(R"({"cmd":"room","arg":{"roomID":"{}"}})", room->roomID);
        player->ws->send(sb.GetString());
        return true;
    };

    MessageRouter::getInstance().addHandlerCallback(cmd, callback);
}

void RoomHandler::addJoinRoom()
{
    std::string cmd = "joinRoom";
    HandlerCallback callback = [](rapidjson::Value& arg, Player* player) -> bool {
        auto& roomManager = RoomManager::getInstance();
        rapidjson::StringBuffer sb;
        rapidjson::Writer<rapidjson::StringBuffer> response(sb);

        if (arg.HasMember("roomID") && arg["roomID"].IsString())
        {
            roomManager.joinRoom(arg["roomID"].GetString(), player);
        }

        return true;

    };

    MessageRouter::getInstance().addHandlerCallback(cmd, callback);
}

void RoomHandler::addDelta()
{
    std::string cmd          = "delta";
    HandlerCallback callback = [](rapidjson::Value& arg, Player* player) -> bool {
        
        player->broadcastToRoom("delta");
        return false;
    };

    MessageRouter::getInstance().addHandlerCallback(cmd, callback);
}
