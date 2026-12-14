#include "pch.h"
#include "FileLoader.h"

#include "core/object/Widget.h"

using namespace rapidjson;
using namespace ax;
using namespace std;

#undef GetObject

FileLoader* FileLoader::_instance = nullptr;

FileLoader* FileLoader::getInstance()
{
    if (_instance == nullptr)
    {
        _instance = new FileLoader();
    }
    return _instance;
}

void FileLoader::destroyInstance()
{
    if (_instance)
    {
        _instance->removeFromParentAndCleanup(true);
        AX_SAFE_DELETE(_instance);
    }   
}

void FileLoader::loadRoom(std::string roomPath)
{
    auto fileUtil = FileUtils::getInstance();
    //AXASSERT(fileUtil->isFileExist(_roomPath), "Room file does not exist");

    auto fileContent = FileUtils::getInstance()->getStringFromFile(roomPath);

    Document doc;
    doc.Parse(fileContent.c_str());

    auto& widgets = doc["state"];

    // Create and update possible field
    // Widget must be add to layer and update id
    for (const auto& widget : widgets.GetObject())
    {
        Document widgetDoc;
        widgetDoc.Swap(widgets[widget.name]);

        auto widgetNode = Widget::create();
        widgetNode->constructFieldFromDocument(widgetDoc);
    }

    // Set relation (parent)
}
