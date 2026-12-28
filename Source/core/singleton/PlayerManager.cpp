#include "PlayerManager.h"

#include "JSONDefault/JSONDefault.h"

using namespace ax;
using namespace std;
using namespace ax::network;
using namespace ax::extension;
using namespace rapidjson;

PlayerManager* PlayerManager::_instance = nullptr;


PlayerManager::PlayerManager()
{
    _currentPlayer = JSONDefault::getInstance()->getStringForKey("player", "Guest");
}

PlayerManager::~PlayerManager()
{
    JSONDefault::getInstance()->setStringForKey("player", _currentPlayer.c_str());
}

PlayerManager* PlayerManager::getInstance()
{
    if (_instance == nullptr)
        _instance = new PlayerManager();

    return _instance;
}
