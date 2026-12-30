#pragma once

#include "pch.h"

// No fallback when go offline
// Assume everything send from server is correct, no checking

class NetworkManager : public ax::network::WebSocket::Delegate
{
public:
    const std::string URL = "wss://junkman-banner-tissue.ngrok-free.dev";
    enum class State
    {
        OFFLINE,
        CONNECTING,
        ONLINE
    };

    using Handler = std::function<void(const rapidjson::Value)>;

public:
    NetworkManager();
    ~NetworkManager();
    static NetworkManager* getInstance();

    void connect();
    void shutdown();
    void lost();

    void openSocket();
    void retireSocket();

    void tick(float delta);

    void sendMessage(const std::string& message);
    void sendMessage(rapidjson::Document message);

    State getState() const { return _state; }
    void setState(State state);

    void addHandler(std::string cmd, Handler handler);
    void removeHandler(std::string cmd);

private:
    void onOpen(ax::network::WebSocket* ws) override;
    void onMessage(ax::network::WebSocket* ws, const ax::network::WebSocket::Data& data) override;
    void onClose(ax::network::WebSocket* ws, uint16_t code, std::string_view reason) override;
    void onError(ax::network::WebSocket* ws, const ax::network::WebSocket::ErrorCode& error) override;

    ax::network::WebSocket* _socket;
    static NetworkManager* _instance;

    bool _wanted = false;
    int _attempts = 0;

    float _retryIn = 0.0f;
    float _pingIn  = 0.0f;

    std::map<std::string, Handler> _routes;
    std::vector<std::string> _pendings;
    
    State _state = State::OFFLINE;
};
