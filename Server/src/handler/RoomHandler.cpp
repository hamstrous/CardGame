#include "RoomHandler.h"

#include "manager/MessageRouter.h"
#include "manager/RoomManager.h"
#include "manager/PlayerManager.h"
#include "data/Player.h"
#include "data/Room.h"

using namespace std;
using namespace rapidjson;
using namespace ix;

void RoomHandler::addAllHandlerCallback()
{
    MessageRouter::getInstance().addHandlerCallback("createRoom", bind(&RoomHandler::createRoomCommand, this, std::placeholders::_1, std::placeholders::_2));
    MessageRouter::getInstance().addHandlerCallback("joinRoom", bind(&RoomHandler::joinRoomCommand, this, std::placeholders::_1, std::placeholders::_2));
    MessageRouter::getInstance().addHandlerCallback("delta", bind(&RoomHandler::deltaCommand, this, std::placeholders::_1, std::placeholders::_2));
}

bool RoomHandler::createRoomCommand(Value& arg, Player* player)
{
    buffer.Clear();
    response.Reset(buffer);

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
    player->ws->send(buffer.GetString());
    return true;
}

bool RoomHandler::joinRoomCommand(Value& arg, Player* player)
{
    auto& roomManager = RoomManager::getInstance();
    rapidjson::StringBuffer sb;
    rapidjson::Writer<rapidjson::StringBuffer> response(sb);

    if (arg.HasMember("roomID") && arg["roomID"].IsString())
    {
        roomManager.joinRoom(arg["roomID"].GetString(), player);
    }

    return true;

}

bool RoomHandler::deltaCommand(Value& arg, Player* player)
{
    player->broadcastToRoom("delta");
    return true;
}
