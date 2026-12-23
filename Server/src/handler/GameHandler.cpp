#include "GameHandler.h"

#include "manager/MessageRouter.h"
#include "manager/RoomManager.h"
#include "manager/PlayerManager.h"
#include "data/Player.h"
#include "data/Room.h"

using namespace std;
using namespace rapidjson;
using namespace ix;

void GameHandler::addAllHandlerCallback()
{
    //MessageRouter::getInstance().addHandlerCallback("createRoom", bind(&RoomHandler::createRoomCommand, this, std::placeholders::_1, std::placeholders::_2));
    addCommand("createRoom", this, &RoomHandler::createRoomCommand);
    addCommand("joinRoom", this, &RoomHandler::joinRoomCommand);
}
