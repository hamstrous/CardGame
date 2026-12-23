#pragma once
#include "header.h"
#include "data/Room.h"

class RoomManager
{
public:
    RoomManager();
    ~RoomManager();
    // Singleton
    static RoomManager& getInstance();

public:
    Room* createRoom();
    void joinRoom(std::string roomID, Player* player);
    void leaveRoom(Player* player);
    void broadcastToRoom(std::string roomID, std::string message, Player* except = nullptr);

    void addLocalPlayer(std::string roomID, std::string name);
    void removeLocalPlayer(std::string roomID, std::string name);
    void renameLocalPlayer(std::string roomID, std::string newName, std::string oldName);

    Room* getRoom(std::string roomID);

private:
    std::map<std::string, std::unique_ptr<Room>> _roomMap;
};
