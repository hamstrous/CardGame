#include "Message.h"
#include "Player.h"
#include "Room.h"

using namespace rapidjson;
using namespace std;

Message::Message() {}

void Message::clear()
{
    Document clear;
    message.Swap(clear);
    clearWriter();
}

void Message::clearWriter()
{
    buffer.Clear();
    writer.Reset(buffer);
}

void Message::errorMessage(std::string type, std::string info)
{
    clear();

    message.SetObject();
    message.AddMember("cmd", "error", message.GetAllocator());
    Value args(kObjectType);

    args.AddMember("type", type, message.GetAllocator());
    args.AddMember("info", info, message.GetAllocator());

    message.AddMember("args", args, message.GetAllocator());
}

void Message::baseMessage()
{
    clear();

    message.SetObject();
    message.AddMember("cmd", "error", message.GetAllocator());
    Value args(kObjectType);

    message.AddMember("args", args, message.GetAllocator());
}

void Message::newMessage(std::string cmd, rapidjson::Value& args)
{
    clear();

    message.SetObject();
    message.AddMember("cmd", cmd, message.GetAllocator());

    Value newArgs;
    newArgs.CopyFrom(args, message.GetAllocator());

    message.AddMember("args", newArgs, message.GetAllocator());
}

void Message::send(ix::WebSocket* ws)
{
    clearWriter();
    message.Accept(writer);
    ws->send(buffer.GetString());
}

void Message::sendToPlayer(Player* player)
{
    send(player->ws);
}

void Message::broadcastToRoom(Room* room)
{
    broadcastToRoomExcept(room, nullptr);
}

void Message::broadcastToRoomExcept(Room* room, Player* player)
{
    clearWriter();
    message.Accept(writer);
    room->broadcast(buffer.GetString(), player);
}

void Message::broadcastToRoomExcept(Player* player)
{
    broadcastToRoomExcept(player->room, player);
}
