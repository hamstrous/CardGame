#include "Player.h"

#include "manager/MessageRouter.h"
#include "manager/RoomManager.h"

void Player::send(std::string message)
{
    ws->send(message);
}

void Player::broadcastToRoom(std::string message)
{
    RoomManager::getInstance().broadcastToRoom(roomID, message, this);
}

void Player::leaveRoom()
{
    
}
