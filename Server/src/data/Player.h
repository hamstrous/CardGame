#pragma once

#include "header.h"

class Player
{
public:
    Player(ix::WebSocket* ws) : ws(ws) {};

    void send(std::string message);

    void addLocalPlayer(std::string name);
    void removeLocalPlayer(std::string name);

    void changeName(std::string newName, std::string oldName = "");

    void broadcastToRoom(std::string message);

    void leaveRoom();

public:
    std::string sessionID;

    std::string name;
    std::set<std::string> localNames;
    std::string roomID;

    ix::WebSocket* ws;

};
