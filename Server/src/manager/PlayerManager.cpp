#include "PlayerManager.h"
#include "RoomManager.h"

using namespace std;
using namespace ix;

PlayerManager& PlayerManager::getInstance()
{
    // only init one and destroy on program exi
    static PlayerManager playerManager;
    return playerManager;
}


// create and also add to map
Player* PlayerManager::createPlayer(WebSocket* ws)
{
    _playerMap[ws] = make_unique<Player>(ws);
    return _playerMap[ws].get();
}

Player* PlayerManager::getPlayer(WebSocket* ws)
{
    return _playerMap[ws].get();
}

void PlayerManager::playerLeaveRoom(Player* player) {
    RoomManager::getInstance().leaveRoom(player);
}

void PlayerManager::removePlayer(Player* player)
{
    _playerMap.erase(player->ws);
}

void PlayerManager::playerExitGame(Player* player) {
    playerLeaveRoom(player);
    removePlayer(player);
}

void PlayerManager::playerExitGame(ix::WebSocket* ws)
{
    auto player = getPlayer(ws);
    playerExitGame(player);
}
