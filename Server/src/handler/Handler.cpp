#include "Handler.h"
#include "RoomHandler.h"

#include "manager/MessageRouter.h"
#include "data/Player.h"
#include "data/Room.h"

void Handler::addAllHandlerCallback()
{
    RoomHandler::createCallback();
}
