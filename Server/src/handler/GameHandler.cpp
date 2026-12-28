#include "GameHandler.h"

#include "manager/MessageRouter.h"
#include "manager/GameManager.h"
#include "data/Game.h"
#include "data/Message.h"

using namespace std;
using namespace rapidjson;
using namespace ix;

void GameHandler::addAllHandlerCallback()
{
    //MessageRouter::getInstance().addHandlerCallback("createRoom", bind(&RoomHandler::createRoomCommand, this, std::placeholders::_1, std::placeholders::_2));
    addCommand("createGame", this, &GameHandler::createGameCommand);
    addCommand("updateGame", this, &GameHandler::updateGameCommand);
    addCommand("deleteGame", this, &GameHandler::deleteGameCommand);
    addCommand("getAllGames", this, &GameHandler::getAllGamesCommand);
    addCommand("saveGames", this, &GameHandler::saveGamesCommand);
}

bool GameHandler::createGameCommand(rapidjson::Value& args, Player* player)
{
    return gameManager.createGame(args);
}

bool GameHandler::updateGameCommand(rapidjson::Value& args, Player* player)
{
    return gameManager.updateGame(args);
}

bool GameHandler::deleteGameCommand(rapidjson::Value& args, Player* player)
{
    if (args.HasMember("gameID") && args["gameID"].IsString())

    gameManager.deleteGame(args["gameID"].GetString());
    return true;
}

bool GameHandler::getAllGamesCommand(rapidjson::Value& args, Player* player)
{
    auto gamesDocument = gameManager.getAllGames();

    Message response;

    response.newMessage("getAllGames", gamesDocument);
    response.sendToPlayer(player);

    return true;
}

bool GameHandler::saveGamesCommand(rapidjson::Value& args, Player* player)
{
    gameManager.saveGamesToFiles();

    return true;
}
