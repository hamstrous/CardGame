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

    virtual std::string serialize()
    {

        return std::string();
    }
};
