#include "pch.h"
#include "LobbyScene.h"

#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/prettywriter.h"
#include "rapidjson/stringbuffer.h"
#include "rapidjson/filereadstream.h"

#include "JSONDefault/JSONDefault.h"

#include "utils/helper.h"
#include "utils/ScreenHelper.h"

#include "core/file/RapidJsonHelper.h"
#include "ImGui/ImGuiPresenter.h" 

#include "core/ui/GuiManager.h"
#include "core/singleton/InputManager.h"
#include "core/singleton/LayerManager.h"
#include "core/object/Widget.h"
#include "core/object/Holder.h"
#include "core/object/Pile.h"

#include "core/Model/WidgetModel.h"

#include "core/event/EventMode.h"

#include "core/const/GameConstants.h"

#include <map>
#include <sstream>


USING_NS_AX_EXT;
using namespace rapidjson;
using namespace constant;
using namespace ax;
using namespace std;

bool LobbyScene::init()
{
    // super init
    if (!Scene::init())
    {
        return false;
    }

    visibleSize = _director->getVisibleSize();
    origin      = _director->getVisibleOrigin();
    safeArea    = _director->getSafeAreaRect();
    safeOrigin  = safeArea.origin;

    _fileUtils = FileUtils::getInstance();

    //_keyboardListener = EventListenerKeyboard::create();
    //_keyboardListener->onKeyPressed = AX_CALLBACK_2(LobbyScene::onKeyPressed, this);
    //_keyboardListener->onKeyReleased = AX_CALLBACK_2(LobbyScene::onKeyReleased, this);
    //_eventDispatcher->addEventListenerWithFixedPriority(_keyboardListener, 10);
        
    //_mouseListener = EventListenerMouse::create();
    //_mouseListener->onMouseMove = AX_CALLBACK_1(LobbyScene::onMouseMove, this);
    //_eventDispatcher->addEventListenerWithFixedPriority(_mouseListener, 10);

    Label* gameLabel         = Label::createWithSystemFont("Game", "Arial", 20);
    MenuItemLabel* menuGame = MenuItemLabel::create(gameLabel, AX_CALLBACK_1(LobbyScene::showGameMenuCallBack, this));
    Label* roomLabel         = Label::createWithSystemFont("Room", "Arial", 20);
    MenuItemLabel* menuRoom  = MenuItemLabel::create(roomLabel, AX_CALLBACK_1(LobbyScene::showRoomMenuCallBack, this));

    Menu* menu = Menu::create(menuGame, menuRoom, nullptr);
    menu->alignItemsHorizontally();

    menu->setPosition(visibleSize * Vec2::ANCHOR_MIDDLE_TOP);
    this->addChild(menu);

    //ax::ui::HBox* hbox = ax::ui::HBox::create();
    //hbox->addChild(menuGame);
    //hbox->addChild(menuRoom);
    //hbox->setPosition(visibleSize * Vec2::ANCHOR_MIDDLE_TOP);

    //retain so it can be switch with each other
    _gameLayer = Layer::create();
    _gameLayer->retain();
    _roomLayer = Layer::create();
    _roomLayer->retain();

    auto label1 = Label::createWithSystemFont("GAME", "Arial", 40);
    label1->setTextColor(Color4B::RED);
    auto label2 = Label::createWithSystemFont("ROOM", "Arial", 40);
    label2->setTextColor(Color4B::RED);
    label1->setPosition(visibleSize / 2);
    label2->setPosition(visibleSize / 2);
    _gameLayer->addChild(label1);
    _roomLayer->addChild(label2);

    this->addChild(_gameLayer);
    
    return true;
}

void LobbyScene::update(float delta)
{}

bool LobbyScene::onMouseMove(ax::Event* event)
{
    ax::EventMouse* e = static_cast<ax::EventMouse*>(event);
    auto mousePos     = ax::Vec2(e->getCursorX(), e->getCursorY());
    auto mouseWorldPos = ScreenHelper::convertScreenPositionToWorld(mousePos);
    auto mousePosFromWorld = ScreenHelper::convertWorldPositionToScreen(mouseWorldPos);
    //AXLOGD("Mouse position : ({};{})", mousePos.x, mousePos.y);
    //AXLOGD("World position: ({};{})", mouseWorldPos.x, mouseWorldPos.y);
    //AXLOGD("Mouse position from world: ({};{})", mousePosFromWorld.x, mousePosFromWorld.y);
    return false;
}

void LobbyScene::onKeyPressed(EventKeyboard::KeyCode code, Event* event) {

    
}

void LobbyScene::onKeyReleased(EventKeyboard::KeyCode code, Event* event) {}

void LobbyScene::menuCloseCallback(Object* sender) {}

void LobbyScene::showGameMenuCallBack(ax::Object* sender)
{
    if (_gameLayer->getParent())
    {
        return;
    }
    this->removeChild(_roomLayer, false);
    this->addChild(_gameLayer);

}

void LobbyScene::showRoomMenuCallBack(ax::Object* sender)
{
    if (_roomLayer->getParent())
    {
        return;
    }
    this->removeChild(_gameLayer, false);
    this->addChild(_roomLayer);
}

LobbyScene::LobbyScene() {}

LobbyScene::~LobbyScene()
{
}

void LobbyScene::onEnter() {
    
    Scene::onEnter();

    ax::extension::Inspector::getInstance()->openForScene(this);

    // TODO: Get data from server then display the game library

    AXLOGD("{}", _fileUtils->getWritablePath());

    auto path  = _fileUtils->getWritablePath() + "/games";
    auto files = _fileUtils->listFiles(path);
    AXLOGD("Game folder have {} file", files.size());
}

void LobbyScene::onExit()
{
    Scene::onExit();
    ax::extension::Inspector::getInstance()->close();
}
