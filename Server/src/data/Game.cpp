#include "Game.h"

using namespace rapidjson;
using namespace std;

Game::Game(const rapidjson::Value& gameJson)
{
    stateDocument.SetObject();
    if (gameJson.HasMember("name") && gameJson["name"].IsString())
    {
        name = gameJson["name"].GetString();
    }
    if (gameJson.HasMember("gameID") && gameJson["gameID"].IsString())
    {
        gameID = gameJson["gameID"].GetString();
    }
    if (gameJson.HasMember("state") && gameJson["state"].IsObject())
    {
        stateDocument.CopyFrom(gameJson["state"], stateDocument.GetAllocator());
    }
    if (gameJson.HasMember("xmlDescription") && gameJson["xmlDescription"].IsString())
    {
        xmlDescription = gameJson["xmlDescription"].GetString();
    }
}

void Game::initState(rapidjson::Value& state)
{
    if (state.IsObject())
    {
        stateDocument.CopyFrom(state, stateDocument.GetAllocator());
    }
}

void Game::update(rapidjson::Value& gameJson)
{
    // Cannot change id after created
    if (gameJson.HasMember("name") && gameJson["name"].IsString())
    {
        name = gameJson["name"].GetString();
    }
    if (gameJson.HasMember("state") && gameJson["state"].IsObject())
    {
        stateDocument.CopyFrom(gameJson["state"], stateDocument.GetAllocator());
    }
    if (gameJson.HasMember("xmlDescription") && gameJson["xmlDescription"].IsString())
    {
        xmlDescription = gameJson["xmlDescription"].GetString();
    }
}

rapidjson::Value Game::getValue(rapidjson::Value::AllocatorType& alloc)
{
    Value state;
    state.CopyFrom(stateDocument, alloc);

    Value game(kObjectType);
    game.AddMember("name", name, alloc);
    game.AddMember("gameID", gameID, alloc);
    game.AddMember("state", state, alloc);
    game.AddMember("xmlDescription", xmlDescription, alloc);

    return move(game);
}
