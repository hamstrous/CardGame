#pragma once

#include "pch.h"

#include "core/event/EventMode.h"


class ModeManager : public ax::Node
{
public:
    ModeManager();

    static ModeManager* getInstance();
    static void destroyInstance();

    Mode getCurrentMode() { return currentMode; }

    void onKeyPressed(ax::EventKeyboard::KeyCode code, ax::Event* event);

public:
    static Mode currentMode;

private:
    static ModeManager* _instance;

    ax::EventListenerKeyboard* _keyboardListener = nullptr;
};
