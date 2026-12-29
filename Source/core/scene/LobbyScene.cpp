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

#include "core/singleton/NetworkManager.h" 
#include "core/singleton/PlayerManager.h" 

#include "GameScene.h"

#include "core/ui/GuiManager.h"
#include "core/singleton/InputManager.h"
#include "core/singleton/LayerManager.h"
#include "core/singleton/RoomManager.h"
#include "core/object/Widget.h"
#include "core/object/Holder.h"
#include "core/object/Pile.h"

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
using namespace ix;

LobbyScene::LobbyScene()
{
    _networkManager = NetworkManager::getInstance();
    _fileUtils      = FileUtils::getInstance();
}

LobbyScene::~LobbyScene()
{
    ax::extension::Inspector::getInstance()->close();
}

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

    //Camera for HUD, so the ui stay in the same place
    auto testCamera = Camera::create();
    testCamera->setDepth(1);
    testCamera->setCameraFlag(CameraFlag::USER1); // Mask for child widget
    this->addChild(testCamera);

    _keyboardListener = EventListenerKeyboard::create();
    _keyboardListener->onKeyPressed = AX_CALLBACK_2(LobbyScene::onKeyPressed, this);
    _keyboardListener->onKeyReleased = AX_CALLBACK_2(LobbyScene::onKeyReleased, this);
    _eventDispatcher->addEventListenerWithFixedPriority(_keyboardListener, 10);
        
    //_mouseListener = EventListenerMouse::create();
    //_mouseListener->onMouseMove = AX_CALLBACK_1(LobbyScene::onMouseMove, this);
    //_eventDispatcher->addEventListenerWithFixedPriority(_mouseListener, 10);

    // Tab control for games and rooms, with header and cointainer
    _tab = ax::ui::TabControl::create();
    _tab->setContentSize(Size(maxHCount * (boxSize.width + margin), visibleSize.y * 0.9f));  
    _tab->setHeaderHeight(40.f);
    _tab->setHeaderWidth(120);
    _tab->setHeaderSelectedZoom(0.f);
    _tab->setHeaderDockPlace(ax::ui::TabControl::Dock::TOP);
    _tab->setPosition(Vec2(visibleSize.width / 2, _tab->getContentSize().height / 2));
    
    addChild(_tab);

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

    auto container2 = dynamic_cast<Layout*>(container1->clone()); // CLONE WILL ALSO CLONE CHILD SO BE CAREFUL

    // Insert tab will set the header and container to correct position
    _tab->insertTab(0, headerGame, container1);
    _tab->insertTab(1, headerRoom, container2);
    headerRoom->setPosition(headerRoom->getPosition() + Vec2(20, 0)); // offset for second header
    _tab->setSelectTab(0);

    // Scroll view for list of option 
    _scrollViewGame = ui::ScrollView::create();
    _scrollViewGame->setAnchorPoint(Vec2::ANCHOR_TOP_LEFT);
    // Tab size consist both container and header, so move scroll down to not touch header
    _scrollViewGame->setPosition(Vec2(0, _tab->getContentSize().height - _tab->getHeaderHeight() - margin));
    // Make sure scroll touch the bottom of the screen but not pass it
    _scrollViewGame->setContentSize(_tab->getContentSize() - Vec2(0, _tab->getHeaderHeight()));
    _scrollViewGame->setScrollBarWidth(4);
    _scrollViewGame->setScrollBarPositionFromCorner(Vec2(2, 2));
    _scrollViewGame->setScrollBarColor(Color3B::WHITE);
    _scrollViewGame->setBounceEnabled(true);
    _scrollViewRoom = dynamic_cast<ScrollView*>(_scrollViewGame->clone());

    container1->addChild(_scrollViewGame);
    container2->addChild(_scrollViewRoom);

    // all children with the same camera mask will be updated
    // so have to do after
    _tab->setCameraMask((unsigned short)testCamera->getCameraFlag(), true);


    //tab->setTabChangedEventListener([displayText](int index, TabControl::EventType evtType) {
    //    displayText->retain();
    //    std::string text = fmt::format("tab {} selected", index);
    //    displayText->setString(text);
    //    displayText->release();
    //});

    _networkManager->addHandler("getAllGames", AX_CALLBACK_1(LobbyScene::setUpGameTabCallback, this));
    sendGetAllGamesMessage();
    setUpRoomTab();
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
    else if (code == EventKeyboard::KeyCode::KEY_W)
    {
        renderViewImpl->setWindowed(originSize.width, originSize.height);          
    }
    
}

void LobbyScene::onKeyReleased(EventKeyboard::KeyCode code, Event* event) {}

void LobbyScene::menuCloseCallback(Object* sender) {}

void LobbyScene::setUpGameTabCallback(rapidjson::Value games)
{
    ScrollView* scroll = _scrollViewGame;
    auto path          = _fileUtils->getWritablePath() + "games/";

    // Use (size + n - 1)/n to count how many row
    scroll->setInnerContainerSize(Size(_tab->getContentSize().width, ((games.MemberCount() + maxHCount - 1) / maxHCount) * (boxSize.height + margin)));

    Vec2 scrollContainerSize = scroll->getInnerContainerSize();

    auto vbox = VBox::create();
    vbox->setPosition(Vec2(0, scrollContainerSize.y));
    scroll->addChild(vbox);

    HBox* currentHBox                    = nullptr;
    LinearLayoutParameter* hBoxParameter = LinearLayoutParameter::create();
    hBoxParameter->setMargin(Margin(0, 0, 0, margin));

    // Keep track when need new row
    int currentHCount = maxHCount;

    for (auto& game : games.GetObj())
    {
        // An option pop up consist of image of the game, the name and background

        std::string name = game.value["name"].GetString();
        std::string id = game.value["gameID"].GetString();
        std::string description = game.value["xmlDescription"].GetString();

        auto text = Text::create(name, "fonts/Kenney Future.ttf", 40);

        // Text
        text->setTextColor(Color4B::RED);
        text->setAnchorPoint(Vec2::ANCHOR_BOTTOM_LEFT);
        text->setTextVerticalAlignment(TextVAlignment::CENTER);
        text->setTextHorizontalAlignment(TextHAlignment::CENTER);
        static_cast<Label*>(text->getVirtualRenderer())->setOverflow(Label::Overflow::SHRINK);
        text->setTextAreaSize(boxSize * Vec2(1, 1 / 4.f));

        // Image
        auto gameImage = ImageView::create("HelloWorld.png");
        gameImage->ignoreContentAdaptWithSize(false);
        gameImage->setContentSize(boxSize * Vec2(1, 3 / 4.f));
        gameImage->setAnchorPoint(Vec2::ANCHOR_BOTTOM_LEFT);
        gameImage->setPosition(Vec2(0, text->getTextAreaSize().height));
        gameImage->setTouchEnabled(true);
        gameImage->setPropagateTouchEvents(true);
        // gameImage->setMouseEnabled(true);

        // Description
        LinearLayoutParameter* descriptionParameter = LinearLayoutParameter::create();
        descriptionParameter->setGravity(LinearLayoutParameter::LinearGravity::CENTER_HORIZONTAL);
        descriptionParameter->setMargin(Margin(0, margin, 0, 0));

        auto startButton      = Button::create("ui/button_rectangle_depth_border.png");
        auto startButtonLabel = Label::createWithTTF("Start Game", fontPath, 20, Vec2::ZERO, TextHAlignment::CENTER,
                                                     TextVAlignment::CENTER);
        startButtonLabel->setTextColor(Color4B::BLACK);
        startButton->setTitleLabel(startButtonLabel);
        startButton->setLayoutParameter(descriptionParameter);

        auto closeButton = Button::create("ui/check_square_color_cross.png");

        Vec2 descriptionSize = visibleSize * 0.8f;

        ValueMap defaultMap;
        defaultMap[RichText::KEY_FONT_FACE]          = "fonts/Kenney Future Narrow.ttf";
        defaultMap[RichText::KEY_VERTICAL_ALIGNMENT] = static_cast<int>(RichText::VerticalAlignment::TOP);
        defaultMap[RichText::KEY_FONT_SIZE]          = 20.0f;
        defaultMap[RichText::KEY_FONT_COLOR_STRING]  = "#000000";

        auto richDescription = RichText::createWithXML(description, defaultMap);
        richDescription->ignoreContentAdaptWithSize(false);
        richDescription->setLayoutParameter(descriptionParameter);
        richDescription->setContentSize(Size(descriptionSize.width - margin, 0));
        richDescription->formatText(true);

        auto descriptionList = ListView::create();
        descriptionList->setDirection(ui::ScrollView::Direction::VERTICAL);
        descriptionList->setBounceEnabled(true);
        descriptionList->setBackGroundImage("ui/check_square_grey.png");
        descriptionList->setBackGroundImageScale9Enabled(true);
        descriptionList->setBackGroundImageCapInsets(Rect(4, 4, 4, 4));
        descriptionList->setContentSize(descriptionSize);
        descriptionList->setScrollBarPositionFromCorner(Vec2(7, 4));
        descriptionList->setScrollBarWidth(4);
        descriptionList->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        // descriptionList->pushBackCustomItem(startButton);

        descriptionList->pushBackCustomItem(richDescription);

        descriptionList->setPosition(descriptionSize / 2);

        auto descriptionListWrapper = ax::ui::Widget::create();
        descriptionListWrapper->setVisible(false);
        descriptionListWrapper->setScale(0);
        descriptionListWrapper->setPosition(visibleSize / 2);
        descriptionListWrapper->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        descriptionListWrapper->setContentSize(descriptionSize);
        this->addChild(descriptionListWrapper);  // Child of the scene

        descriptionListWrapper->addChild(descriptionList);

        descriptionListWrapper->addChild(startButton);
        startButton->setPosition(Vec2(descriptionSize.width / 2, -startButton->getContentSize().height / 2));

        descriptionListWrapper->addChild(closeButton);
        closeButton->setPosition(descriptionSize);

        descriptionListWrapper->setCameraMask((unsigned short)CameraFlag::USER1, true);

        auto fadedColor = Color3B(125, 125, 125);
        gameImage->addTouchEventListener([=](Object* sender, ax::ui::Widget::TouchEventType type) {
            if (type == UIWidget::TouchEventType::BEGAN)
            {
                gameImage->setColor(fadedColor);
            }
            else if (type == ax::ui::Widget::TouchEventType::ENDED)
            {
                gameImage->setColor(Color3B::WHITE);
                descriptionListWrapper->setVisible(true);
                auto scaleTo = ScaleTo::create(0.2f, 1);
                descriptionListWrapper->runAction(scaleTo);

                // Pop up the game description
            }
            else if (type == ax::ui::Widget::TouchEventType::CANCELED)
            {
                gameImage->setColor(Color3B::WHITE);
            }
        });

        closeButton->addTouchEventListener([=](Object* sender, ax::ui::Widget::TouchEventType type) {
            if (type == ax::ui::Widget::TouchEventType::ENDED)
            {
                descriptionListWrapper->setVisible(true);
                auto scaleTo          = ScaleTo::create(0.2f, 0);
                auto toggleVisibility = ToggleVisibility::create();
                descriptionListWrapper->runAction(Sequence::create(scaleTo, toggleVisibility, nullptr));
            }
        });

        startButton->addTouchEventListener([=](Object* sender, ax::ui::Widget::TouchEventType type) {
            if (type == ax::ui::Widget::TouchEventType::ENDED)
            {
                auto game = GameScene::create();

                // Send the create room message to server
                Document message(kObjectType);
                Document args(kObjectType);

                args.AddMember("player", PlayerManager::getInstance()->getCurrentPlayer(), args.GetAllocator());
                args.AddMember("gameID", id, args.GetAllocator());

                message.AddMember("cmd", "createRoom", message.GetAllocator());
                message.AddMember("args", args, message.GetAllocator());

                NetworkManager::getInstance()->sendMessage(move(message));

                auto transition = TransitionFade::create(0.5f, game, Color3B::WHITE);
                _director->pushScene(transition);
            }
        });

        // Wrapper node
        auto box = Layout::create();
        box->setOpacity(255);
        box->setBackGroundColorOpacity(255);
        box->setBackGroundColorType(Layout::BackGroundColorType::SOLID);
        box->setBackGroundColor(Color3B::WHITE);
        box->setContentSize(boxSize);
        LinearLayoutParameter* boxParameter = LinearLayoutParameter::create();
        boxParameter->setGravity(LinearLayoutParameter::LinearGravity::CENTER_HORIZONTAL);
        boxParameter->setMargin(Margin(margin, 0, 0, 0));
        box->setLayoutParameter(boxParameter);

        box->addChild(text);
        box->addChild(gameImage);

        box->setCameraMask((unsigned short)CameraFlag::USER1, true);


        if (currentHCount == maxHCount)
        {
            // Old row have enough options
            // Add new one
            currentHBox = HBox::create();
            currentHBox->setLayoutParameter(hBoxParameter);
            currentHBox->setContentSize(boxSize);
            currentHCount = 0;
            vbox->addChild(currentHBox);
        }

        currentHBox->addChild(box);

        currentHCount++;

        // Save to game folder
        rapidjson::StringBuffer buffer;
        rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
        game.value.Accept(writer);
        _fileUtils->writeStringToFile(buffer.GetString(), path + id + ".json");
    }
}

void LobbyScene::setUpRoomTab()
{
    ScrollView* scroll = _scrollViewRoom;
    // %path%/CardGame/rooms
    auto path     = _fileUtils->getWritablePath() + "rooms";
    auto fileList = _fileUtils->listFiles(path);

    // Use (size + n - 1)/n to count how many row
    scroll->setInnerContainerSize(Size(
        _tab->getContentSize().width, ((fileList.size() + maxHCount - 1) / maxHCount) * (boxSize.height + margin)));

    Vec2 scrollContainerSize = scroll->getInnerContainerSize();

    auto vbox = VBox::create();
    vbox->setPosition(Vec2(0, scrollContainerSize.y));
    scroll->addChild(vbox);

    HBox* currentHBox                    = nullptr;
    LinearLayoutParameter* hBoxParameter = LinearLayoutParameter::create();
    hBoxParameter->setMargin(Margin(0, 0, 0, margin));

    // Keep track when need new row
    int currentHCount = maxHCount;

    for (auto& fileName : _fileUtils->listFiles(path))
    {
        auto fileContent = _fileUtils->getStringFromFile(fileName);
        Document room;
        room.Parse(fileContent.c_str());
        // An option pop up consist of image of the game or room, the name and background

        // Extract and load data store on user machine

        std::string name = room["name"].GetString();
        std::string id   = room["roomID"].GetString();


        auto text = Text::create(id, "fonts/Kenney Future.ttf", 40);

        // Text
        text->setTextColor(Color4B::RED);
        text->setAnchorPoint(Vec2::ANCHOR_BOTTOM_LEFT);
        text->setTextVerticalAlignment(TextVAlignment::CENTER);
        text->setTextHorizontalAlignment(TextHAlignment::CENTER);
        static_cast<Label*>(text->getVirtualRenderer())->setOverflow(Label::Overflow::SHRINK);
        text->setTextAreaSize(boxSize * Vec2(1, 1 / 4.f));

        // Image
        auto gameImage = ImageView::create("HelloWorld.png");
        gameImage->ignoreContentAdaptWithSize(false);
        gameImage->setContentSize(boxSize * Vec2(1, 3 / 4.f));
        gameImage->setAnchorPoint(Vec2::ANCHOR_BOTTOM_LEFT);
        gameImage->setPosition(Vec2(0, text->getTextAreaSize().height));
        gameImage->setTouchEnabled(true);
        gameImage->setPropagateTouchEvents(true);
        // gameImage->setMouseEnabled(true);

        auto fadedColor = Color3B(125, 125, 125);
        gameImage->addTouchEventListener([=](Object* sender, ax::ui::Widget::TouchEventType type) {
            if (type == UIWidget::TouchEventType::BEGAN)
            {
                gameImage->setColor(fadedColor);
            }
            else if (type == ax::ui::Widget::TouchEventType::ENDED)
            {
                gameImage->setColor(Color3B::WHITE);
                auto scaleTo = ScaleTo::create(0.2f, 1);

                // Join the room
                auto game = GameScene::create();

                // Send the create room message to server
                Document message(kObjectType);
                Document args(kObjectType);

                args.AddMember("player", PlayerManager::getInstance()->getCurrentPlayer(), args.GetAllocator());
                args.AddMember("roomID", id, args.GetAllocator());

                message.AddMember("cmd", "joinRoom", message.GetAllocator());
                message.AddMember("args", args, message.GetAllocator());

                NetworkManager::getInstance()->sendMessage(move(message));

                auto transition = TransitionFade::create(0.5f, game, Color3B::WHITE);
                _director->pushScene(transition);
            }
            else if (type == ax::ui::Widget::TouchEventType::CANCELED)
            {
                gameImage->setColor(Color3B::WHITE);
            }
        });

        // Wrapper node
        auto box = Layout::create();
        box->setOpacity(255);
        box->setBackGroundColorOpacity(255);
        box->setBackGroundColorType(Layout::BackGroundColorType::SOLID);
        box->setBackGroundColor(Color3B::WHITE);
        box->setContentSize(boxSize);
        LinearLayoutParameter* boxParameter = LinearLayoutParameter::create();
        boxParameter->setGravity(LinearLayoutParameter::LinearGravity::CENTER_HORIZONTAL);
        boxParameter->setMargin(Margin(margin, 0, 0, 0));
        box->setLayoutParameter(boxParameter);

        box->addChild(text);
        box->addChild(gameImage);

        box->setCameraMask((unsigned short)CameraFlag::USER1, true);

        if (currentHCount == maxHCount)
        {
            // Old row have enough options
            // Add new one
            currentHBox = HBox::create();
            currentHBox->setLayoutParameter(hBoxParameter);
            currentHBox->setContentSize(boxSize);
            currentHCount = 0;
            vbox->addChild(currentHBox);
        }

        currentHBox->addChild(box);

        currentHCount++;
    }

}

void LobbyScene::sendGetAllGamesMessage()
{
    rapidjson::StringBuffer buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);

    writer.StartObject();

    writer.Key("cmd");
    writer.String("getAllGames");

    writer.Key("args");
    writer.StartObject();  // empty args
    writer.EndObject();

    writer.EndObject();

    _networkManager->sendMessage(buffer.GetString());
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
}

void LobbyScene::onEnterTransitionDidFinish() {
    Scene::onEnterTransitionDidFinish();
}

void LobbyScene::onExitTransitionDidStart()
{
    Scene::onExitTransitionDidStart();
    ax::extension::Inspector::getInstance()->close();
}
