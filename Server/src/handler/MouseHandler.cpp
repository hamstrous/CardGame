#include "MouseHandler.h"

#include "manager/MessageRouter.h"
#include "manager/RoomManager.h"
#include "manager/PlayerManager.h"
#include "data/Player.h"
#include "data/Room.h"

using namespace std;
using namespace rapidjson;
using namespace ix;

void MouseHandler::addAllHandlerCallback()
{
    addCommand("mouse", this, &MouseHandler::mouseCommand);
}

bool MouseHandler::mouseCommand(Value& args, Player* player)
{
    // Broadcast
    cleanResponse();

    Document doc;
    Value returnArgs(kObjectType);
    returnArgs.AddMember("player", Value().SetString(player->name.c_str(), doc.GetAllocator()), doc.GetAllocator());
    returnArgs.AddMember("mouseState", args, doc.GetAllocator());

    doc.SetObject();
    doc.AddMember("cmd", "mouse", doc.GetAllocator());
    doc.AddMember("args", returnArgs, doc.GetAllocator());

    doc.Accept(response);

    player->broadcastToRoom(buffer.GetString());

    return true;
}
