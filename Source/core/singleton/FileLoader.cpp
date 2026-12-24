#include "pch.h"
#include "FileLoader.h"

#include "core/object/Widget.h"

#include "LayerManager.h"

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

void FileLoader::saveRoom(std::string roomPath)
{
    auto fileUtil = FileUtils::getInstance();
    // AXASSERT(fileUtil->isFileExist(_roomPath), "Room file does not exist");

    auto fileContent = fileUtil->getStringFromFile(roomPath);

    Document doc;
    doc.Parse(fileContent.c_str());

    Document stateDoc = LayerManager::getInstance()->getStateDocument();

    rapidjson::Value stateValue;
    stateValue.Swap(stateDoc);

    if (doc.HasMember("state"))
    {
        doc["state"].Swap(stateValue);
    }
    else
    {
        doc.AddMember("state", stateValue, doc.GetAllocator());
    }

    StringBuffer buffer;
    PrettyWriter<StringBuffer> writer(buffer);
    doc.Accept(writer);

    fileUtil->writeStringToFile(buffer.GetString(), roomPath);
}
