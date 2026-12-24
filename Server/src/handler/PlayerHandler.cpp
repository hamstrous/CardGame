#include "PlayerHandler.h"

#include "manager/MessageRouter.h"
#include "manager/RoomManager.h"
#include "manager/PlayerManager.h"
#include "data/Player.h"
#include "data/Room.h"

using namespace std;
using namespace rapidjson;
using namespace ix;

void PlayerHandler::addAllHandlerCallback()
{
    addCommand("rename", this, &PlayerHandler::renameCommand);
    addCommand("playerColor", this, &PlayerHandler::playerColorCommand);
    addCommand("addLocalPlayer", this, &PlayerHandler::addLocalPlayerCommand);
    addCommand("removeLocalPlayer", this, &PlayerHandler::removeLocalPlayerCommand);
}

bool PlayerHandler::renameCommand(Value& args, Player* player)
{
    Room* playerRoom = player->room;
    if (!playerRoom)
        return false;

    cleanResponse();

    string newName;

    if (args.HasMember("newName") && args["newName"].IsString())
    {
        newName = args["newName"].GetString();
    }

    if (args.HasMember("oldName") && args["oldName"].IsString())
    {
        string oldName = args["oldName"].GetString();
        player->rename(newName, oldName);

        // Rename the active player then notify them
        if (player->name == newName)
        {
            player->send(std::format(R"({{"cmd":"rename","args":{{"newName":"{}"}}}})", newName));
        }
    }
    else
    {
        player->rename(newName);
        player->send(std::format(R"({{"cmd":"rename","args":{{"newName":"{}"}}}})", newName));
    }

    // Update players information to all room player
    player->room->broadcastMetaToAll();
    return true;
}

bool PlayerHandler::playerColorCommand(rapidjson::Value& args, Player* player)
{
    return false;
}

bool PlayerHandler::addLocalPlayerCommand(rapidjson::Value& args, Player* player)
{
    Room* playerRoom = player->room;
    if (!playerRoom)
        return false;

    cleanResponse();

    string name;

    if (args.HasMember("player") && args["player"].IsString())
    {
        name = args["player"].GetString();
    }

    player->addLocalPlayer(name);
    player->room->broadcastMetaToAll();
    return true;
}

bool PlayerHandler::removeLocalPlayerCommand(rapidjson::Value& args, Player* player)
{
    Room* playerRoom = player->room;
    if (!playerRoom)
        return false;

    cleanResponse();

    string name;

    if (args.HasMember("player") && args["player"].IsString())
    {
        name = args["player"].GetString();
    }

    player->removeLocalPlayer(name);
    player->room->broadcastMetaToAll();
    return true;
}
