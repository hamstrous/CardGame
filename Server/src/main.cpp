#include <iostream>
#include <memory>
#include <string>

#include <ixwebsocket/IXNetSystem.h>
#include <ixwebsocket/IXWebSocketServer.h>
#include <rapidjson/document.h>
#include <rapidjson/stringbuffer.h>
#include <rapidjson/writer.h>

#include "lol.h"
#include "hi.h"
#include "wgwrg.h"

// Replies with {"ok":true|false,"echo":"<what was received>"}
static std::string makeReply(const std::string& text)
{
    rapidjson::Document in;
    in.Parse(text.c_str());

    rapidjson::StringBuffer buffer;
    rapidjson::Writer<rapidjson::StringBuffer> out(buffer);
    out.StartObject();
    out.Key("ok");
    out.Bool(!in.HasParseError());
    out.Key("echo");
    out.String(text.c_str(), static_cast<rapidjson::SizeType>(text.size()));
    out.EndObject();
    return buffer.GetString();
}

int main()
{
    ix::initNetSystem();

    print();

    ix::WebSocketServer server(8080, "0.0.0.0");
    server.setOnClientMessageCallback(
        [](std::shared_ptr<ix::ConnectionState>, ix::WebSocket& ws,
           const ix::WebSocketMessagePtr& msg)
        {
            if (msg->type == ix::WebSocketMessageType::Message)
                ws.send(makeReply(msg->str));
        });

    const auto result = server.listen();
    if (!result.first)
    {
        std::cerr << "Listen failed: " << result.second << '\n';
        ix::uninitNetSystem();
        return 1;
    }

    server.start();
    std::cout << "Listening on ws://localhost:8080" << std::endl;
    server.wait();

    ix::uninitNetSystem();
}
