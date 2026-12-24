#pragma once

#include "header.h"
#include "Handler.h"

class RoomHandler : public Handler
{
public:

    void addAllHandlerCallback() override;

    bool createRoomCommand(rapidjson::Value& args, Player* player);
    bool joinRoomCommand(rapidjson::Value& args, Player* player);
    bool removeRoomCommand(rapidjson::Value& args, Player* player);
    bool leaveRoomCommand(rapidjson::Value& args, Player* player);
    bool saveRoomsCommand(rapidjson::Value& args, Player* player);

protected:

};
