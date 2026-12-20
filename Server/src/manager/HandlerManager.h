#pragma once
#include "header.h"

class Handler;

class HandlerManager
{
public:
    // Singleton
    static HandlerManager& getInstance();

public:
    void addAllHandlerCallback();

private:
    std::vector<std::unique_ptr<Handler>> _handlerList;
};
