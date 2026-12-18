#pragma once

#include "header.h"

class Player
{
public:
    std::string name;
    std::string roomID;

    std::shared_ptr<ix::WebSocket> ws;

};
