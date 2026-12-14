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
    int faceCount  = 0;

    int enlargeRatio = 1;

    std::set<int> _allowedRotation;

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
        checkMember(document, "faceCount", Type::INT, &faceCount);

        // Scale
        checkMember(document, "enlargeRatio", Type::INT, &enlargeRatio);

        // Allowed rotation
        if (checkMember(document, "allowedRotation", Type::ARRAY))
        {
            const auto& arr = document["allowedRotation"];
            _allowedRotation.clear();

            for (const auto& item : arr.GetArray())
            {
                if (item.IsInt())
                    _allowedRotation.insert(item.GetInt());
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
        

        //doc.AddMember("name", "Alice", allocator);
        //doc.AddMember("age", 28, allocator);
        //doc.AddMember("is_active", true, allocator);

        //// 3. Create a dynamic string Value (copies the string into the allocator)
        //std::string role = "Developer";
        //Value roleVal;
        //roleVal.SetString(role.c_str(), static_cast<SizeType>(role.length()), allocator);
        //doc.AddMember("role", roleVal, allocator);

        //// 4. Create and populate a JSON Array
        //Value skills(kArrayType);
        //skills.PushBack("C++", allocator);
        //skills.PushBack("Python", allocator);
        //doc.AddMember("skills", skills, allocator);

        //// 5. Create and populate a nested JSON Object
        //Value address(kObjectType);
        //address.AddMember("city", "Ho Chi Minh City", allocator);
        //address.AddMember("zip", 70000, allocator);
        //doc.AddMember("address", address, allocator);

        // 6. Convert the Document to a JSON string to verify
        StringBuffer buffer;
        Writer<StringBuffer> writer(buffer);
        doc.Accept(writer);

        return buffer.GetString();
    }

    Document getParsedDocument() override
    {
        Document doc                       = BaseModel::getParsedDocument();
        Document::AllocatorType& allocator = doc.GetAllocator();

        doc.AddMember("type", rapidjson::Value("Widget", allocator), allocator);
        doc.AddMember("id", rapidjson::Value(id.c_str(), allocator), allocator);

        // Position
        doc.AddMember("x", x, allocator);
        doc.AddMember("y", y, allocator);
        doc.AddMember("z", z, allocator);

        // Size
        doc.AddMember("width", width, allocator);
        doc.AddMember("height", height, allocator);

        // Rotation
        doc.AddMember("rotation", rotation, allocator);

        // Face
        rapidjson::Value faceImageArray(kArrayType);
        for (const auto& link : faceImageLinkList)
        {
            faceImageArray.PushBack(rapidjson::Value(link.c_str(), allocator), allocator);
        }
        doc.AddMember("faceImageLinkList", faceImageArray, allocator);

        doc.AddMember("activeFace", activeFace, allocator);
        doc.AddMember("faceCycle", faceCycle, allocator);
        doc.AddMember("faceCount", faceCount, allocator);

        // Scale
        doc.AddMember("enlargeRatio", enlargeRatio, allocator);

        // Allowed rotation
        rapidjson::Value allowedRotationArray(kArrayType);
        for (const auto& angle : _allowedRotation)
        {
            allowedRotationArray.PushBack(angle, allocator);
        }
        doc.AddMember("allowedRotation", allowedRotationArray, allocator);

        // Click & Drag
        doc.AddMember("clickable", clickable, allocator);
        doc.AddMember("draggable", draggable, allocator);
        doc.AddMember("rotatable", rotatable, allocator);
        doc.AddMember("scalable", scalable, allocator);

        // Children
        rapidjson::Value childrenArray(kArrayType);
        for (const auto& child : children)
        {
            childrenArray.PushBack(rapidjson::Value(child.c_str(), allocator), allocator);
        }
        doc.AddMember("children", childrenArray, allocator);

        // Parents
        doc.AddMember("pileParent", rapidjson::Value(pileParent.c_str(), allocator), allocator);
        doc.AddMember("holderParent", rapidjson::Value(holderParent.c_str(), allocator), allocator);

        return doc;
    }
};
