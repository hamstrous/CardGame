#include "pch.h"
#include "RoomManager.h"

#include "core/object/Widget.h"

#include "LayerManager.h"

using namespace rapidjson;
using namespace ax;
using namespace std;

#undef GetObject

RoomManager* RoomManager::_instance = nullptr;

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
        _instance->removeFromParentAndCleanup(true);
        AX_SAFE_DELETE(_instance);
    }   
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
