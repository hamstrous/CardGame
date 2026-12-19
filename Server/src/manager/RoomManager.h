#pragma once
#include "header.h"
#include "data/Room.h"

class RoomManager
{
public:
    // Singleton
    static RoomManager& getInstance();

public:
    Room* createRoom();
    void joinRoom(std::string roomID, Player* player);
    void leaveRoom(Player* player);
    void broadcastToRoom(std::string roomID, std::string message, Player* except = nullptr);

private:
    std::unordered_map<std::string, std::unique_ptr<Room>> _roomMap;
};
