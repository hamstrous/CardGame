#pragma once

#include "header.h"
#include "Handler.h"

class RoomHandler : public Handler
{
public:

    static void createCallback();

    static void addCreateRoom();
    static void addJoinRoom();
    static void addDelta();

protected:

};
