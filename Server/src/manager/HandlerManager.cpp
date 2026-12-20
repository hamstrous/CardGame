#include "HandlerManager.h"

#include "handler/RoomHandler.h"

using namespace std;

HandlerManager& HandlerManager::getInstance()
{
    static HandlerManager handlerManager;
    return handlerManager;
}

void HandlerManager::addAllHandlerCallback()
{
    // Create with make unique and call add callback
    // Then move to vector to keep the handler alive
    auto roomHandler = make_unique<RoomHandler>();
    roomHandler->addAllHandlerCallback();
    _handlerList.push_back(std::move(roomHandler));
}
