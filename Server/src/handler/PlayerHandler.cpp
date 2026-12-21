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
    cleanResponse();

    string newName;

    if (args.HasMember("newName") && args["newName"].IsString())
    {
        newName = args["newName"].GetString();
    }

    if (args.HasMember("oldName") && args["oldName"].IsString())
    {
        string oldName = args["oldName"].GetString();
        player->changeName(newName, oldName);
    }
    else
    {
        player->changeName(newName);
    }

    return true;
}

bool PlayerHandler::playerColorCommand(rapidjson::Value& args, Player* player)
{
    return false;
}

bool PlayerHandler::addLocalPlayerCommand(rapidjson::Value& args, Player* player)
{
    cleanResponse();

    string name;

    if (args.HasMember("player") && args["player"].IsString())
    {
        name = args["player"].GetString();
    }

    player->addLocalPlayer(name);

    return true;
}

bool PlayerHandler::removeLocalPlayerCommand(rapidjson::Value& args, Player* player)
{
    cleanResponse();

    string name;

    if (args.HasMember("player") && args["player"].IsString())
    {
        name = args["player"].GetString();
    }

    player->removeLocalPlayer(name);

    return true;
}
