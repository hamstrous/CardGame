#pragma once

#include "header.h"

class Player
{
public:
    Player(ix::WebSocket* ws) : ws(ws) {};

    void send(std::string message);

    void broadcastToRoom(std::string message);

    void leaveRoom();

public:
    int sessionID;

    std::string name;
    std::vector<std::string> localNames;
    std::string roomID;

    ix::WebSocket* ws;

};
