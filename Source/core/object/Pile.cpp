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

Pile* Pile::newPile(const ax::Vector<Widget*>& widgets)
{
    // Assume all widgets are in same position, rotation
    auto widget = widgets.front();
    Pile* pile  = Pile::create();
    for (auto widget : widgets)
    {
        widget->setPileParent(pile);
    }
    pile->setPosition(widget->getPosition() + widget->getContentSize() / 2 * Vec2(-1, 1));
    pile->assignWidgets(widgets);
    pile->addToLayer();
    pile->setPilableSize(widget->getContentSize());
    pile->setPilableRotation(widget->getRotation());
    return pile;
}

// The layer that pile get added to is deterministic
void Pile::addToLayer()
{
    LayerManager::getInstance()->addWidgetToPileLayer(this);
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

    scheduleUpdateWithPriority(2); // After holder and widget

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
    // Pile handle cannot be selected by rubberband

    _countLabel->setString(to_string(_children.size()));

    //if (_children.size() == 1 && this->isVisible())
    //    hide();
    //else if (_children.size() > 1 && !this->isVisible())
    //    show();

    // If dragging then will be merge with other pile
    if (isDragging())
        return;

    auto& draggingPiles = InputManager::getInstance()->getDraggingPiles();
    Vector<Pile*> currentHoverPiles;

    for(auto pile : draggingPiles)
    {
        // If pile is hovering on holder then it cannot merge
        if (pile->getHolderParent() != nullptr)
            continue;

        bool isOverlapping = this->overlapPile(pile);

        if (isOverlapping)
        {
            // Pile currently hovering
            // Show shadow
            currentHoverPiles.pushBack(pile);
            pile->setShadowVisible(true);
            pile->setShadowTransform(getRepresentationWidget()->getPosition());
        }
    }

    for (auto previousPile : _previousHoveringPiles)
    {
        if (!draggingPiles.contains(previousPile))
        {
            if (this->overlapPile(previousPile))
            {
                this->mergePile(previousPile);
            }
            else
            {
                previousPile->setShadowVisible(false);
            }
        }
    }

    _previousHoveringPiles = currentHoverPiles;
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

bool Pile::overlapPile(const Pile* pile) const
{
    if (pile->getPilableRotation() != this->getPilableRotation())
        return false;
    if (pile->getPilableSize() != this->getPilableSize())
        return false;
    if (this->getPosition().distance(pile->getPosition()) > _snapDistance)
        return false;
    return true;
}

void Pile::assignWidgets(const ax::Vector<Widget*>& widgets)
{
    for (auto widget : widgets)
    {
        this->addWidgetChildren(widget);
        this->setPileParent(this);
    }
}

void Pile::mergePile(Pile* pile)
{
    // Assume previously the pile is hovering on this

    auto widgets = pile->getWidgetChildren();
    pile->setShadowVisible(false);
    pile->deleteFromAll();
    assignWidgets(widgets);
    for (auto widget : widgets)
    {
        // Move widget to this pile's position
        auto moveToPileAction = ax::MoveTo::create(0.2f, getRepresentationWidget()->getPosition());
        moveToPileAction->setTag(_widgetPileActionTag);
        widget->runAction(moveToPileAction);
        widget->setPileParent(this);
    }
}

ax::Vector<ax::Sprite*> Pile::getShadow()
{
    auto shadowList = ax::Vector<ax::Sprite*>();
    for (auto widget : _children)
        shadowList.pushBack(widget->getShadow());
    return shadowList;
}

void Pile::setShadowTransform(const ax::Vec2& position, float rotation)
{
    // shadow transform take in world position
    for (auto widget : _children)
        widget->setShadowTransform(position, rotation);
}

void Pile::setShadowVisible(bool visible)
{
    for (auto widget : _children)
        widget->setShadowVisible(visible);
}

Widget* Pile::getRepresentationWidget()
{
    return _children.empty() ? nullptr : _children.front();
}
