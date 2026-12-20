#pragma once

#include "header.h"
#include "Handler.h"

class RoomHandler : public Handler
{
public:

    void addAllHandlerCallback() override;

    bool createRoomCommand(rapidjson::Value& arg, Player* player);
    bool joinRoomCommand(rapidjson::Value& arg, Player* player);
    bool deltaCommand(rapidjson::Value& arg, Player* player);

protected:

};
