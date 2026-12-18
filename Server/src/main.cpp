#include "header.h"

using namespace ix;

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

static ix::HttpResponsePtr httpRouting(ix::HttpServer& server, ix::HttpRequestPtr req, std::shared_ptr<ix::ConnectionState> state)
{
    ix::WebSocketHttpHeaders headers;
    headers["Content-Type"] = "application/json";

    if (req->method == "GET" && req->uri == "/health")
    {
        return std::make_shared<ix::HttpResponse>(200, "OK", ix::HttpErrorCode::Ok, headers, R"({"ok":true})");
    }

    return std::make_shared<ix::HttpResponse>(404, "Not Found", ix::HttpErrorCode::Ok, headers,
                                              R"({"error":"not found"})");

}

static void webSocketRouting(ix::HttpServer& server,
                             std::shared_ptr<ix::ConnectionState> state,
                             ix::WebSocket& ws,
                             const ix::WebSocketMessagePtr& msg)
{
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

}

int main()
{
    ix::initNetSystem();

    ix::HttpServer server(8080, "0.0.0.0");

    // HTTP requests
    server.setOnConnectionCallback(
        [&](ix::HttpRequestPtr req, std::shared_ptr<ix::ConnectionState> state) -> ix::HttpResponsePtr {
        httpRouting(server, req, state);
        return std::make_shared<HttpResponse>(200, "OK", HttpErrorCode::Ok, WebSocketHttpHeaders(), "content");
    });

    ix::WebSocketServer& webSocketServer = server;
    webSocketServer.setOnConnectionCallback([&webSocketServer](std::weak_ptr<ix::WebSocket> webSocket,
                                                               std::shared_ptr<ix::ConnectionState> connectionState) {
        std::cout << "Remote ip: " << connectionState->getRemoteIp() << std::endl;

        auto ws = webSocket.lock();
        if (ws)
        {
            ws->setOnMessageCallback([webSocket, connectionState, &webSocketServer](const ix::WebSocketMessagePtr& msg) {
                if (msg->type == ix::WebSocketMessageType::Open)
                {
                    std::cout << "New connection" << std::endl;

                    // A connection state object is available, and has a default id
                    // You can subclass ConnectionState and pass an alternate factory
                    // to override it. It is useful if you want to store custom
                    // attributes per connection (authenticated bool flag, attributes, etc...)
                    std::cout << "id: " << connectionState->getId() << std::endl;

                    // The uri the client did connect to.
                    std::cout << "Uri: " << msg->openInfo.uri << std::endl;

                    std::cout << "Headers:" << std::endl;
                    for (auto it : msg->openInfo.headers)
                    {
                        std::cout << it.first << ": " << it.second << std::endl;
                    }
                    std::cout << "----------------------------" << std::endl;

                }
                else if (msg->type == ix::WebSocketMessageType::Close)
                {
                    std::cout << "Closed connection" << std::endl;

                    // A connection state object is available, and has a default id
                    // You can subclass ConnectionState and pass an alternate factory
                    // to override it. It is useful if you want to store custom
                    // attributes per connection (authenticated bool flag, attributes, etc...)
                    std::cout << "id: " << connectionState->getId() << std::endl;

                    // The uri the client did connect to.
                    std::cout << "Uri: " << msg->openInfo.uri << std::endl;

                    std::cout << "Headers:" << std::endl;
                    for (auto it : msg->openInfo.headers)
                    {
                        std::cout << it.first << ": " << it.second << std::endl;
                    }
                    std::cout << "----------------------------" << std::endl;
                }
            });
        }
    });


    // WebSocket messages
    server.setOnClientMessageCallback([&](std::shared_ptr<ix::ConnectionState> state, ix::WebSocket& ws,
                                                const ix::WebSocketMessagePtr& msg) {
            webSocketRouting(server, state, ws, msg);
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
