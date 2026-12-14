#pragma once

#include "pch.h"
#include "BaseModel.h"
#include "WidgetModel.h"

using namespace rapidjson;

class RoomModel : public BaseModel
{
public:
    std::string name;
    std::string id;

    virtual void deserialize(std::string data) {
        Document doc;
        doc.Parse(data.c_str());

        if (!doc.IsObject())
            return;
        checkMember(doc, "name", Type::STRING, static_cast<void*>(&name));
        checkMember(doc, "id", Type::STRING, static_cast<void*>(&id));
       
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
