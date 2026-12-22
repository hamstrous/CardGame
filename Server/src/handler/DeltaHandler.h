#pragma once

#include "header.h"
#include "Handler.h"

class DeltaHandler : public Handler
{
public:

    void addAllHandlerCallback() override;

    bool conflictCheck(rapidjson::Value& oldDelta, rapidjson::Value& newDelta);

    bool deltaCommand(rapidjson::Value& args, Player* player);
    bool confirmCommand(rapidjson::Value& args, Player* player);

protected:

};
