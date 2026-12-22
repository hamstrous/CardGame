#include "Room.h"

using namespace rapidjson;

bool Room::checkWidgetExist(std::string widgetID)
{
    return stateDocument.HasMember(widgetID.c_str()) && stateDocument[widgetID.c_str()].IsObject();
}

rapidjson::Value& Room::getWidget(std::string widgetID)
{
    // If call this then assume exist has been check
    return stateDocument[widgetID.c_str()].GetObj();
}

bool Room::hasPlayerName(std::string name)
{
    for (auto player : playerSet)
    {
        if (player->name == name)
            return true;
    }

    return localPlayerSet.contains(name);
}

void Room::addPlayer(Player* player)
{
    playerSet.emplace(player);
    player->room = this;
}

void Room::removePlayer(Player* player)
{
    playerSet.erase(player);
    player->room = nullptr;
}

void Room::addLocalPlayer(std::string name)
{
    if (localPlayerSet.contains(name))
    {
        return;
    }

    localPlayerSet.emplace(name);
}

void Room::removeLocalPlayer(std::string name)
{
    if (!localPlayerSet.contains(name))
    {
        return;
    }

    localPlayerSet.erase(name);
}

void Room::renameLocalPlayer(std::string newName, std::string oldName)
{
    if (localPlayerSet.contains(newName) || !localPlayerSet.contains(oldName))
        return;

    localPlayerSet.erase(oldName);
    localPlayerSet.emplace(newName);
}

void Room::applyDelta() {}

void Room::sendPlayerState(Player* player)
{
    player->waitingForStateConfirmation = true;

    Document message(kObjectType);
    auto& alloc = message.GetAllocator();

    message.AddMember("cmd", "state", alloc);
    message.AddMember("args", stateDocument, alloc);  // moves, stateDocument is now null

    StringBuffer buffer;
    Writer<StringBuffer> writer(buffer);
    message.Accept(writer);

    // move the data back before message is destroyed
    static_cast<Value&>(stateDocument).Swap(message["args"]);

    player->send(buffer.GetString());
}

void Room::broadcastAllPlayersInformation()
{
    Document doc;
    auto alloc = doc.GetAllocator();
    doc.SetObject();

    doc.AddMember("cmd", "playersInformation", alloc);

    Value args(kObjectType);

    Value sessions(kArrayType), activePlayers(kArrayType), players(kObjectType);

    for (auto player : playerSet)
    {
        auto cname = player->name.c_str();
        auto sessionID = player->sessionID.c_str();

        Value sessionObject(kObjectType);
        sessionObject.AddMember("sessionID", Value().SetString(StringRef(sessionID)), alloc);
        sessionObject.AddMember("player", Value().SetString(StringRef(cname)), alloc);
        sessions.PushBack(sessionObject, alloc);

        activePlayers.PushBack(Value().SetString(StringRef(cname)), alloc);

        players.AddMember(Value().SetString(StringRef(cname)), "No color yet", alloc);
    }

    for (auto& inactiveName : localPlayerSet)
    {
        players.AddMember(Value().SetString(StringRef(inactiveName.c_str())), "No color yet", alloc);
    }

    args.AddMember("players", players, alloc);
    args.AddMember("activePlayers", activePlayers, alloc);
    args.AddMember("sessions", sessions, alloc);

    doc.AddMember("args", args, alloc);

    StringBuffer buffer;
    Writer<StringBuffer> response(buffer);

    doc.Accept(response);

    broadcast(buffer.GetString());
}

void Room::broadcast(std::string message, Player* except)
{
    for (auto player : playerSet)
    {
        if (player != except)
        {
            player->send(message);
        }
    }
}
