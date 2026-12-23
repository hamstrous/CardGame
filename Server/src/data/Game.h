#pragma once
#include "header.h"

class Game
{
public:
    Game() = default;
    Game(const rapidjson::Value& gameJson);

    void initState(rapidjson::Value& state);
    void update(rapidjson::Value& gameJson);

    rapidjson::Value getValue(rapidjson::Value::AllocatorType& alloc);

public:

    std::string gameID;
    rapidjson::Document stateDocument;

    std::string name;
    std::string xmlDescription;
    
};
