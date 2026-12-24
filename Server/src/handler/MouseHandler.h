#pragma once

#include "header.h"
#include "Handler.h"

class MouseHandler : public Handler
{
public:

    void addAllHandlerCallback() override;

    bool mouseCommand(rapidjson::Value& args, Player* player);

protected:

};
