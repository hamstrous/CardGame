#include "RoomManager.h"

using namespace std;

RoomManager::RoomManager()
{
    // Load room data from file
}

RoomManager::~RoomManager() {}

RoomManager& RoomManager::getInstance()
{
    static RoomManager roomManager;
    return roomManager;
}

Room* RoomManager::createRoom()
{
    std::mt19937_64 gen{std::random_device{}()};
    std::uniform_int_distribution<short> dist{'a', 'z'};

    const int length = 4;

    std::string roomID(length, '\0');
    for (auto& c : roomID)
    {
        c = dist(gen);
    }

    std::cout << "New room created: " << roomID << std::endl;

    _roomMap[roomID] = make_unique<Room>(roomID);
    return _roomMap[roomID].get();
}

void RoomManager::joinRoom(std::string roomID, Player* player)
{
    _roomMap[roomID]->addPlayer(player);
}

void RoomManager::leaveRoom(Player* player)
{
    if (player->room)
        player->room->removePlayer(player);
}

void RoomManager::broadcastToRoom(std::string roomID, std::string message, Player* except)
{
    _roomMap[roomID]->broadcast(message, except);
}

Room* RoomManager::getRoom(std::string roomID)
{
    if (_roomMap.contains(roomID))
    {
        return _roomMap[roomID].get();
    }

    return nullptr;
    
}
