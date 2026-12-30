#include "Room.h"

using namespace rapidjson;
using namespace std;

Room::Room(const rapidjson::Value& value)
{
    stateDocument.SetObject();
    auto& alloc = stateDocument.GetAllocator();
    if (!value.IsObject())
        return;

    revision = 0;

    Value meta, widgets;

    if (value.HasMember("widgets") && value["widgets"].IsObject())
    {
        widgets.CopyFrom(value["widgets"], alloc);
    }

    if (value.HasMember("meta") && value["meta"].IsObject())
    {
        meta.CopyFrom(value["meta"], alloc);
    }

    stateDocument.Swap(widgets);

    if (meta.HasMember("roomID") && meta["roomID"].IsString())
        roomID = meta["roomID"].GetString();
}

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
    for (auto& player : playerSet)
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

void Room::applyDeltaRecursive(Value& currentState, Value& currentDelta)
{
    // decta must be objecy
    if (!currentDelta.IsObject())
    {
        return;
    }

    auto& alloc = stateDocument.GetAllocator();

    for (auto& property : currentDelta.GetObj())
    {
        auto key = property.name.GetString();
        Value value;
        value.CopyFrom(property.value, alloc);

        if (value.IsObject())
        {
            if (!currentState.HasMember(key))
            {
                currentState.AddMember(Value().SetString(key, alloc), Value(kObjectType).Move(), alloc);
            }
            applyDeltaRecursive(currentState[key], currentDelta[key]);
        }
        else
        {
            if (currentState.HasMember(key))
            {
                currentState[key].Swap(value);
            }
            else
            {
                currentState.AddMember(Value().SetString(key, alloc), value, alloc);
            }

        }
    }
}

void Room::applyDelta(Value& delta)
{
    applyDeltaRecursive(stateDocument, delta);
    revision++;
}

void Room::sendPlayerState(Player* player)
{
    player->waitingForStateConfirmation = true;

    Document message(kObjectType);
    auto& alloc = message.GetAllocator();

    Value fullStateValue = getFullStateValue(alloc);


    message.AddMember("cmd", "state", alloc);
    message.AddMember("args", fullStateValue, alloc);

    StringBuffer buffer;
    Writer<StringBuffer> writer(buffer);
    message.Accept(writer);

    // move the data back before message is destroyed
    static_cast<Value&>(stateDocument).Swap(message["args"]["widgets"]);

    player->send(buffer.GetString());
}

rapidjson::Value Room::getFullStateValue(rapidjson::Value::AllocatorType& alloc)
{
    Value fullState(kObjectType);
    fullState.AddMember("widgets", stateDocument, alloc);
    fullState.AddMember("meta", getMetaValue(alloc), alloc);

    return move(fullState);
}

rapidjson::Value Room::getMetaValue(Value::AllocatorType& alloc)
{
    Value playerInfo;
    playerInfo.SetObject();

    Value sessions(kArrayType), activePlayers(kArrayType), players(kObjectType);

    for (auto player : playerSet)
    {
        auto cname     = player->name.c_str();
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

    playerInfo.AddMember("players", players, alloc);
    playerInfo.AddMember("activePlayers", activePlayers, alloc);
    playerInfo.AddMember("sessions", sessions, alloc);
    playerInfo.AddMember("revision", revision, alloc);
    playerInfo.AddMember("roomID", roomID, alloc);

    return move(playerInfo);
}

void Room::broadcastMetaToAll()
{
    Document doc(kObjectType);
    auto& alloc = doc.GetAllocator();

    doc.AddMember("cmd", "meta", alloc);
    doc.AddMember("args", getMetaValue(alloc), alloc);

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
