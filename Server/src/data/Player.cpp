#include "Player.h"

#include "Room.h"

#include "manager/MessageRouter.h"
#include "manager/RoomManager.h"

using namespace std;
using namespace rapidjson;

Player::Player(ix::WebSocket* ws) : ws(ws) {}

void Player::send(string message)
{
    ws->send(message);
}

void Player::addLocalPlayer(string name)
{
    room->addLocalPlayer(name);
}

void Player::removeLocalPlayer(string name)
{
    room->removeLocalPlayer(name);
}

void Player::rename(string newName, string oldName)
{
    if (oldName == "")
    {
        // Changing the active player name
        name = newName;
    }
    else if (oldName == name)
    {
        // Swaping active player with an unactive player
        name = newName;

        // Active player old name is inactive player new name
        room->renameLocalPlayer(oldName, newName);
    }
    else
    {
        // Just renaming inactive player
        room->renameLocalPlayer(oldName, newName);
    }
}

void Player::broadcastToRoom(string message)
{
    // Do not send back to itself
    room->broadcast(message, this);
}

void Player::getStateFromRoom()
{
    room->sendPlayerState(this);
}

void Player::applyPlayerDeltaToRoom(Value& delta)
{
    room->applyDelta(delta);
}

void Player::leaveRoom()
{
    room->removePlayer(this);
    room = nullptr;
}
