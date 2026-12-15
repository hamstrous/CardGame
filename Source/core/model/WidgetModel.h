#pragma once

#include "pch.h"
#include "BaseModel.h"

using namespace rapidjson;

class WidgetModel : public BaseModel
{
public:
    std::string type = "Widget";
    std::string id;

    float x = 0.f;
    float y = 0.f;
    int z   = 0;

    float width = 0.0f;
    float height = 0.0f;

    float rotation = 0.f;

    std::vector<std::string> faceImageLinkList;
    int activeFace = 0;
    int faceCycle  = 0;  // 1: forward, -1: backward, 0: random

    int enlargeRatio = 1;

    std::set<int> allowedRotation;

    // Click & Drag
    bool clickable = true;
    bool draggable = true;
    bool rotatable = true;
    bool scalable  = true;

    std::vector<std::string> children;

    std::string holderParent;
    std::string pileParent;

    void deserialize(std::string data) override {
        Document document;
        document.Parse(data.c_str());

        deserialize(document);
    }

    void deserialize(Document& document) override
    {
        checkMember(document, "id", Type::STRING, &id);

        // Position
        checkMember(document, "x", Type::FLOAT, &x);
        checkMember(document, "y", Type::FLOAT, &y);
        checkMember(document, "z", Type::INT, &z);

        // Size
        checkMember(document, "width", Type::FLOAT, &width);
        checkMember(document, "height", Type::FLOAT, &height);


        // Rotation
        checkMember(document, "rotation", Type::FLOAT, &rotation);

        // Face
        if (checkMember(document, "faceImageLinkList", Type::ARRAY))
        {
            const auto& arr = document["faceImageLinkList"];
            faceImageLinkList.clear();

            for (const auto& item : arr.GetArray())
            {
                if (item.IsString())
                    faceImageLinkList.emplace_back(item.GetString());
            }
        }

        checkMember(document, "activeFace", Type::INT, &activeFace);
        checkMember(document, "faceCycle", Type::INT, &faceCycle);

        // Scale
        checkMember(document, "enlargeRatio", Type::INT, &enlargeRatio);

        // Allowed rotation
        if (checkMember(document, "allowedRotation", Type::ARRAY))
        {
            const auto& arr = document["allowedRotation"];
            allowedRotation.clear();

            for (const auto& item : arr.GetArray())
            {
                if (item.IsInt())
                    allowedRotation.insert(item.GetInt());
            }
        }

        // Click & Drag
        checkMember(document, "clickable", Type::BOOL, &clickable);
        checkMember(document, "draggable", Type::BOOL, &draggable);
        checkMember(document, "rotatable", Type::BOOL, &rotatable);
        checkMember(document, "scalable", Type::BOOL, &scalable);

        // Children
        if (checkMember(document, "children", Type::ARRAY))
        {
            const auto& arr = document["children"];
            children.clear();

            for (const auto& item : arr.GetArray())
            {
                if (item.IsString())
                    children.emplace_back(item.GetString());
            }
        }

        // Parents
        checkMember(document, "holderParent", Type::STRING, &holderParent);
        checkMember(document, "pileParent", Type::STRING, &pileParent);
    }

    std::string getSerializeString() override
    {
        Document doc = getParsedDocument();
        
        StringBuffer buffer;
        Writer<StringBuffer> writer(buffer);
        doc.Accept(writer);

        return buffer.GetString();
    }

    rapidjson::Value getValue(rapidjson::Document::AllocatorType& alloc) const override
    {
        rapidjson::Value obj = BaseModel::getValue(alloc);

        obj.AddMember("type", rapidjson::Value("widget", alloc), alloc);
        obj.AddMember("id", rapidjson::Value(id.c_str(), alloc), alloc);

        // Position
        obj.AddMember("x", x, alloc);
        obj.AddMember("y", y, alloc);
        obj.AddMember("z", z, alloc);

        // Size
        obj.AddMember("width", width, alloc);
        obj.AddMember("height", height, alloc);

        // Rotation
        obj.AddMember("rotation", rotation, alloc);

        // Face
        rapidjson::Value faceImageArray(kArrayType);
        for (const auto& link : faceImageLinkList)
        {
            faceImageArray.PushBack(rapidjson::Value(link.c_str(), alloc), alloc);
        }
        obj.AddMember("faceImageLinkList", faceImageArray, alloc);

        obj.AddMember("activeFace", activeFace, alloc);
        obj.AddMember("faceCycle", faceCycle, alloc);

        // Scale
        obj.AddMember("enlargeRatio", enlargeRatio, alloc);

        // Allowed rotation
        rapidjson::Value allowedRotationArray(kArrayType);
        for (const auto& angle : allowedRotation)
        {
            allowedRotationArray.PushBack(angle, alloc);
        }
        obj.AddMember("allowedRotation", allowedRotationArray, alloc);

        // Click & Drag
        obj.AddMember("clickable", clickable, alloc);
        obj.AddMember("draggable", draggable, alloc);
        obj.AddMember("rotatable", rotatable, alloc);
        obj.AddMember("scalable", scalable, alloc);

        // Children
        rapidjson::Value childrenArray(kArrayType);
        for (const auto& child : children)
        {
            childrenArray.PushBack(rapidjson::Value(child.c_str(), alloc), alloc);
        }
        obj.AddMember("children", childrenArray, alloc);

        // Parents
        obj.AddMember("pileParent", rapidjson::Value(pileParent.c_str(), alloc), alloc);
        obj.AddMember("holderParent", rapidjson::Value(holderParent.c_str(), alloc), alloc);


        return obj;
    }

};
