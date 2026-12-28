#pragma once
#include "header.h"

class Player;
class Room;

class Message
{
public:
    Message();

    void clear();
    void clearWriter();

    void errorMessage(std::string type, std::string info);
    void baseMessage();
    void newMessage(std::string cmd, rapidjson::Value& args);

    void send(ix::WebSocket* ws);
    void sendToPlayer(Player* player);
    void broadcastToRoom(Room* room);
    void broadcastToRoomExcept(Room* room, Player* player = nullptr);
    void broadcastToRoomExcept(Player* player);

public:
    rapidjson::Document message;
    rapidjson::StringBuffer buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer;
    
};
