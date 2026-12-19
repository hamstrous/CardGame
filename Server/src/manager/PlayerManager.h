#pragma once
#include "header.h"
#include "data/Player.h"


// Use websocket address to indentify player
class PlayerManager
{
public:
    // Singleton
    static PlayerManager& getInstance();

    Player* createPlayer(ix::WebSocket* ws);

    Player* getPlayer(ix::WebSocket* ws);

    void playerLeaveRoom(Player* player);

    void removePlayer(Player* player);

    void playerExitGame(Player* player);
    void playerExitGame(ix::WebSocket* ws);

private:
    std::unordered_map<ix::WebSocket*, std::unique_ptr<Player>> _playerMap;
};
