#pragma once

#include "pch.h"

// No fallback when

class PlayerManager
{

public:
    PlayerManager();
    ~PlayerManager();
    static PlayerManager* getInstance();

    std::string getCurrentPlayer() { return _currentPlayer; };

private:
    static PlayerManager* _instance;

    std::string _currentPlayer;
    std::vector<std::string>_activePlayers;
    std::vector<std::string>_localPlayers;
};
