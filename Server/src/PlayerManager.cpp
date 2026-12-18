#include "PlayerManager.h"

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
