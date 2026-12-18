#pragma once
#include "header.h"
#include "Player.h"

class PlayerManager
{
public:
    // Singleton
    static PlayerManager& getInstance();

    Player* createPlayer(ix::WebSocket* ws);

    Player* getPlayer(ix::WebSocket* ws);

private:
    std::unordered_map<ix::WebSocket*, std::unique_ptr<Player>> _playerMap;
};
