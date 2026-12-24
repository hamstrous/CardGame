#pragma once

#include "pch.h"

#undef GetObject  // axmol has it GetObject

using namespace rapidjson;

// Store all the default value to help with widget creation and update
class DefaultModel
{
public:
    static void getWidgetDocument(Document& doc) {
        doc.Parse(widgetString.c_str());
    }

    inline static std::string widgetString = R"({
        "type": "Widget",
        "id": "widget",
        "x": 0.0,
        "y": 0.0,
        "z": 0,
        "width": 0.0,
        "height": 0.0,
        "rotation": 0.0,
        "faceImageLinkList": [],
        "activeFace": 0,
        "faceCycle": 0,
        "faceCount": 0,
        "enlargeRatio": 1,
        "allowedRotation": [0],
        "clickable": true,
        "draggable": true,
        "rotatable": true,
        "scalable": true,
        "dragging": false,
        "children": [],
        "holderParent": "",
        "pileParent": ""
    })";


};
