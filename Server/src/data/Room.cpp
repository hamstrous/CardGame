#include "Room.h"

void Room::addPlayer(Player* player)
{
    playerSet.emplace(player);
    player->roomID = roomID;
}

void Room::removePlayer(Player* player)
{
    playerSet.erase(player);
    player->roomID = "";
}

void Room::broadcast(std::string message, Player* except)
{
    for (auto player : playerSet)
    {
        if (player != except)
        {
            player->send(message);
        }
    }
}
