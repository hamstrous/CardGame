#pragma once
#include "header.h"
#include "data/Game.h"

class GameManager
{
public:
    GameManager();

    // Singleton
    static GameManager& getInstance();

public:

private:
    std::map<std::string, std::unique_ptr<Game>> _gameMap;
};
