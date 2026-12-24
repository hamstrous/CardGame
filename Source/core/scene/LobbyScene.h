#pragma once

#include "pch.h"

class LobbyScene : public ax::Scene
{
public:
    CREATE_FUNC(LobbyScene);
    bool init() override;
    void update(float delta) override;

    //// mouse
    //bool onMouseDown(ax::Event* event);
    //bool onMouseUp(ax::Event* event);
    bool onMouseMove(ax::Event* event);
    //bool onMouseScroll(ax::Event* event);

    //bool onMoveModeMouseDown(ax::Event* event);
    //bool onMoveModeMouseUp(ax::Event* event);
    //bool onMoveModeMouseMove(ax::Event* event);

    //// Keyboard
    void onKeyPressed(ax::EventKeyboard::KeyCode code, ax::Event* event);
    void onKeyReleased(ax::EventKeyboard::KeyCode code, ax::Event* event);

    // a selector callback
    void menuCloseCallback(ax::Object* sender);

    void initGameTab();
    void initRoomTab();

    LobbyScene();
    ~LobbyScene() override;

    void onEnter() override;
    void onExit() override;

    void onEnterTransitionDidFinish() override;
    void onExitTransitionDidStart() override;

private:
    ax::EventListenerKeyboard* _keyboardListener = nullptr;
    ax::EventListenerMouse* _mouseListener       = nullptr;
    int _sceneID                                 = 0;

    ax::Vec2 visibleSize;
    ax::Vec2 origin;
    ax::Rect safeArea;
    ax::Vec2 safeOrigin;

    ax::FileUtils* _fileUtils = nullptr;

    ax::Layer* _uiLayer = nullptr;

    ix::WebSocket* webSocket;
    ix::WebSocketServer* server;
};
