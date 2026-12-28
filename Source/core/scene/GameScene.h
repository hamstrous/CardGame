#pragma once

#include "pch.h"
#include "core/const/GameConstants.h"

class LayerManager;
class ModeManager;
class GuiManager;
class InputManager;
class NetworkManager;
class PlayerManager;
class Inspector;

class GameScene : public ax::Scene
{
public:
    CREATE_FUNC(GameScene);
    bool init() override;
    void update(float delta) override;

    //// mouse
    // bool onMouseDown(ax::Event* event);
    // bool onMouseUp(ax::Event* event);
    bool onMouseMove(ax::Event* event);
    // bool onMouseScroll(ax::Event* event);

    // bool onMoveModeMouseDown(ax::Event* event);
    // bool onMoveModeMouseUp(ax::Event* event);
    // bool onMoveModeMouseMove(ax::Event* event);

    //// Keyboard
    void onKeyPressed(ax::EventKeyboard::KeyCode code, ax::Event* event);
    void onKeyReleased(ax::EventKeyboard::KeyCode code, ax::Event* event);

    // a selector callback
    void menuCloseCallback(ax::Object* sender);
    void stateRecievedCallback(rapidjson::Value state);
    void metaRecievedCallback(rapidjson::Value meta);

    GameScene();
    ~GameScene() override;

    void onEnter() override;
    void onExit() override;

    void onEnterTransitionDidFinish() override;
    void onExitTransitionDidStart() override;

    void onImGuiDraw();

    void rapidjsonTest();

    void loadRoomCallBack(rapidjson::Value games);

private:
    ax::EventListenerKeyboard* _keyboardListener = nullptr;
    ax::EventListenerMouse* _mouseListener       = nullptr;
    int _sceneID                                 = 0;

    ax::Vec2 visibleSize;
    ax::Vec2 origin;
    ax::Rect safeArea;
    ax::Vec2 safeOrigin;

    std::string _roomPath;

    GuiManager* _guiManager     = nullptr;
    InputManager* _inputManager = nullptr;
    LayerManager* _layerManager = nullptr;
    ModeManager* _modeManager = nullptr;
    NetworkManager* _networkManager = nullptr;
    PlayerManager* _playerManager = nullptr;

    ax::extension::ImGuiPresenter* _imGui = nullptr;
};
