#pragma once

#include "pch.h"

#undef GetObject  // axmol has it GetObject

using namespace rapidjson;

class BaseModel
{
public:
    enum Type
    {
        FLOAT,
        INT,
        STRING,
        BOOL,
        ARRAY,
        OBJECT
    };

    virtual bool checkMember(Document& document, std::string name, Type type, void* value = nullptr)
    {
        auto cname = name.c_str();
        bool hasCorrectType = false;

        if (document.HasMember(cname))
        {
            switch (type)
            {
            case FLOAT:
                hasCorrectType = document[cname].IsFloat();
                break;
            case INT:
                hasCorrectType = document[cname].IsInt();
                break;
            case STRING:
                hasCorrectType = document[cname].IsString();
                break;
            case BOOL:
                hasCorrectType = document[cname].IsBool();
                break;
            case ARRAY:
                hasCorrectType = document[cname].IsArray();
                break;
            case OBJECT:
                hasCorrectType = document[cname].IsObject();
                break;
            }
        }

        if (value == nullptr)
            return hasCorrectType;

        if (hasCorrectType)
        {
            switch (type) {
            case FLOAT:
                *static_cast<float*>(value) = document[cname].GetFloat();
                break;
            case INT:
                *static_cast<int*>(value) = document[cname].GetInt();
                break;
            case STRING:
                *static_cast<std::string*>(value) = document[cname].GetString();
                break;
            case BOOL:
                *static_cast<bool*>(value) = document[cname].GetBool();
                break;
            case ARRAY:
                // Not support yet
                break;
            case OBJECT:
                // Not support yet
                break;
            }
        }
        return hasCorrectType;  
    }
    virtual void deserialize(std::string data) = 0;
    virtual void deserialize(Document& document) = 0;

    virtual std::string getSerializeString() {
        auto doc = getParsedDocument();

        StringBuffer buffer;
        Writer<StringBuffer> writer(buffer);
        doc.Accept(writer);

        return buffer.GetString();
    }
    // BaseModel.cpp
    virtual rapidjson::Value getValue(rapidjson::Document::AllocatorType& alloc) const
    {
        rapidjson::Value obj(rapidjson::kObjectType);
        return obj;
    }

    virtual rapidjson::Document getParsedDocument() const
    {
        rapidjson::Document doc;
        rapidjson::Value v = getValue(doc.GetAllocator());  // virtual, so subclasses are included
        static_cast<rapidjson::Value&>(doc).Swap(v);    
        return doc;
    }
};
