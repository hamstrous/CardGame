#pragma once
#include "header.h"
#include "Player.h"

class Room
{
public:
    Room(std::string roomID) : roomID(roomID) { stateDocument.SetObject(); }
    Room(const rapidjson::Value& value);

    void initStateFromJsonString(std::string jsonState);
    void initStateFromDocument(rapidjson::Document& documentState);

    bool checkWidgetExist(std::string widgetID);
    rapidjson::Value& getWidget(std::string widgetID);

    bool hasPlayerName(std::string name);

    void addPlayer(Player* player);
    void removePlayer(Player* player);

    void addLocalPlayer(std::string name);
    void removeLocalPlayer(std::string name);
    void renameLocalPlayer(std::string newName, std::string oldName);

    void applyDeltaRecursive(rapidjson::Value& currentState, rapidjson::Value& currentDelta);

    void applyDelta(rapidjson::Value& delta);
    void sendPlayerState(Player* player);
    rapidjson::Value getFullStateValue(rapidjson::Value::AllocatorType& alloc);

    rapidjson::Value getMetaValue(rapidjson::Value::AllocatorType& alloc);
    void broadcastMetaToAll();

    void broadcast(std::string message, Player* except = nullptr);

public:
    int revision = 0;

    std::string roomID;
    std::string roomName;
    rapidjson::Document stateDocument;
    std::set<Player*> playerSet;
    std::set<std::string> localPlayerSet;
    
};
