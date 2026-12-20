#include "Handler.h"
#include "RoomHandler.h"

#include "manager/MessageRouter.h"
#include "manager/RoomManager.h"
#include "manager/PlayerManager.h"
#include "data/Player.h"
#include "data/Room.h"

Handler::Handler()
    : roomManager(RoomManager::getInstance())
    , playerManager(PlayerManager::getInstance())
    , messageRouter(MessageRouter::getInstance())
{
    response.Reset(buffer);
}
