#pragma once

#include "pch.h"

class Widget;
class Holder;
class EventListenerMode;
class EventMode;
// This class organize the order each widget appear on screen
// object -> collection -> interactive -> non interactive
// For move operation, the z order will be swap
// For move a single or multiple widgets to front when click normally use max z

class StateManager : public ax::Node
{
public:
    StateManager();

    static StateManager* getInstance();
    static void destroyInstance();
    
    void receivedDeltaCallback(rapidjson::Value delta);
    void receivedStateCallback(rapidjson::Value state);
    void sendDeltaMessage();

private:
    static StateManager* _instance;


    std::map<Widget*, int> _widgetMap;
    std::vector<rapidjson::Value> _deltaHistory;
    std::vector<rapidjson::Value> _inverseDeltaHistory;
};
