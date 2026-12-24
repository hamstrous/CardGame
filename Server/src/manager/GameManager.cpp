#include "GameManager.h"
#include "data/Game.h"

using namespace std;
using namespace rapidjson;

namespace fs = std::filesystem;

GameManager::GameManager()
{
    loadFilesToGames();
}

GameManager::~GameManager() {}

GameManager& GameManager::getInstance()
{
    static GameManager gameManager;
    return gameManager;
}

void GameManager::saveGamesToFiles()
{
    // Save all to files

    // Get game doc name callbck
    auto fileNameFor = [](const rapidjson::Value& value, size_t index) -> std::string {
        std::string name;
        if (value.IsObject() && value.HasMember("gameID") && value["gameID"].IsString())
        {
            // No special character for file name
            for (unsigned char c : std::string(value["gameID"].GetString()))
            {
                if (std::isalnum(c) || c == '-' || c == '_')
                    name += static_cast<char>(c);
            }
        }
        if (name.empty())
            name = "document_" + std::to_string(index);
        return name + ".json";
    };

    std::error_code ec;
    fs::create_directories(dir, ec);
    if (ec)
    {
        std::cerr << "Cannot create " << dir << ": " << ec.message() << '\n';
        return;
    }

    // Get all game values
    Document tempDoc;
    auto& tempAlloc = tempDoc.GetAllocator();
    vector<Value> gameValues;
    for (auto& [gameID, game] : _gameMap)
    {
        gameValues.push_back(move(game->getValue(tempAlloc)));
    }

    // Collect first, then delete
    std::vector<fs::path> oldFiles;
    for (const auto& entry : fs::directory_iterator(dir))
    {
        if (entry.is_regular_file() && entry.path().extension() == ".json")
            oldFiles.push_back(entry.path());
    }
    for (const auto& path : oldFiles)
    {
        if (!fs::remove(path, ec))
            std::cerr << "Cannot delete " << path << ": " << ec.message() << '\n';
    }

    bool ok = true;
    for (size_t i = 0; i < gameValues.size(); ++i)
    {
        const fs::path path = dir / fileNameFor(gameValues[i], i);
        std::ofstream file(path, std::ios::binary);

        rapidjson::OStreamWrapper stream(file);
        rapidjson::PrettyWriter<rapidjson::OStreamWrapper> writer(stream);

        const bool written = file && gameValues[i].Accept(writer);
        file.close();

        if (!written || !file)
        {
            std::cerr << "Failed to write " << path << '\n';
            ok = false;
        }
    }
    return;
}

void GameManager::loadFilesToGames()
{
    // Load all game data from file
    std::error_code ec;
    fs::directory_iterator it(dir, ec);
    if (ec)
    {
        std::cerr << "Cannot open " << dir << ": " << ec.message() << '\n';
        return;
    }

    for (const auto& entry : it)
    {
        if (!entry.is_regular_file() || entry.path().extension() != ".json")
            continue;

        std::ifstream file(entry.path(), std::ios::binary);
        if (!file)
        {
            std::cerr << "Cannot read " << entry.path() << '\n';
            continue;
        }

        std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

        rapidjson::Document doc;
        doc.Parse(content.c_str(), content.size());

        if (doc.HasParseError())
        {
            std::cerr << "Parse error in " << entry.path() << " at offset " << doc.GetErrorOffset() << ": "
                      << rapidjson::GetParseError_En(doc.GetParseError()) << '\n';
            continue;
        }

        createGame(doc);
    }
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
