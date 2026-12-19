#pragma once
#include "header.h"
#include "Player.h"

class Room
{
public:
    Room(std::string roomID) : roomID(roomID) {}

    void initStateFromJsonString(std::string jsonState);
    void initStateFromDocument(rapidjson::Document& documentState);

    void addPlayer(Player* player);
    void removePlayer(Player* player);

    void handleDelta();

    void broadcast(std::string message, Player* except);

public:
    std::string roomID;
    rapidjson::Document stateDocument;
    std::set<Player*> playerSet;
    
};
