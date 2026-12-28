#pragma once

#include "pch.h"


class RoomManager : public ax::Node
{
public:
    RoomManager() = default;

    static RoomManager* getInstance();
    static void destroyInstance();


private:
    static RoomManager* _instance;
};
