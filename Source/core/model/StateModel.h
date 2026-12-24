#pragma once

#include "pch.h"
#include "BaseModel.h"
#include "WidgetModel.h"

using namespace rapidjson;

class StateModel : public BaseModel
{
public:
    ~StateModel()
    {
        for (auto model : widgetModels)
            delete model;
    }

    std::vector<WidgetModel*> widgetModels;

    void deserialize(std::string data) override{
        Document document;
        document.Parse(data.c_str());
    }

    void deserialize(Document& doc) override
    {
        if (doc.IsObject())
        {
            for (const auto& member : doc.GetObject())
            {
                AXLOGD("Key: {}", member.name.GetString());

                // Access the corresponding value via member.value
                if (member.value.IsObject())
                {
                    if (member.value.HasMember("type") && member.value["type"].IsString() &&
                        member.value["type"].GetString() == "Widget")
                    {
                        WidgetModel* widgetModel = new WidgetModel();

                        // Extract sub document to pass it to dreserialize without creating new func for Value
                        Document sub;
                        sub.Swap(doc[member.name]);

                        widgetModel->deserialize(sub);
                        widgetModels.push_back(widgetModel);
                    }
                }
            }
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
