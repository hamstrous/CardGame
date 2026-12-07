#pragma once

#include "pch.h"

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

    virtual bool checkMember(Document& document, std::string name, Type type)
    {
        auto cname = name.c_str();
        if (document.HasMember(cname))
        {
            switch (type) {
            case FLOAT:
                return document[cname].IsFloat();
            case INT:
                return document[cname].IsInt();
            case STRING:
                return document[cname].IsString();
            case BOOL:
                return document[cname].IsBool();
            case ARRAY:
                return document[cname].IsArray();
            case OBJECT:
                return document[cname].IsObject();
            }
        }
        return false;   
    }
    virtual void deserialize(std::string data) = 0;
    virtual std::string serialize()            = 0;
};
