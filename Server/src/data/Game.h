#pragma once
#include "header.h"

class Game
{
public:
    Game(rapidjson::Document& gameJson);

    void initState(rapidjson::Document& state);
    void update(rapidjson::Document& gameJson);

public:

    std::string gameID;
    rapidjson::Document stateDocument;

    std::string name;
    std::string xmlDescription;
    
};
