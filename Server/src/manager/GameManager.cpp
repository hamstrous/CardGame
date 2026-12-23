#include "GameManager.h"

using namespace std;

GameManager::GameManager()
{
    // Load all game data from file
}

GameManager& GameManager::getInstance()
{
    static GameManager gameManager;
    return gameManager;
}
