#pragma once

#include "pch.h"

using namespace rapidjson;

class RapidJsonHelper
{
public:
    // No instance
    RapidJsonHelper() = delete;

    static void test();
    static void getDocumentFromFile(const std::string& filePath, Document& document);
    static void getDocumentFromString(const std::string& jsonString, Document& document);
    static void writeDocumentToFile(const std::string& filePath, const Document& document);
    static std::string convertDocumentToString(const Document& document);
};
