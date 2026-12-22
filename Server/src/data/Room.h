#pragma once
#include "header.h"
#include "Player.h"

class Room
{
public:
    Room(std::string roomID) : roomID(roomID) {}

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

    void applyDelta(Value& delta);
    void sendPlayerState(Player* player);

    void broadcastAllPlayersInformation();

    void broadcast(std::string message, Player* except = nullptr);

public:
    std::string roomID;
    rapidjson::Document stateDocument;
    std::set<Player*> playerSet;
    std::set<std::string> localPlayerSet;
    
};
