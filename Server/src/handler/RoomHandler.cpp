#include "RoomHandler.h"

#include "manager/MessageRouter.h"
#include "manager/RoomManager.h"
#include "manager/PlayerManager.h"
#include "manager/GameManager.h"
#include "data/Player.h"
#include "data/Room.h"
#include "data/Game.h"

using namespace std;
using namespace rapidjson;
using namespace ix;

void RoomHandler::addAllHandlerCallback()
{
    //MessageRouter::getInstance().addHandlerCallback("createRoom", bind(&RoomHandler::createRoomCommand, this, std::placeholders::_1, std::placeholders::_2));
    addCommand("createRoom", this, &RoomHandler::createRoomCommand);
    addCommand("joinRoom", this, &RoomHandler::joinRoomCommand);
    addCommand("leaveRoom", this, &RoomHandler::leaveRoomCommand);
    addCommand("removeRoom", this, &RoomHandler::removeRoomCommand);
    addCommand("saveRooms", this, &RoomHandler::saveRoomsCommand);
}

bool RoomHandler::createRoomCommand(Value& args, Player* player)
{
    if (player->room != nullptr)
        return false;

    cleanResponse();

    auto room = roomManager.createRandomRoom();
    string roomName; // based on game name
    room->addPlayer(player);

    if (args.HasMember("gameID") && args["gameID"].IsString())
    {
        auto game = gameManager.getGame(args["gameID"].GetString());
        if (game)
        {
            room->stateDocument.CopyFrom(game->stateDocument, room->stateDocument.GetAllocator());
            roomName = room->roomName = game->name;
        }
        
    }
    else if (args.HasMember("widgets"))
    {
        room->stateDocument.CopyFrom(args["widgets"], room->stateDocument.GetAllocator());
    }

    if (args.HasMember("player") && args["player"].IsString())
    {
        player->name = args["player"].GetString();
    }

    response.StartObject();
    response.Key("cmd");
    response.String("room");
    response.Key("args");
    response.StartObject();
    response.Key("roomID");
    response.String(room->roomID.c_str());
    response.Key("name");
    response.String(roomName);
    response.EndObject();
    response.EndObject();
    player->send(buffer.GetString());
    room->sendPlayerState(player);
    return true;
}

bool RoomHandler::joinRoomCommand(Value& args, Player* player)
{
    if (player->room != nullptr)
        return false;

    string roomID;
    string roomName;

    auto& roomManager = RoomManager::getInstance();
    rapidjson::StringBuffer sb;
    rapidjson::Writer<rapidjson::StringBuffer> response(sb);

    if (args.HasMember("roomID") && args["roomID"].IsString())
    {
        roomID = args["roomID"].GetString();
        roomManager.joinRoom(roomID, player);
        if (!roomManager.getRoom(roomID))
            return false;
    }
    else
        return false;

    string playerName;
    string originName;

    if (args.HasMember("player") && args["player"].IsString())
    {
        playerName = args["player"].GetString();
    }
    else
    {
        playerName = "Guest";
    }

    originName = playerName;
    int i      = 0;
    while (player->room->hasPlayerName(playerName))
    {
        playerName = originName + to_string(++i);
    }


    player->name = playerName;
    response.StartObject();
    response.Key("cmd");
    response.String("room");
    response.Key("args");
    response.StartObject();
    response.Key("roomID");
    response.String(player->room->roomID.c_str());
    response.Key("name");
    response.String(player->room->roomName.c_str());
    response.EndObject();
    response.EndObject();
    player->send(buffer.GetString());
    player->room->sendPlayerState(player);
    return true;

}

bool RoomHandler::removeRoomCommand(rapidjson::Value& args, Player* player)
{
    // TODO
    return false;
}

bool RoomHandler::leaveRoomCommand(rapidjson::Value& args, Player* player)
{
    Room* room = player->room;
    if (!room)
        return false;
    player->leaveRoom();
    room->broadcastMetaToAll();
    return true;
}

bool RoomHandler::saveRoomsCommand(rapidjson::Value& args, Player* player)
{
    roomManager.saveRoomsToFiles();
    return true;
}
