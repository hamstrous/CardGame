#include "pch.h"
#include "Holder.h"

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

int Holder::_count = 0;

Holder* Holder::create()
{
    Holder* holder = new (std::nothrow) Holder();
    if (holder && holder->init())
    {
        holder->autorelease();
        return holder;
    }
    AX_SAFE_DELETE(holder);
    return nullptr;
}

// The layer that holder get added to is deterministic
void Holder::addToLayer()
{
    _layerManager->addWidgetToNonInteractiveLayer(this);
}

bool Holder::init()
{
    if (!Widget::init())
    {
        return false;
    }  

    _widgetHolderActionTag = helper::enumToNum(constant::ActionTag::WIDGET_IN_HOLDER);
    scheduleUpdateWithPriority(1);

    return true;
}

Holder* Holder::clone() const
{
    Holder* holder = Holder::create();
    holder->setContentSize(this->getContentSize());
    holder->setPosition(this->getPosition() + ax::Vec2(30, -30));
    holder->setScale(this->getScale());
    holder->setRotation(this->getRotation());
    return holder;
}

void Holder::drawGui()
{
    //ImGui::DragFloat("Corner", &_roundedCorner, 0.005f, 0.f, 1.f);
}

void Holder::update(float delta) {
    InputManager::getInstance()->isWidgetIntersectingRubberBand(this);

    widgetInteraction();

}

void Holder::setContentSize(const ax::Size& size)
{
    Node::setContentSize(size);
}

void Holder::setUpMainVisual()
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
    }, getId() + "_visual");
}

InspectorData Holder::createInspectorData()
{
    auto data = Widget::createInspectorData();
    data.haveHolderData  = true;
    data.spreadDirection = &_spreadDirection;

    return data;
}

// Just checking to see if widget is hovering
bool Holder::isWidgetHoveringOn(Widget* widget, Vec2& mtv)
{
    // Fast checking
    Rect box = helper::getNodeWorldBoundingBox(this);
    Rect widgetBox = helper::getNodeWorldBoundingBox(widget);

    // Remove target because maybe the previous frame widget is hovering on it

    if (_dropLimit != -1 && _dropLimit <= _children.size())
    {
        return false;
    }

    if (!box.intersectsRect(widgetBox) || !Collision::overlap(this, widget, mtv))
    {
        return false;
    }
    return true;
}

void Holder::widgetInteraction() {
    Vector<Widget*> previouslyHoverOnWidgets = _hoverOnWidgets;
    _hoverOnWidgets.clear();
    _layingOnWidgets.clear();
    _leavingWidgets.clear();

    int currentLowestStopHoverAndLeaveZOrder = std::numeric_limits<int>::max();
    int currentLowestChildrenZOrder = std::numeric_limits<int>::max();

    auto& objectLayerNodes = _layerManager->getObjectLayerNode();
    for (auto node : objectLayerNodes)
    {
        auto widget = static_cast<Widget*>(node);
        if (widget->getHolderParent() == this)
        {
            widget->isDragging() ? _hoverOnWidgets.pushBack(widget) : _layingOnWidgets.pushBack(widget);
        }
    }

    // Preparation for holder logic
    // FOR HOVER

    Vector<Widget*> toRemoveFromShadowList;
    Vector<Widget*> stopHoverAndLeaveList;
    for (auto [widget, shadow] : _shadowList)
    {
        // Widget previously hover on holder now is not
        if (!_hoverOnWidgets.contains(widget))
        {
            _previousChildrenIndex.erase(widget);
            _currentChildrenIndex.erase(widget);
            _shadowList[widget]->setVisible(false);
            toRemoveFromShadowList.pushBack(widget);

            // If use to hover and now is not and also not laying mean leave completely
            // These widget need to bring back behind all children
            if (!_layingOnWidgets.contains(widget))
            {
                stopHoverAndLeaveList.pushBack(widget);
                currentLowestStopHoverAndLeaveZOrder = std::min(currentLowestStopHoverAndLeaveZOrder, widget->getLocalZOrder());
            }
        }
    }

    for (auto widget : toRemoveFromShadowList)
    {
        _shadowList.erase(widget);
    }

    for (auto widget : _hoverOnWidgets)
    {
        if (!_shadowList.contains(widget))
        {
            // Get shadow for newly hover on widget
            _shadowList[widget] = widget->getShadow();
        }
        // Force turn on shadow for hover on widget
        // Because other holder that update after this might turn this off when it leave that holder
        _shadowList[widget]->setVisible(true);
    }

    // FOR ENTERING & LEAVING

    // use iterator to delete from vector while iterating
    for (auto it = _children.begin(); it != _children.end();)
    {
        auto widget = *it;
        currentLowestChildrenZOrder = std::min(currentLowestChildrenZOrder, widget->getLocalZOrder());
        // If holder child but not laying mean leaving
        if (!_layingOnWidgets.contains(widget))
        {
            it = _children.erase(it);  // erase return the next iterator
            _currentChildrenIndex.erase(widget);
            _previousChildrenIndex.erase(widget);
            _leavingWidgets.pushBack(widget);
        }
        else
        {
            ++it;
        }
    }

    // bring all stop hover widget that leave holder to behind the children
    _layerManager->moveWidgetsByOffset(stopHoverAndLeaveList, currentLowestStopHoverAndLeaveZOrder - currentLowestChildrenZOrder);

    for (auto widget : _layingOnWidgets)
    {
        // If laying but not children but also previously hover on then entering
        if (!_children.contains(widget) && previouslyHoverOnWidgets.contains(widget))
        {
            // Do this so the next reorder will make the previous become -1, current will be updated again
            // Then because of it the action can be run
            _currentChildrenIndex[widget] = -1;
            _children.pushBack(widget);
        }
    }

    if (!_hoverOnWidgets.empty())
    {
        reorderChildren();
    }

    // The widget has been drop on holder, now update the order one again because the -1 and action 
    if (!previouslyHoverOnWidgets.empty() && _hoverOnWidgets.empty())
    {
        reorderChildren();
    }
       
    moveChildrenToCorrectPosition();
}

void Holder::reorderChildren()
{
    // Order refer to the actual z on layer, index refer to the snap position index on holder

    int maxOrder = _layerManager->getObjectLayerCount();
    int minOrder = maxOrder - _children.size() - _hoverOnWidgets.size();
    Vec2 absoluteSpreadDirection = getAbsoluteSpreadDirection();

    // Move all to front for easy positioning
    _layerManager->bringWidgetsToFront(_children);
    _layerManager->bringWidgetsToFront(_hoverOnWidgets);

    // Get all order ascending for easy swap after getting hover on widget index
    std::vector<int> orderList;
    for (auto child : _children)
        orderList.push_back(child->getLocalZOrder());
    for (auto widget: _hoverOnWidgets)
        orderList.push_back(widget->getLocalZOrder());
    sort(orderList.begin(), orderList.end());

    sort(_children.begin(), _children.end(),
         [](Widget* a, Widget* b) { return a->getLocalZOrder() < b->getLocalZOrder(); });

    sort(_hoverOnWidgets.begin(), _hoverOnWidgets.end(), [this](Widget* a, Widget* b) {
        // Projecting the position of widget to the holder spread direction axis and sort by dot product
        // Help to compare to the new position
        Vec2 aLocalPos          = convertToNodeSpace(a->getPosition());
        Vec2 bLocalPos          = convertToNodeSpace(b->getPosition());

        // the use of compare float is to simplify the code especially for complex comparision
        float dotProductCompare = _spreadDirection.dot(aLocalPos - bLocalPos);
        // If dot product is equal then it is on the same projection
        // Compare distance to the center to see which one is closer
        float distanceToOriginCompare = aLocalPos.lengthSquared() - bLocalPos.lengthSquared();

        // Make sure it is strict (no case of comp(a,b) == comp(b,a))
        if (dotProductCompare != 0)
        {
            return dotProductCompare < 0;
        }
        else if (distanceToOriginCompare != 0)
        {
            return distanceToOriginCompare < 0;
        }
        else
        {
            return a->getLocalZOrder() < b->getLocalZOrder();
        }
    });

    vector<int> hoverWidgetOrder;
    int currentIndex = -1;
    int maxIndex     = _children.size() + 1;  // +1 for the extra space behind last widget

    // Find the index for each hover widget

    for (auto widget : _hoverOnWidgets)
    {
        float currentDistance;
        float nextDistance;

        do
        {
            currentIndex++;
            currentDistance = convertIndexToSnapPosition(currentIndex).distanceSquared(convertToNodeSpace(widget->getPosition()));
            nextDistance = currentIndex < maxIndex - 1 ? convertIndexToSnapPosition(currentIndex + 1).distanceSquared(convertToNodeSpace(widget->getPosition()))
                                                       : std::numeric_limits<float>::max();
        } while (currentDistance >= nextDistance); // equal sign to force final index for pile case so widget on top
        hoverWidgetOrder.push_back(minOrder + currentIndex);
        _currentChildrenIndex[widget] = currentIndex; // It shadow index also for when it dropped
        //widget->setLocalZOrder(minOrder + currentIndex); // Set z order to display
        maxIndex++;
    }

    int hoverWidgetIndex = 0;
    int childrenIndex    = 0;
    int currentOrder = minOrder;
    // Update new z order for children 
    while (currentOrder < maxOrder && childrenIndex < _children.size())
    {
        auto currentChildren = _children[childrenIndex];
        int nextHoverWidgetOrder = hoverWidgetIndex < hoverWidgetOrder.size() ? hoverWidgetOrder[hoverWidgetIndex] : -1;
        if (nextHoverWidgetOrder == -1 || currentOrder < nextHoverWidgetOrder)
        {
            _previousChildrenIndex[currentChildren] = _currentChildrenIndex[currentChildren];
            _currentChildrenIndex[currentChildren]  = currentOrder - minOrder;
            //currentChildren->setLocalZOrder(currentOrder);
            childrenIndex++;
        }
        else
        {
            hoverWidgetIndex++;
        }
        currentOrder++;
    }

    // Every child and hover widget have it index
    // Set new order
    for (auto& [child, index] : _currentChildrenIndex)
    {
        child->setLocalZOrder(orderList[index]);
    }

    // Set shadow position
    for (auto& [widget, shadow] : _shadowList)
    {
        int snapIndex       = _currentChildrenIndex[widget];
        Vec2 shadowPosition = getShadowSnapPositionFromIndex(widget, snapIndex);
        widget->setShadowTransform(shadowPosition, childrenRotation(widget));
    }

}

void Holder::moveChildrenToCorrectPosition()
{
    if (_children.empty())
        return;
    // Children local z have to be set correctly before this function is called
    //this->stopAllActionsByTag(_widgetHolderActionTag);
    Vector<FiniteTimeAction*> targetedActionList;
    int minOrder = getMinOrder();
    for (auto widget : _children)
    {
        // If index havent change then skip
        if (_previousChildrenIndex[widget] == _currentChildrenIndex[widget])
            continue;
        widget->stopAllActionsByTag(_widgetHolderActionTag);
        int snapIndex       = _currentChildrenIndex[widget];
        auto newPosition    = getWorldSnapPositionWithOffsetFromIndex(widget, snapIndex);
        auto moveToAction   = MoveTo::create(0.2f, newPosition);
        auto rotateToAction = RotateTo::create(0.2f, childrenRotation(widget));
        auto spawnAction    = Spawn::create(moveToAction, rotateToAction, nullptr);
        spawnAction->setTag(_widgetHolderActionTag);
        widget->runAction(spawnAction);
        _previousChildrenIndex[widget] = _currentChildrenIndex[widget];
        //auto targetedAction = TargetedAction::create(widget, spawnAction);
        //targetedActionList.pushBack(targetedAction);
    }

    // Combine it to one and run it with holder
    //if (targetedActionList.empty())
    //    return;
    //auto moveWidgetsAsideAction = Spawn::create(targetedActionList);
    //moveWidgetsAsideAction->setTag(_widgetHolderActionTag);
    //this->runAction(moveWidgetsAsideAction);
}

ax::Vec2 Holder::getShadowSnapPositionFromIndex(Widget* widget, int index)
{
    return getWorldSnapPositionWithOffsetFromIndex(widget, index);
}

ax::Vec2 Holder::getWorldSnapPositionWithOffsetFromIndex(Widget* widget, int index)
{
    auto snapPosition             = convertIndexToSnapPosition(index);
    auto snapPositionWithOffset   = widget->getPositionOffsetByDirection(snapPosition, _spreadDirection);
    auto snapPositionInWorldSpace = this->convertToWorldSpace(snapPositionWithOffset);
    return snapPositionInWorldSpace;
}

Vec2 Holder::convertIndexToSnapPosition(int index, bool worldSpace)
{
    auto size = this->getContentSize();

    // Set up the offset
    if (_spreadDirection == Vec2::UNIT_X)
    {
        // Spread to right
        _dropOffset = Vec2(0, size.height / 2);
    }
    else if (_spreadDirection == -Vec2::UNIT_X)
    {
        // Spread to left
        _dropOffset = Vec2(size.width, size.height / 2);
    }
    else if (_spreadDirection == Vec2::UNIT_Y)
    {
        // Spread to up
        _dropOffset = Vec2(size.width / 2, 0);
    }
    else if (_spreadDirection == -Vec2::UNIT_Y)
    {
        // Spread to bottom
        _dropOffset = Vec2(size.width / 2, size.height);
    }
    else if (_spreadDirection == Vec2::ZERO)
    {
        _dropOffset = size / 2;
    }

    const float offset = 50.f;
    _stackOffset       = _spreadDirection * offset;
    auto nodeSnapPoint = _dropOffset + _stackOffset * index;
    return worldSpace ? this->convertToWorldSpace(nodeSnapPoint) : nodeSnapPoint;
       
}

float Holder::childrenRotation(Widget* widget)
{
    if (_rotateToFit < 0)
    {
        return this->getRotation();
    }
    else if (_rotateToFit > 360)
    {
        return widget->getRotation();
    }
    else
    {
        return _rotateToFit;
    }

    return 0.0f;
}

int Holder::getMinOrder()
{
    return _layerManager->getObjectLayerCount() - _children.size() - _hoverOnWidgets.size();
}
