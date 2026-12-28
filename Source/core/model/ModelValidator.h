#pragma once

#include "pch.h"

#undef GetObject  // axmol has it GetObject

using namespace rapidjson;

class ModelValidator
{
public:
    static bool validateGame(rapidjson::Value& game);
    // gameID, name, imageURL, xmlDescription

    static bool validateRoom(rapidjson::Value& game);
    static bool validateState(rapidjson::Value& game);
    static bool validateMeta(rapidjson::Value& game);
};
