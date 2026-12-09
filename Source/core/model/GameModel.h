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

    virtual std::string serialize()
    {

        return std::string();
    }
};
