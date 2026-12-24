#pragma once

#include "header.h"
#include "Handler.h"

class PlayerHandler : public Handler
{
public:

    void addAllHandlerCallback() override;

    bool renameCommand(rapidjson::Value& args, Player* player);
    bool playerColorCommand(rapidjson::Value& args, Player* player);
    bool addLocalPlayerCommand(rapidjson::Value& args, Player* player);
    bool removeLocalPlayerCommand(rapidjson::Value& args, Player* player);

protected:

};
