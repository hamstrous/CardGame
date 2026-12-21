#include "Player.h"

#include "manager/MessageRouter.h"
#include "manager/RoomManager.h"

void Player::send(std::string message)
{
    ws->send(message);
}

void Player::addLocalPlayer(std::string name)
{
    if (localNames.contains(name))
    {
        return;
    }

    localNames.emplace(name);
}

void Player::removeLocalPlayer(std::string name)
{
    if (!localNames.contains(name))
    {
        return;
    }

    localNames.erase(name);
}

void Player::changeName(std::string newName, std::string oldName)
{
    if (oldName == "" || name == oldName)
    {
        name = newName;
    }

    if (localNames.contains(newName) || !localNames.contains(oldName))
        return;

    localNames.erase(oldName);
    localNames.emplace(newName);
}

void Player::broadcastToRoom(std::string message)
{
    RoomManager::getInstance().broadcastToRoom(roomID, message, this);
}

void Player::leaveRoom()
{
    
}
