#include "GameManager.h"
#include "data/Game.h"

using namespace std;
using namespace rapidjson;

namespace fs = std::filesystem;

GameManager::GameManager()
{
    const fs::path dir = "data/games";

    // Load all game data from file
    std::error_code ec;
    fs::directory_iterator it(dir, ec);
    if (ec)
    {
        std::cout << "Cannot open " << dir << ": " << ec.message() << '\n';
        return;
    }

    for (const auto& entry : it)
    {
        if (!entry.is_regular_file() || entry.path().extension() != ".json")
            continue;

        std::ifstream file(entry.path(), std::ios::binary);
        if (!file)
        {
            std::cout << "Cannot read " << entry.path() << '\n';
            continue;
        }

        std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

        rapidjson::Document doc;
        doc.Parse(content.c_str(), content.size());

        if (doc.HasParseError())
        {
            std::cout << "Parse error in " << entry.path() << " at offset " << doc.GetErrorOffset() << ": "
                      << rapidjson::GetParseError_En(doc.GetParseError()) << '\n';
            continue;
        }

        createGame(doc);
    }
}

GameManager::~GameManager()
{
    // Save all to files
}

GameManager& GameManager::getInstance()
{
    static GameManager gameManager;
    return gameManager;
}

Game* GameManager::getGame(std::string gameID)
{
    if (_gameMap.contains(gameID))
    {
        return _gameMap[gameID].get();
    }

    return nullptr;
}

bool GameManager::createGame(rapidjson::Value& doc)
{
    auto newGame = make_unique<Game>(doc);

    if (newGame->gameID == "" || newGame->name == "" || !newGame->stateDocument.IsObject())
    {
        return false;
    }

    _gameMap[newGame->gameID] = move(newGame);
    return true;
}

bool GameManager::updateGame(rapidjson::Value& doc)
{
    if (doc.HasMember("gameID") && doc["gameID"].IsString())
    {
        _gameMap[doc["gameID"].GetString()]->update(doc);
        return true;
    }
    return false;
}

bool GameManager::deleteGame(std::string gameID)
{
    _gameMap.erase(gameID);
    return true;
}

rapidjson::Document GameManager::getAllGames()
{
    Document games(kObjectType);
    auto& alloc = games.GetAllocator();
    for (auto& [gameID, game] : _gameMap)
    {
        games.AddMember(Value().SetString(gameID, alloc), game->getValue(alloc), alloc);
    }
    return games;
}
