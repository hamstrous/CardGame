#include "NetworkManager.h"

using namespace ax;
using namespace std;
using namespace ax::network;
using namespace rapidjson;

namespace
{
constexpr float PING_EVERY   = 15.0f;
constexpr float PING_TIMEOUT = 5.0f;
constexpr int MAX_BACKOFF    = 30;
}  // namespace

NetworkManager* NetworkManager::_instance = nullptr;


NetworkManager::NetworkManager()
{
    Director::getInstance()->getScheduler()->schedule([this](float delta) { tick(delta); }, this, 0.1f, false, "network.tick");
}

NetworkManager* NetworkManager::getInstance()
{
    if (_instance == nullptr)
        _instance = new NetworkManager();

    return _instance;
}

void NetworkManager::connect()
{
    _wanted   = true;
    _attempts = 0;
    _socket   = new WebSocket();
    openSocket();
}

void NetworkManager::shutdown()
{
    _wanted = false;
    _retryIn = 0;
    retireSocket();
}

void NetworkManager::lost()
{
    retireSocket();
    if (_wanted)  // 1, 2, 4, 8, 16, 30 seconds
        _retryIn = static_cast<float>(std::min(MAX_BACKOFF, 1 << std::min(_attempts++, 5)));
    setState(State::OFFLINE);
}

void NetworkManager::openSocket()
{
    setState(State::CONNECTING);
    if (!_socket->open(this, URL))
        lost();
}

void NetworkManager::retireSocket()
{
    if (!_socket)
        return;
    // Cannot delete socket and create new
    // Because it is currently using this delegate, deleting it will cause problem
}

void NetworkManager::tick(float delta)
{
    if (_state == State::OFFLINE && _retryIn > 0)
    {
        _retryIn -= delta;

        if (_retryIn <= 0)
        {
            openSocket();
        }
        
    }
}

void NetworkManager::sendMessage(const std::string& message)
{
    if (_socket && _socket->getReadyState() == WebSocket::State::OPEN)
    {
        AXLOGD("Sending message: {}", message);
        _socket->send(message);
    }
}

void NetworkManager::sendMessage(rapidjson::Document message)
{
    if (!message.IsObject() || !message.HasMember("cmd") || !message.HasMember("args") || !message["cmd"].IsString())
    {
        AXLOGD("Invalid message to send to server");
        return;
    }

    if (_state != State::ONLINE)
    {
        _pendings.emplace_back(move(message));
    }
    else
    {
        StringBuffer buffer;
        Writer<StringBuffer> writer(buffer);
        message.Accept(writer);
        sendMessage(buffer.GetString());
    }
}

void NetworkManager::setState(State state)
{
    _state = state;
}

void NetworkManager::addHandler(std::string cmd, Handler handler)
{
    _routes[cmd] = move(handler);
}

void NetworkManager::removeHandler(std::string cmd)
{
    _routes.erase(cmd);
}

void NetworkManager::onOpen(WebSocket* ws)
{
    AXLOGD("WebSocket connection opened.");
    setState(State::ONLINE);
    _retryIn = 0;
    _attempts = 0;

    // send all pending message

    for (auto& message : _pendings)
    {
        StringBuffer buffer;
        Writer<StringBuffer> writer(buffer);
        message.Accept(writer);
        sendMessage(buffer.GetString());
    }

    _pendings.clear();
}
void NetworkManager::onMessage(WebSocket* ws, const WebSocket::Data& data)
{
    if (data.isBinary)
    {

    }
    else
    { // JSON
        std::string message(data.bytes, data.len);
        Document doc;
        doc.Parse(message.c_str());

        if (!doc.IsObject())
            return;

        rapidjson::Value args;
        string cmd;

        if (doc.HasMember("cmd") && doc["cmd"].IsString())
        {
            cmd = doc["cmd"].GetString();
        }
        else
            return;

        if (doc.HasMember("args") && doc["args"].IsObject())
        {
            args = doc["args"].GetObj();
        }
        else
            return;

        if (_routes.contains(cmd))
        {
            _routes[cmd](args);
        }

        AXLOGD("Received message: {}", message);
    }
}
void NetworkManager::onClose(WebSocket* ws, uint16_t code, std::string_view reason)
{
    AXLOGD("WebSocket connection closed.");
    lost();
}
void NetworkManager::onError(WebSocket* ws, const WebSocket::ErrorCode& error)
{
    switch (error)
    {
    case WebSocket::ErrorCode::TIME_OUT:
        AXLOGD("WebSocket error: Time out");
        break;
    case WebSocket::ErrorCode::CONNECTION_FAILURE:
        AXLOGD("WebSocket error: Connection failure");
        break;
    default:
        AXLOGD("WebSocket error");
    }

    lost();
}
