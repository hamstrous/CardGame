#include "pch.h"
#include "Pile.h"

#include "ImGui/ImGuiPresenter.h"

#include "utils/helper.h"
#include "utils/ScreenHelper.h"
#include "utils/DrawNodeHelper.h"
#include "utils/Collision.h"

#include "core/event/EventCard.h"
#include "core/const/GameConstants.h"

#include "core/singleton/InputManager.h"
#include "core/singleton/LayerManager.h"
#include "core/singleton/ModeManager.h"
#include "core/ui/GuiManager.h"

USING_NS_AX_EXT;
using namespace helper;
using namespace ax;
using namespace std;

int Pile::_count = 0;

Pile* Pile::create()
{
    Pile* pile = new (std::nothrow) Pile();
    if (pile && pile->init())
    {
        pile->autorelease();
        return pile;
    }
    AX_SAFE_DELETE(pile);
    return nullptr;
}

// The layer that pile get added to is deterministic
void Pile::addToLayer()
{
    LayerManager::getInstance()->addNodeToPileLayer(this);
}

bool Pile::init()
{
    if (!Widget::init())
    {
        return false;
    }  

    _widgetPileActionTag = helper::enumToNum(constant::ActionTag::WIDGET_IN_PILE);
    this->setContentSize(Size(20, 20));

    _countLabel = ax::Label::createWithTTF("0", "fonts/arial.ttf", 14, this->getContentSize(), TextHAlignment::CENTER, TextVAlignment::CENTER);
    _countLabel->setColor(Color3B::BLACK);
    _countLabel->setPosition(this->getContentSize() / 2);
    // Make sure text always visible and on 1 line
    _countLabel->setOverflow(Label::Overflow::SHRINK);
    this->addChild(_countLabel);

    scheduleUpdateWithPriority(2); // After holder

    _rotatable = false;
    _scalable  = false;

    return true;
}

Pile* Pile::clone() const
{
    Pile* pile = Pile::create();
    pile->setContentSize(this->getContentSize());
    pile->setPosition(this->getPosition() + ax::Vec2(30, -30));
    pile->setScale(this->getScale());
    pile->setRotation(this->getRotation());
    return pile;
}

void Pile::drawGui()
{
    //ImGui::DragFloat("Corner", &_roundedCorner, 0.005f, 0.f, 1.f);
}

void Pile::update(float delta) {
    Widget::update(delta);

    auto& draggingWidgets = InputManager::getInstance()->getDraggingWidgets();

    for (auto widget : draggingWidgets)
    {
        if (helper::isBothNodeOverlapping(this, widget))
        {
            addWidgetChildren(widget);
        }
    }

    _countLabel->setString(to_string(_children.size()));

}

//void Pile::setContentSize(const ax::Size& contentSize) {
//    Node::setContentSize(contentSize);
//    if (_image) {
//        _image->setContentSize(contentSize);
//    }
//}

void Pile::setContentSize(const ax::Size& size)
{
    Node::setContentSize(size);
}

void Pile::setUpMainVisual()
{
    _drawNodeVisual = ax::DrawNode::create();
    _drawNodeVisual->properties.setDrawOrder(true);
    this->addChild(_drawNodeVisual);

    schedule([this](float delta) {
        float thickness = 2.5f;
        Vec2 size       = this->getContentSize();
        
        _drawNodeVisual->clear();
        _drawNodeVisual->drawSolidCircle(size / 2, min(size.x, size.y) / 2, 0.f, 32, ax::Color4F::WHITE);
        _countLabel->setPosition(size / 2);
        // Fix the label size
        _countLabel->setDimensions(size.x, size.y);
        //_drawNodeVisual->drawDot(this->getAnchorPointInPoints(), 5.f, ax::Color4F::RED);
    }, getId() + "_visual");
}


InspectorData Pile::createInspectorData()
{
    auto data = Widget::createInspectorData();

    return data;
}
