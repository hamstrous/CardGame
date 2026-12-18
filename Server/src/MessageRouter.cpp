#include "MessageRouter.h"

using namespace rapidjson;
using namespace ix;
using namespace std;

void MessageRouter::routeMessage(ix::WebSocket& ws, const ix::WebSocketMessagePtr& msg)
{
    // Get message document
    Document message;
    message.Parse(msg->str.c_str());

    if (!message.HasMember("cmd") || !message["cmd"].IsString())
    {
        ws.send(R"({"cmd":"error","arg":{"info":"Command is missing"}})");
        return;
    }

    string cmd = message["cmd"].GetString();

    if (cmd == "createRoom")
    {

    }
    else if (cmd == "joinRoom")
    {

    }
    else if (cmd == "delta")
    {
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
        ws.send("no");
    }
}
