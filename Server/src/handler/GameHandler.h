#pragma once

#include "header.h"
#include "Handler.h"

class GameHandler : public Handler
{
public:

    void addAllHandlerCallback() override;

    bool createGameCommand(rapidjson::Value& args, Player* player);
    bool updateGameCommand(rapidjson::Value& args, Player* player);
    bool deleteGameCommand(rapidjson::Value& args, Player* player);
    bool getAllGamesCommand(rapidjson::Value& args, Player* player);

    bool saveGamesCommand(rapidjson::Value& args, Player* player);

protected:

};
