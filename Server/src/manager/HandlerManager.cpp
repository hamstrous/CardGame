#include "HandlerManager.h"

#include "handler/RoomHandler.h"
#include "handler/DeltaHandler.h"
#include "handler/MouseHandler.h"
#include "handler/PlayerHandler.h"
#include "handler/GameHandler.h"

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

    auto deltaHandler = make_unique<DeltaHandler>();
    deltaHandler->addAllHandlerCallback();
    _handlerList.push_back(std::move(deltaHandler));

    auto mouseHandler = make_unique<MouseHandler>();
    mouseHandler->addAllHandlerCallback();
    _handlerList.push_back(std::move(mouseHandler));

    auto playerHandler = make_unique<PlayerHandler>();
    playerHandler->addAllHandlerCallback();
    _handlerList.push_back(std::move(playerHandler));

    auto gameHandler = make_unique<GameHandler>();
    gameHandler->addAllHandlerCallback();
    _handlerList.push_back(std::move(gameHandler));
}
