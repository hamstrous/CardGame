#pragma once
#include "header.h"
#include "data/Game.h"

class GameManager
{
public:
    GameManager();
    ~GameManager();

    // Singleton
    static GameManager& getInstance();

    Game* getGame(std::string gameID);

    bool createGame(rapidjson::Value& doc);
    bool updateGame(rapidjson::Value& doc);
    bool deleteGame(std::string gameID);
    rapidjson::Document getAllGames();

public:

private:
    std::map<std::string, std::unique_ptr<Game>> _gameMap;
};
