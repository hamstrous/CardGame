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

    void saveRoomsToFiles();
    void loadFilesToRooms();

public:
    bool createRoom(rapidjson::Value& doc);

    Room* createRandomRoom();
    void joinRoom(std::string roomID, Player* player);
    void leaveRoom(Player* player);
    void broadcastToRoom(std::string roomID, std::string message, Player* except = nullptr);

    void addLocalPlayer(std::string roomID, std::string name);
    void removeLocalPlayer(std::string roomID, std::string name);
    void renameLocalPlayer(std::string roomID, std::string newName, std::string oldName);

    Room* getRoom(std::string roomID);

public:
    const std::filesystem::path dir = "data/rooms";

private:
    std::map<std::string, std::unique_ptr<Room>> _roomMap;
};
