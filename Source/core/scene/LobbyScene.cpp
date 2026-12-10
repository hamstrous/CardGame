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

#include "core/model/GameModel.h"

#include "core/Model/WidgetModel.h"

#include "core/event/EventMode.h"

#include "core/const/GameConstants.h"

#include <map>
#include <sstream>

using UIWidget = ax::ui::Widget;

USING_NS_AX_EXT;
using namespace rapidjson;
using namespace constant;
using namespace ax;
using namespace ax::ui;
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

    auto testCamera = Camera::create();
    testCamera->setDepth(1);
    testCamera->setCameraFlag(CameraFlag::USER1);
    this->addChild(testCamera);

    _keyboardListener = EventListenerKeyboard::create();
    _keyboardListener->onKeyPressed = AX_CALLBACK_2(LobbyScene::onKeyPressed, this);
    _keyboardListener->onKeyReleased = AX_CALLBACK_2(LobbyScene::onKeyReleased, this);
    _eventDispatcher->addEventListenerWithFixedPriority(_keyboardListener, 10);
        
    //_mouseListener = EventListenerMouse::create();
    //_mouseListener->onMouseMove = AX_CALLBACK_1(LobbyScene::onMouseMove, this);
    //_eventDispatcher->addEventListenerWithFixedPriority(_mouseListener, 10);

    auto label1 = Text::create("GAME", "fonts/Kenney Future.ttf", 40);
    label1->setTextColor(Color4B::RED);
    auto label2 = Text::create("ROOM", "fonts/Kenney Future.ttf", 40);
    label2->setTextColor(Color4B::RED);

    auto tab = ax::ui::TabControl::create();
    tab->setContentSize(Size(700, 700));  // visibleSize.height * 0.75f));
    tab->setHeaderHeight(40.f);
    tab->setHeaderWidth(120);
    tab->setHeaderSelectedZoom(0.f);
    tab->setHeaderDockPlace(ax::ui::TabControl::Dock::TOP);
    tab->setPosition(Vec2(visibleSize / 2));//, visibleSize.height - tab->getContentSize().height / 2));
    addChild(tab);

    auto headerGame = ax::ui::TabHeader::create("Game", "ui/button_rectangle_depth_line.png", "ui/button_rectangle_depth_flat.png");
    auto headerRoom = ax::ui::TabHeader::create("Room", "ui/button_rectangle_depth_line.png", "ui/button_rectangle_depth_flat.png");

    headerGame->setTitleColor(Color4B::BLACK);
    headerGame->setTitleFontSize(25);
    headerRoom->setTitleColor(Color4B::BLACK);
    headerRoom->setTitleFontSize(25);

    auto container1 = ax::ui::Layout::create();
    //container1->setOpacity(255);
    //container1->setBackGroundColorOpacity(255);
    //container1->setBackGroundColorType(Layout::BackGroundColorType::SOLID);
    //container1->setBackGroundColor(Color3B::WHITE);

    auto container2 = dynamic_cast<Layout*>(container1->clone());

    tab->insertTab(0, headerGame, container1);
    tab->insertTab(1, headerRoom, container2);
    headerRoom->setPosition(headerRoom->getPosition() + Vec2(20, 0));
    tab->setSelectTab(0);

    ui::ScrollView* scrollViewGame = ui::ScrollView::create();
    scrollViewGame->setAnchorPoint(Vec2::ANCHOR_TOP_LEFT);
    scrollViewGame->setPosition(Vec2(0, tab->getContentSize().height - tab->getHeaderHeight()));
    scrollViewGame->setContentSize(tab->getContentSize());
    scrollViewGame->setScrollBarWidth(4);
    scrollViewGame->setScrollBarPositionFromCorner(Vec2(2, 2));
    scrollViewGame->setScrollBarColor(Color3B::WHITE);
    scrollViewGame->setGlobalZOrder(200);
    scrollViewGame->setInnerContainerSize(tab->getContentSize() + Vec2(0, 500));
    ui::ScrollView* scrollViewRoom = dynamic_cast<ScrollView*>(scrollViewGame->clone());

    container1->addChild(scrollViewGame);
    container2->addChild(scrollViewRoom);

    const int hboxMaxCount = 3;

    for (auto& str : {"rooms", "games"})
    {
        ScrollView* layout = (str == "rooms") ? scrollViewRoom : scrollViewGame;

        auto path = _fileUtils->getWritablePath() + str;

        auto vbox = VBox::create();
        vbox->setPosition(layout->getInnerContainerSize() / 2);
        //vbox->setAnchorPoint(Vec2::ANCHOR_TOP_LEFT);
        layout->addChild(vbox);

        for (auto& fileName : _fileUtils->listFiles(path))
        {
            auto fileContent = _fileUtils->getStringFromFile(fileName);

            GameModel model;
            model.deserialize(fileContent);
            auto text = Text::create(model.name, "fonts/Kenney Future.ttf", 40);
            text->setTextColor(Color4B::RED);
            text->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
            text->setTextVerticalAlignment(TextVAlignment::CENTER);
            auto param = LinearLayoutParameter::create();
            param->setMargin(Margin(10, 0, 0, 20));
            text->setLayoutParameter(param);
            vbox->addChild(text);
        }
    }

    // all children with the same camera mask will be updated
    // so have to do after
    tab->setCameraMask((unsigned short)testCamera->getCameraFlag(), true);



    //tab->setTabChangedEventListener([displayText](int index, TabControl::EventType evtType) {
    //    displayText->retain();
    //    std::string text = fmt::format("tab {} selected", index);
    //    displayText->setString(text);
    //    displayText->release();
    //});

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

void LobbyScene::onKeyPressed(EventKeyboard::KeyCode code, Event* event)
{
    Vec2 originSize = _director->getRenderView()->getDesignResolutionSize();
    auto renderViewImpl = static_cast<ax::RenderViewImpl*>(_director->getRenderView());
    if (code == EventKeyboard::KeyCode::KEY_F)
    {
        renderViewImpl->setFullscreen();          
    }
    else
    {
        renderViewImpl->setWindowed(originSize.width, originSize.height);          
    }
    
}

void LobbyScene::onKeyReleased(EventKeyboard::KeyCode code, Event* event) {}

void LobbyScene::menuCloseCallback(Object* sender) {}

void LobbyScene::initGameTab()
{
    auto path = _fileUtils->getWritablePath() + "/game";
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
}

void LobbyScene::onExit()
{
    Scene::onExit();
    ax::extension::Inspector::getInstance()->close();
}
