#pragma once

#include "pch.h"

struct Room {
    std::string name;
    std::string id;
    long long index;

};

class RoomManager 
{
public:
    RoomManager();

    static RoomManager* getInstance();
    static void destroyInstance();


    void loadRoomsFromFiles();
    void updateRoom(std::string id, std::string name);

    void roomInfoCallback(rapidjson::Value room);

    std::vector<Room>& getRoomList() { return _roomList; };

private:
    long long _maxAccessIndex = 0;
    static RoomManager* _instance;

    std::vector<Room> _roomList;
};
