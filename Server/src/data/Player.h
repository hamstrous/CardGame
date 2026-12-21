#pragma once

#include "header.h"

class Room;

class Player
{
public:
    Player(ix::WebSocket* ws);

    void send(std::string message);

    void addLocalPlayer(std::string name);
    void removeLocalPlayer(std::string name);

    void rename(std::string newName, std::string oldName = "");

    void broadcastToRoom(std::string message);

    void leaveRoom();

public:
    std::string sessionID;

    std::string name;

    Room* room;

    ix::WebSocket* ws;

};
