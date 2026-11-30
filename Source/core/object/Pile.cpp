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
    LayerManager::getInstance()->addNodeToNonInteractiveLayer(this);
}

bool Pile::init()
{
    if (!Widget::init())
    {
        return false;
    }  

    _shadow = Sprite::create();
    LayerManager::getInstance()->addNodeToObjectLayer(_shadow);
    _shadow->setVisible(false);

    //updateSnapPositionList();

    _widgetHolderActionTag = helper::enumToNum(constant::ActionTag::WIDGET_IN_HOLDER);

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

    //_image = Sprite::create("virtualtabletop assets/cards-default/1B.svg");
    _image = Sprite::create();
    this->addChild(_image);

    schedule([this](float delta) {
        float thickness = 2.5f;
        Vec2 size       = this->getContentSize();
        
        _drawNodeVisual->clear();
        DrawNodeHelper::drawSolidCornerRect(_drawNodeVisual, size, Color4F::WHITE, Color4F::BLACK, thickness, _roundedCorner);

        //_drawNodeVisual->drawDot(this->getAnchorPointInPoints(), 5.f, ax::Color4F::RED);
    }, "placeholder_visual");
}

InspectorData Pile::createInspectorData()
{
    auto data = Widget::createInspectorData();
    data.haveHolderData  = true;
    data.spreadDirection = &_spreadDirection;

    return data;
}
