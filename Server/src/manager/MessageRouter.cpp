#include "MessageRouter.h"

#include "manager/RoomManager.h"
#include "manager/PlayerManager.h"
#include "data/Message.h"

using namespace rapidjson;
using namespace ix;
using namespace std;

MessageRouter& MessageRouter::getInstance()
{
    static MessageRouter messageRouter;
    return messageRouter;
}

void MessageRouter::routeMessage(ix::WebSocket* ws, const ix::WebSocketMessagePtr& msg)
{
    // Get message document
    Document message;
    message.Parse(msg->str.c_str());

    if (!message.HasMember("cmd") || !message["cmd"].IsString())
    {
        ws->send(R"({"cmd":"error","args":{"info":"Command is missing"}})");
        return;
    }

    if (!message.HasMember("args") || !message["args"].IsObject())
    {
        ws->send(R"({"cmd":"error","args":{"info":"Argument is missing"}})");
        return;
    }

    rapidjson::StringBuffer sb;
    rapidjson::Writer<rapidjson::StringBuffer> response(sb);
    
    string cmd = message["cmd"].GetString();
    Value& argument = message["args"].GetObj();

    auto player = PlayerManager::getInstance().getPlayer(ws);
    auto& roomManager = RoomManager::getInstance();


    if (cmd == "createRoom")
    {
        
        auto room = roomManager.createRandomRoom();
        room->addPlayer(player);


        if (argument.HasMember("gameID"))
        {

        }
        else if (argument.HasMember("state"))
        {

        }
        else
        {
            // Empty room

        }
        response.StartObject();
        response.Key("cmd");
        response.String("room");
        response.Key("args");
        response.StartObject();
        response.Key("roomID");
        response.String(room->roomID.c_str());
        response.EndObject();
        response.EndObject();
        //auto returnMessage = std::format(R"({"cmd":"room","args":{"roomID":"{}"}})", room->roomID);
        ws->send(sb.GetString());
    }
    else if (cmd == "joinRoom")
    {
        if (argument.HasMember("roomID") && argument["roomID"].IsString())
        {
            roomManager.joinRoom(argument["roomID"].GetString(), player);
        }
    }
    else if (cmd == "delta")
    {
        player->broadcastToRoom("delta send");
    }
    else if (cmd == "confirm")
    {
    }
    else if (cmd == "mouse")
    {
    }
    else if (cmd == "addLocalPlayer")
    {
    }
    else if (cmd == "removeLocalPlayer")
    {
    }
    else if (cmd == "playerColor")
    {
    }
    else if (cmd == "rename")
    {
    }
    else if (cmd == "setGameSettings")
    {
    }
    else if (cmd == "setRedirect")
    {
    }
    else if (cmd == "saveState")
    {
    }
    else if (cmd == "loadState")
    {
    }
    else if (cmd == "editState")
    {
    }
    else if (cmd == "removeState")
    {
    }
    else if (cmd == "unlinkState")
    {
    }
    else if (cmd == "addStateToPublicLibrary")
    {
    }
    else if (cmd == "moveStateWithinPublicLibrary")
    {
    }
    else if (cmd == "toggleStateStar")
    {
    }
    else if (cmd == "requestInput")
    {
    }
    else if (cmd == "inputResult")
    {
    }
    else if (cmd == "abortInput")
    {
    }
    else if (cmd == "cancelInput")
    {
    }
    else if (cmd == "inputBlock")
    {
    }
    else if (cmd == "inputBlockAnswered")
    {
    }
    else
    {
        ws->send("no");
    }
}

void MessageRouter::routeMessageWithCallback(ix::WebSocket* ws, const ix::WebSocketMessagePtr& msg)
{
    // Get message document
    Document message;
    Message response;
    message.Parse(msg->str.c_str());

    std::cout << "Received :" << msg->str << std::endl;

    if (!message.HasMember("cmd") || !message["cmd"].IsString())
    {
        // ws->send(R"({"cmd":"error","args":{"info":"Command is missing"}})");
        response.errorMessage("command_missing", "Command is missing");
        response.send(ws);
        return;
    }

    if (!message.HasMember("args") || !message["args"].IsObject())
    {
        // ws->send(R"({"cmd":"error","args":{"info":"Argument is missing"}})");
        response.errorMessage("args_missing", "Arguments is missing");
        response.send(ws);
        return;
    }

    string cmd      = message["cmd"].GetString();
    Value& arguments = message["args"].GetObj();

    auto player       = PlayerManager::getInstance().getPlayer(ws);
    auto& roomManager = RoomManager::getInstance();

    if (_handlerCallbackMap.contains(cmd)) {
        if (!_handlerCallbackMap[cmd](arguments, player)) {
            response.errorMessage("server", "Invalid arguments");
            response.send(ws);
        }
    }
    else
    {
        response.errorMessage("server", "Invalid commands");
        response.send(ws);
    }
}

void MessageRouter::addHandlerCallback(std::string cmd, HandlerCallback callback)
{
    if (!_handlerCallbackMap.contains(cmd))
    {
        _handlerCallbackMap[cmd] = callback;
    }
    else
    {
    }
}
