#include "pch.h"
#include "RoomManager.h"

#include "core/object/Widget.h"
#include "core/singleton/NetworkManager.h"

#include "core/scene/GameScene.h"

#include "LayerManager.h"

using namespace rapidjson;
using namespace ax;
using namespace std;

#undef GetObject

RoomManager* RoomManager::_instance = nullptr;

RoomManager::RoomManager()
{
    loadRoomsFromFiles();
    NetworkManager::getInstance()->addHandler("room", AX_CALLBACK_1(RoomManager::roomInfoCallback, this));
}

RoomManager* RoomManager::getInstance()
{
    if (_instance == nullptr)
    {
        _instance = new RoomManager();
    }
    return _instance;
}

void RoomManager::destroyInstance()
{
    if (_instance)
    {

        AX_SAFE_DELETE(_instance);
    }   
}

void RoomManager::loadRoomsFromFiles()
{
    auto path = FileUtils::getInstance()->getWritablePath() + "rooms";
    auto fileList = FileUtils::getInstance()->listFiles(path);

    for (auto& fileName : fileList)
    {
        auto fileContent = FileUtils::getInstance()->getStringFromFile(fileName);

        Document roomModel;
        roomModel.Parse(fileContent);

        if (!roomModel.IsObject() || !roomModel.HasMember("roomID") || !roomModel["roomID"].IsString())
            continue;

        Room room;
        room.id = roomModel["roomID"].GetString();
        if (roomModel.HasMember("name") || roomModel["name"].IsString())
            room.name = roomModel["name"].IsString();
        if (roomModel.HasMember("accessIndex") || roomModel["accessIndex"].IsInt64())
            room.index = roomModel["accessIndex"].GetInt64();
        _roomList.push_back(room);
        _maxAccessIndex = max(room.index, _maxAccessIndex);
    }
    sort(_roomList.begin(), _roomList.end(), [](Room a, Room b) { return a.index < b.index; });
}

void RoomManager::updateRoom(string id, string name)
{
    // A room has been joined or created, save it to history
    // remove old room and push it to the back

    Room room;
    room.id = id;
    room.index = ++_maxAccessIndex;
    room.name  = name;

    auto path  = FileUtils::getInstance()->getWritablePath() + "rooms/" + room.id + ".json";

    for (int i = 0; i < _roomList.size(); i++)
    {
        auto currentRoom = _roomList[i];

        if (currentRoom.id != room.id)
            continue;
        // remove old data and old file
        _roomList.erase(_roomList.begin() + i);
        FileUtils::getInstance()->removeFile(path);

    }

    _roomList.push_back(room);

    StringBuffer buffer;
    Writer<StringBuffer> writer(buffer);

    writer.StartObject();
    writer.Key("roomID");
    writer.String(room.id);
    writer.Key("name");
    writer.String(room.name);
    writer.Key("accessIndex");
    writer.Int64(room.index);
    writer.EndObject();

    FileUtils::getInstance()->writeStringToFile(buffer.GetString(), path);
}

void RoomManager::roomInfoCallback(rapidjson::Value room)
{
    string roomID = room["roomID"].GetString();
    string name   = room["name"].GetString();
    auto game     = GameScene::create();

    // Switch to game scene when the room is sure to exist
    auto transition = TransitionFade::create(0.5f, game, Color3B::WHITE);
    Director::getInstance()->pushScene(transition);
    updateRoom(roomID, name);
}


//void RoomManager::loadRoom(std::string roomPath)
//{
//    auto fileUtil = FileUtils::getInstance();
//    //AXASSERT(fileUtil->isFileExist(_roomPath), "Room file does not exist");
//
//    auto fileContent = FileUtils::getInstance()->getStringFromFile(roomPath);
//
//    Document doc;
//    doc.Parse(fileContent.c_str());
//
//    auto& widgets = doc["state"];
//
//    // Create and update possible field
//    // Widget must be add to layer and update id
//    for (const auto& widget : widgets.GetObject())
//    {
//        Document widgetDoc;
//        widgetDoc.Swap(widgets[widget.name]);
//
//        auto widgetNode = Widget::create();
//        widgetNode->constructFieldFromDocument(widgetDoc);
//    }
//
//    // Set relation (parent)
//}
