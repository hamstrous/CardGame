#include "Game.h"

using namespace rapidjson;
using namespace std;

Game::Game(rapidjson::Document& gameJson)
{
    if (gameJson.HasMember("name") && gameJson["name"].IsString())
    {
        name = gameJson["name"].GetString();
    }
    if (gameJson.HasMember("gameID") && gameJson["gameID"].IsString())
    {
        gameID = gameJson["gameID"].GetString();
    }
    if (gameJson.HasMember("stateDocument") && gameJson["stateDocument"].IsObject())
    {
        stateDocument.CopyFrom(gameJson["stateDocument"], stateDocument.GetAllocator());
    }
    if (gameJson.HasMember("xmlDescription") && gameJson["xmlDescription"].IsObject())
    {
        xmlDescription = gameJson["xmlDescription"].GetString();
    }
}

void Game::initState(rapidjson::Document& state)
{
    if (state.IsObject())
    {
        stateDocument.CopyFrom(state, stateDocument.GetAllocator());
    }
}

void Game::update(rapidjson::Document& gameJson)
{
    if (gameJson.HasMember("name") && gameJson["name"].IsString())
    {
        name = gameJson["name"].GetString();
    }
    if (gameJson.HasMember("gameID") && gameJson["gameID"].IsString())
    {
        gameID = gameJson["gameID"].GetString();
    }
    if (gameJson.HasMember("stateDocument") && gameJson["stateDocument"].IsObject())
    {
        stateDocument.CopyFrom(gameJson["stateDocument"], stateDocument.GetAllocator());
    }
    if (gameJson.HasMember("xmlDescription") && gameJson["xmlDescription"].IsObject())
    {
        xmlDescription = gameJson["xmlDescription"].GetString();
    }
}
