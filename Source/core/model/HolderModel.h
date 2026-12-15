#pragma once

#include "pch.h"
#include "BaseModel.h"

using namespace rapidjson;

class HolderModel : public BaseModel
{
public:
    float x = 0.f;
    float y = 0.f;

    float rotation = 0.f;

    void deserialize(std::string data) override
    {
        Document document;
        document.Parse(data.c_str());

        deserialize(document);
    }

    void deserialize(Document& document) {
        checkMember(document, "x", Type::FLOAT, static_cast<void*>(&x));
        checkMember(document, "y", Type::FLOAT, static_cast<void*>(&y));
        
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
