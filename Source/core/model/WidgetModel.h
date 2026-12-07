#pragma once

#include "pch.h"
#include "BaseModel.h"

using namespace rapidjson;

class WidgetModel : public BaseModel
{
public:
    float x = 0.f;
    float y = 0.f;

    float rotation = 0.f;

    void deserialize(std::string data) {
        Document document;
        document.Parse(data.c_str());

        if (checkMember(document, "x", Type::FLOAT))
        {
            x = document["x"].GetFloat();
        }
        if (checkMember(document, "y", Type::FLOAT))
        {
            y = document["y"].GetFloat();
        }
        
    }
    std::string serialize() {
        Document doc(kObjectType);
        Document::AllocatorType& allocator = doc.GetAllocator();
        doc.AddMember("x", x, allocator);
        doc.AddMember("y", y, allocator);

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
};
