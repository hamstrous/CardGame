#pragma once

#include "pch.h"
#include "BaseModel.h"
#include "WidgetModel.h"
#include "StateModel.h"

using namespace rapidjson;

class RoomModel : public BaseModel
{
public:
    std::string name;
    std::string id;

    StateModel state;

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
        checkMember(doc, "id", Type::STRING, static_cast<void*>(&id));

        if (doc.HasMember("state") && doc["state"].IsObject())
        {
            Document sub;
            sub.Swap(doc["state"]);
            state.deserialize(sub);
        }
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
