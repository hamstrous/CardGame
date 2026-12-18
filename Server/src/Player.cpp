#include "MessageRouter.h"
#include "Player.h"

#include "RoomManager.h"

void Player::send(std::string message)
{
    ws->send(message);
}

void Player::broadcastToRoom(std::string message)
{
    RoomManager::getInstance().broadcastToRoom(roomID, message, this);
}
