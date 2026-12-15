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

    void deserialize(std::string data) override
    {
        Document document;
        document.Parse(data.c_str());

        deserialize(document);
    }

    void deserialize(Document& doc) override
    {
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

    Document getParsedDocument() const override
    {
        Document doc                       = BaseModel::getParsedDocument();
        Document::AllocatorType& allocator = doc.GetAllocator();

        return doc;
    }
};
