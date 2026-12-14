#pragma once

#include "pch.h"
#include "BaseModel.h"
#include "WidgetModel.h"

using namespace rapidjson;

class GameModel : public BaseModel
{
public:
    std::string name;
    std::string description;
    std::vector<WidgetModel> widgets;

    virtual void deserialize(std::string data) {
        Document doc;
        doc.Parse(data.c_str());

        if (!doc.IsObject())
            return;
        checkMember(doc, "name", Type::STRING, static_cast<void*>(&name));
        checkMember(doc, "description", Type::STRING, static_cast<void*>(&description));
       
    }

    std::string getSerializeString() override
    {
        auto doc = getParsedDocument();

        StringBuffer buffer;
        Writer<StringBuffer> writer(buffer);
        doc.Accept(writer);

        return buffer.GetString();
    }

    Document getParsedDocument() override
    {
        Document doc                       = BaseModel::getParsedDocument();
        Document::AllocatorType& allocator = doc.GetAllocator();

        return doc;
    }
};
