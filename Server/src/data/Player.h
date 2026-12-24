#pragma once

#include "header.h"

class Room;

struct DeltaRecord
{
    int revision;
    rapidjson::Document changes;

};

class Player
{
public:
    Player(ix::WebSocket* ws);

    void send(std::string message);

    void addLocalPlayer(std::string name);
    void removeLocalPlayer(std::string name);

    void rename(std::string newName, std::string oldName = "");

    void broadcastToRoom(std::string message);

    void getStateFromRoom();

    void applyPlayerDeltaToRoom(rapidjson::Value& delta);

    void leaveRoom();

public:
    std::string sessionID;

    std::string name;

    Room* room = nullptr;

    ix::WebSocket* ws = nullptr;

    // Syncing technique
    int latestDeltaIDbyDifferentPlayer;
    bool waitingForStateConfirmation = false;
    std::deque<DeltaRecord> possiblyConflictingDeltas; 

};
