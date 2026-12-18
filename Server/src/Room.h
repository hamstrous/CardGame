#pragma once
#include "header.h"
#include "Player.h"

class Room
{
public:
    std::string roomID;
    rapidjson::Document stateDocument;
    std::vector<std::weak_ptr<Player>> playerList;
    
};
