#include "RoomManager.h"

using namespace std;
using namespace rapidjson;

namespace fs = std::filesystem;


RoomManager::RoomManager()
{
    loadFilesToRooms();
}

RoomManager::~RoomManager() {}

RoomManager& RoomManager::getInstance()
{
    static RoomManager roomManager;
    return roomManager;
}

void RoomManager::saveRoomsToFiles()
{
    // Save all to files

    // Get game doc name callbck
    auto fileNameFor = [](const rapidjson::Value& value, size_t index) -> std::string {
        std::string name;
        if (value.IsObject() && value.HasMember("meta") && value["meta"].IsObject() &&
            value["meta"].HasMember("roomID") && value["meta"]["roomID"].IsString())
        {
            // No special character for file name
            for (unsigned char c : std::string(value["meta"]["roomID"].GetString()))
            {
                if (std::isalnum(c) || c == '-' || c == '_')
                    name += static_cast<char>(c);
            }
        }
        if (name.empty())
            name = "document_" + std::to_string(index);
        return name + ".json";
    };

    std::error_code ec;
    fs::create_directories(dir, ec);
    if (ec)
    {
        std::cerr << "Cannot create " << dir << ": " << ec.message() << '\n';
        return;
    }

    // Get all game values
    Document tempDoc;
    auto& tempAlloc = tempDoc.GetAllocator();
    vector<Value> gameValues;
    for (auto& [roomID, room] : _roomMap)
    {
        gameValues.push_back(move(room->getFullStateValue(tempAlloc)));
    }

    // Collect first, then delete
    std::vector<fs::path> oldFiles;
    for (const auto& entry : fs::directory_iterator(dir))
    {
        if (entry.is_regular_file() && entry.path().extension() == ".json")
            oldFiles.push_back(entry.path());
    }
    for (const auto& path : oldFiles)
    {
        if (!fs::remove(path, ec))
            std::cerr << "Cannot delete " << path << ": " << ec.message() << '\n';
    }

    bool ok = true;
    for (size_t i = 0; i < gameValues.size(); ++i)
    {
        const fs::path path = dir / fileNameFor(gameValues[i], i);
        std::ofstream file(path, std::ios::binary);

        rapidjson::OStreamWrapper stream(file);
        rapidjson::PrettyWriter<rapidjson::OStreamWrapper> writer(stream);

        const bool written = file && gameValues[i].Accept(writer);
        file.close();

        if (!written || !file)
        {
            std::cerr << "Failed to write " << path << '\n';
            ok = false;
        }
    }
    return;

}

void RoomManager::loadFilesToRooms()
{

    // Load all room data from file
    std::error_code ec;
    fs::directory_iterator it(dir, ec);
    if (ec)
    {
        std::cerr << "Cannot open " << dir << ": " << ec.message() << '\n';
        return;
    }

    for (const auto& entry : it)
    {
        if (!entry.is_regular_file() || entry.path().extension() != ".json")
            continue;

        std::ifstream file(entry.path(), std::ios::binary);
        if (!file)
        {
            std::cerr << "Cannot read " << entry.path() << '\n';
            continue;
        }

        std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

        rapidjson::Document doc;
        doc.Parse(content.c_str(), content.size());

        if (doc.HasParseError())
        {
            std::cerr << "Parse error in " << entry.path() << " at offset " << doc.GetErrorOffset() << ": "
                      << rapidjson::GetParseError_En(doc.GetParseError()) << '\n';
            continue;
        }

        createRoom(doc);
    }
}

bool RoomManager::createRoom(rapidjson::Value& doc) 
{
    auto newRoom = make_unique<Room>(doc);

    if (newRoom->roomID == "" || !newRoom->stateDocument.IsObject())
    {
        return false;
    }

    _roomMap[newRoom->roomID] = move(newRoom);
    return true;
}

Room* RoomManager::createRandomRoom()
{
    std::mt19937_64 gen{std::random_device{}()};
    std::uniform_int_distribution<short> dist{'a', 'z'};

    const int length = 4;

    std::string roomID(length, '\0');
    for (auto& c : roomID)
    {
        c = dist(gen);
    }

    std::cout << "New room created: " << roomID << std::endl;

    _roomMap[roomID] = make_unique<Room>(roomID);
    return _roomMap[roomID].get();
}

void RoomManager::joinRoom(std::string roomID, Player* player)
{
    if (_roomMap.contains(roomID))
        _roomMap[roomID]->addPlayer(player);
}

void RoomManager::leaveRoom(Player* player)
{
    if (player->room)
        player->room->removePlayer(player);
}

void RoomManager::broadcastToRoom(std::string roomID, std::string message, Player* except)
{
    _roomMap[roomID]->broadcast(message, except);
}

Room* RoomManager::getRoom(std::string roomID)
{
    if (_roomMap.contains(roomID))
    {
        return _roomMap[roomID].get();
    }

    return nullptr;
    
}
