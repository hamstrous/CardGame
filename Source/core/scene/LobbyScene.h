#pragma once

#include "pch.h"

class NetworkManager;

class LobbyScene : public ax::Scene
{
public:
    LobbyScene();
    ~LobbyScene() override;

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

    void setUpGameTabCallback(rapidjson::Value games);
    void setUpRoomTab();

    void roomInfoCallback(rapidjson::Value games);

    void sendGetAllGamesMessage();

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

    // Const defining the amount of option on a row, and option size
    const int maxHCount = 5;
    const int margin    = 10;
    const ax::Vec2 boxSize  = ax::Vec2(200, 170);
    const std::string fontPath = "fonts/Kenney Future.ttf";


    ax::ui::ScrollView* _scrollViewGame = nullptr;
    ax::ui::ScrollView* _scrollViewRoom = nullptr;
    ax::ui::TabControl* _tab            = nullptr;

    ax::FileUtils* _fileUtils = nullptr;

    ax::Layer* _uiLayer = nullptr;

    NetworkManager* _networkManager = nullptr;
};
