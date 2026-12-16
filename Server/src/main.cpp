#include <iostream>
#include <memory>
#include <string>

#include <ixwebsocket/IXNetSystem.h>
#include <ixwebsocket/IXWebSocketServer.h>
#include <ixwebsocket/IXHttpServer.h>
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

    ix::HttpServer server(8080, "0.0.0.0");

    // HTTP requests
    server.setOnConnectionCallback(
        [](ix::HttpRequestPtr req, std::shared_ptr<ix::ConnectionState>) -> ix::HttpResponsePtr {
        ix::WebSocketHttpHeaders headers;
        headers["Content-Type"] = "application/json";

        if (req->method == "GET" && req->uri == "/health")
        {
            return std::make_shared<ix::HttpResponse>(200, "OK", ix::HttpErrorCode::Ok, headers, R"({"ok":true})");
        }

        return std::make_shared<ix::HttpResponse>(404, "Not Found", ix::HttpErrorCode::Ok, headers,
                                                  R"({"error":"not found"})");
    });

    // WebSocket messages
    server.setOnClientMessageCallback(
        [&server](std::shared_ptr<ix::ConnectionState> state, ix::WebSocket& ws, const ix::WebSocketMessagePtr& msg) {
        if (msg->type == ix::WebSocketMessageType::Open)
        {
            std::cout << "open " << state->getId() << " " << msg->openInfo.uri << "\n";
        }
        else if (msg->type == ix::WebSocketMessageType::Message)
        {
            // broadcast to the other clients
            for (auto&& client : server.getClients())
            {
                if (client.get() != &ws)
                    client->send(msg->str);
            }
        }
    });

    auto res = server.listen();
    if (!res.first)
    {
        std::cerr << res.second << "\n";
        return 1;
    }

    server.start();
    server.wait();

    ix::uninitNetSystem();
}
