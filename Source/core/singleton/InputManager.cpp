#include "pch.h"
#include "InputManager.h"

#include "ImGui/ImGuiPresenter.h"

#include "core/const/GameConstants.h"
#include "utils/helper.h"
#include "utils/ScreenHelper.h"

#include "core/event/EventMode.h"
#include "core/event/EventListenerMode.h"
#include "core/object/Widget.h"
#include "core/object/Holder.h"
#include "core/object/Pile.h"

#include "core/ui/ContextMenu.h"

#include "LayerManager.h"


USING_NS_AX_EXT;
using namespace ax;
using namespace std;
using namespace constant;

using namespace helper;

InputManager* InputManager::_instance = nullptr;

InputManager::InputManager()
{
    _startPoint = Vec2::ZERO;

    _mouseAfterListener = ax::EventListenerMouse::create();
    _mouseAfterListener->onMouseDown = AX_CALLBACK_1(InputManager::onMouseDownAfter, this);
    _mouseAfterListener->onMouseMove = AX_CALLBACK_1(InputManager::onMouseMoveAfter, this);
    _mouseAfterListener->onMouseUp = AX_CALLBACK_1(InputManager::onMouseUp, this);
    _mouseAfterListener->onMouseScroll = AX_CALLBACK_1(InputManager::onMouseScroll, this);
    _eventDispatcher->addEventListenerWithFixedPriority(_mouseAfterListener, 1);  // get called after scene graph


    _mouseBeforeListener = ax::EventListenerMouse::create();
    _mouseBeforeListener->onMouseDown = AX_CALLBACK_1(InputManager::onMouseDownBefore, this);
    _mouseBeforeListener->onMouseMove  = AX_CALLBACK_1(InputManager::onMouseMoveBefore, this);
    _eventDispatcher->addEventListenerWithFixedPriority(_mouseBeforeListener, -1);  // get called before scene graph

    _keyboardListener = ax::EventListenerKeyboard::create();
    _keyboardListener->onKeyPressed = AX_CALLBACK_2(InputManager::onKeyPressed, this);
    _keyboardListener->onKeyReleased = AX_CALLBACK_2(InputManager::onKeyReleased, this);
    _eventDispatcher->addEventListenerWithFixedPriority(_keyboardListener, 1);

    _modeListener = EventListenerMode::create();
    _modeListener->onModeChanged = AX_CALLBACK_1(InputManager::onModeChanged, this);
    _eventDispatcher->addEventListenerWithFixedPriority(_modeListener, 1);

    _layerManager = LayerManager::getInstance();

    _drawNode = ax::DrawNode::create();
    _drawNode->setVisible(false);
    this->addChild(_drawNode);

}

InputManager* InputManager::getInstance()
{
    if (_instance == nullptr)
    {
        _instance = new InputManager();
    }
    return _instance;
}

void InputManager::destroyInstance()
{
    if (_instance)
    {
        _instance->removeFromParentAndCleanup(true);
        AX_SAFE_DELETE(_instance);
    }   
}

bool InputManager::onMouseDownBefore(Event* event)
{
    auto mouseEvent = static_cast<ax::EventMouse*>(event);
    auto mousePos = ScreenHelper::convertScreenPositionToWorld(ax::Vec2(mouseEvent->getCursorX(), mouseEvent->getCursorY()));

    if (mouseEvent->getMouseButton() == ax::EventMouse::MouseButton::BUTTON_RIGHT)
    {
        // Right click, show context menu
        _rightMouseDown = true;
    }

    return false;
}

bool InputManager::onMouseDownAfter(Event* event)
{
    // no widget got clicked
    auto mouseEvent = static_cast<ax::EventMouse*>(event);

    bool isRightClick = mouseEvent->getMouseButton() == ax::EventMouse::MouseButton::BUTTON_RIGHT;

    auto mousePos = ScreenHelper::convertScreenPositionToWorld(ax::Vec2(mouseEvent->getCursorX(), mouseEvent->getCursorY()));

    _justClickedInsideWidget = false;

    if (_dragging || isRightClick)
    {
        return false;
    }

    // Force clear or else pile selected effect wont be clear
    clearSelectedWidgets();
    if (_canRubberband)
        startRubberBandSelection(mousePos); //Also help clear selected widget

    return false;
}

bool InputManager::onMouseMoveBefore(Event* event)
{
    auto mouseEvent = static_cast<ax::EventMouse*>(event);
    auto mousePos = ScreenHelper::convertScreenPositionToWorld(ax::Vec2(mouseEvent->getCursorX(), mouseEvent->getCursorY()));

    if (_justClickedInsideWidget && !_rightMouseDown)
    {
        // Mouse moved before up so it is a drag
        // Does not work if right mouse is down
        startDragging();
        _justClickedInsideWidget = false;
    }

    if (isDragging())
    {
        updateDragging(mousePos);
    }

    if (isRubberBanding())
    {
        updateRubberBandSelection(mousePos);
    }

    if (isScaling())
    {
        updateScaling(mousePos);
    }

    if(isRotating())
    {
        updateRotating(mousePos);
    }
    
    _mousePreviousPosition = mousePos;

    return false;
}

bool InputManager::onMouseMoveAfter(Event* event) {
    // Not swallowed, mean hovering over nothing
    if (_hoveringWidget != nullptr)
    {
        if (!_selectedWidgets.contains(_hoveringWidget))
            _hoveringWidget->clearHoverEffect();
        _eventDispatcher->dispatchCustomEvent("on_widget_stop_hover", static_cast<void*>(_hoveringWidget));
        _hoveringWidget = nullptr;
    }
    return false;
}

bool InputManager::onMouseUp(Event* event)
{
    auto mouseEvent = static_cast<ax::EventMouse*>(event);

    bool isRightClick = mouseEvent->getMouseButton() == ax::EventMouse::MouseButton::BUTTON_RIGHT;

    auto mousePos = ScreenHelper::convertScreenPositionToWorld(ax::Vec2(mouseEvent->getCursorX(), mouseEvent->getCursorY()));
    
    endRubberBandSelection(mousePos);
    endDragging();
    endScaling();
    endRotating();

    if (_justClickedInsideWidget && !isRightClick)
    {
        _justClickedInsideWidget = false;
        clickOnSelectedWidgets();
    }

    if (isRightClick)
    {
        justRightClicked();
    }

    endClickEffect();
    _rightMouseDown = false;
    _justClickedInsideWidget = false;
    return false;
}

bool InputManager::onMouseScroll(ax::Event* event) {
    auto mouseEvent = static_cast<ax::EventMouse*>(event);

    //Mouse position on screen
    auto mouseScreenPos = ax::Vec2(mouseEvent->getCursorX(), mouseEvent->getCursorY());
    auto previousMouseWorldPos = ScreenHelper::convertScreenPositionToWorld(mouseScreenPos);
    Vec2 midScreen  = Director::getInstance()->getVisibleSize() / 2; // Original camera position
    float zoomValue = mouseEvent->getScrollY() * 0.02f;
    
    auto camera = this->getScene()->getDefaultCamera();
    float currentZoomFactor = camera->getZoom();

    // Zoom factor in range of 0.02f to 1.f
    camera->setZoom(min(max(currentZoomFactor + zoomValue, 0.02f), 1.f));

    auto mouseWorldPos = ScreenHelper::convertScreenPositionToWorld(mouseScreenPos);
    Vec2 fixedPointOffset = previousMouseWorldPos - mouseWorldPos;

    //Smoothly bring camera back to original position with proportion reasoning
    Vec2 offsetToCameraOriginalPosition = (midScreen - camera->getPosition()) * zoomValue / (1 - currentZoomFactor);

    if (zoomValue > 0.f && currentZoomFactor < 1.f)
    {
        // If original zoom factor then camera should capture the entire original screen
        camera->setPosition(camera->getPosition() + offsetToCameraOriginalPosition);
    }
    else if (zoomValue < 0.f)
    {
        // Zoom toward the point mouse hover on
        camera->setPosition(camera->getPosition() + fixedPointOffset);
    }

    return false;
}


bool InputManager::onKeyPressed(EventKeyboard::KeyCode keyCode, Event* event)
{
    _pressingKeys.insert(keyCode);
 
    return false;
}

bool InputManager::onKeyReleased(EventKeyboard::KeyCode keyCode, Event* event)
{
    _pressingKeys.erase(keyCode);
    return false;
}

bool InputManager::onModeChanged(EventMode* eventMode)
{
    Mode newMode = eventMode->getMode();
    _justClickedInsideWidget = false;
    _dragging                = false;
    _scaling                 = false;
    _rotating                = false;
    _rubberBanding           = false;
    clearSelectedWidgets();
    if (newMode == Mode::EDIT)
    {
        _canDrag         = true;
        _canScale        = true;
        _canRotate       = true;
        _canRubberband   = true;
        _toggleSelection = false;
        _dragEmphasisEffect = false;
        _dragMoveWidgetsToFront = false;
    }
    else if (newMode == Mode::PLAY)
    {
        _canDrag         = true;
        _canScale        = false;
        _canRotate       = true;
        _canRubberband   = false;
        _toggleSelection = false;
        _dragEmphasisEffect = true;
        _dragMoveWidgetsToFront = true;
    }
    else if (newMode == Mode::SELECT)
    {
        _canDrag         = false;
        _canScale        = false;
        _canRotate       = false;
        _canRubberband   = false;
        _toggleSelection = true;
        _canEnlarge      = false;
    }
    return false;
}

void InputManager::startRubberBandSelection(const Vec2& startPoint) {
    if (!_canRubberband)
        return;

    _rubberBanding = true;
    _startPoint    = startPoint;
    _selectedWidgets.clear();   
    _drawNode->clear();
    _drawNode->setVisible(true);
    _drawNode->drawRect(_startPoint, _startPoint, Color4F::BLUE);
}

void InputManager::endRubberBandSelection(const Vec2& endPoint) {
    _rubberBanding = false;
    _drawNode->clear();
    _drawNode->setVisible(false);
}

void InputManager::updateRubberBandSelection(const Vec2& mousePosition) {
    if (!_canRubberband || !_rubberBanding)
        return;

    _drawNode->clear();
    _drawNode->drawRect(_startPoint, mousePosition, Color4F::BLUE);
}

void InputManager::startDragging() {
    if (!_canDrag)
        return;
    for (auto widget : _selectedWidgets)
    {
        widget->stopActionByTag(constant::ActionTag::WIDGET_ROTATION);
    }

    auto selectedWidgets = getSortedSelectedWidgets();
    
    _dragging = true;

    Vector<Widget*> willAddToDraggingList;
    for (auto widget : _selectedWidgets)
    {
        // If selected is not draggable then dont
        if (widget->isDraggable())
        {
            willAddToDraggingList.pushBack(widget);
        }
    }

    // Propagate to undragged children so all will be dragged
    while (!willAddToDraggingList.empty())
    {
        Vector<Widget*> tempList;
        for (auto widget : willAddToDraggingList)
        {
            _draggingWidgets.pushBack(widget);
            tempList.pushBack(widget);
        }
        willAddToDraggingList.clear();

        for (auto widget : tempList)
        {
            auto& widgetChildren = widget->getWidgetChildren();
            for (auto& child : widgetChildren)
                if (!_draggingWidgets.contains(child) && child->isDraggable())
                    willAddToDraggingList.pushBack(child);
        }
    }

    // Because all pile children added to dragging list, we can safly bring it to pile list
    for (auto it = _draggingWidgets.begin(); it != _draggingWidgets.end();)
    {
        auto widget = *it;

        if (dynamic_cast<Pile*>(widget) != nullptr)
        {
            _draggingPiles.pushBack(static_cast<Pile*>(widget));
            it = _draggingWidgets.erase(it);
        }
        else
        {
            ++it;
        }
    }

    // If all children of a pile are dragged, then that mean the pile is being dragged
    map<Pile*, Vector<Widget*>> pileChildCount;
    for (auto widget : _draggingWidgets)
    {
        auto pile = widget->getPileParent();
        if (pile)
        {
            pileChildCount[pile].pushBack(widget);
        }
    }

    // If pile children count == actual widget dragged
    for (auto& [pile, draggedChildren] : pileChildCount)
    {
        if (draggedChildren.size() == pile->getWidgetChildren().size() )
        {
            if (!_draggingPiles.contains(pile))
                _draggingPiles.pushBack(pile);
        }
        else
        {
            pile->removeWidgetsChildren(draggedChildren);
            // For each pile the only got drag a portion then it will be split
            _draggingPiles.pushBack(Pile::newPile(draggedChildren));

        }
    }

    for (auto widget : _draggingWidgets)
    {
        if (_dragMoveWidgetsToFront)
            _layerManager->moveWidgetToFront(widget);
    }
    
    // Mark widget and pile is being drag
    for (auto widget : _draggingWidgets)
    {
        widget->setDragging(true);
    }
    for (auto pile : _draggingPiles)
    {
        pile->setDragging(true);
    }
}

void InputManager::endDragging() {
    if (!_dragging)
        return;
    _dragging = false;

    for (auto widget : _draggingWidgets)
    {
        widget->setDragging(false);
    }
    for (auto pile : _draggingPiles)
    {
        pile->setDragging(false);
    }

    _draggingWidgets.clear();
    _draggingPiles.clear();
}

void InputManager::updateDragging(const Vec2& mousePosition) {
    if (!_canDrag || !_dragging)
        return;

    // Move every selected widget by the delta of the mouse movement
    Vec2 delta = mousePosition - _mousePreviousPosition;
    for (auto widget : _draggingWidgets)
    {
        // If selected is not draggable then dont
        if (widget->isDraggable())
        {
            widget->drag(delta);
        }
    }
    for (auto pile : _draggingPiles)
    {
        if (pile->isDraggable())
        {
            pile->drag(delta);
        } 
    }
}

void InputManager::dragTo(Widget* widget, Vec2 position)
{
    auto widgets = Vector<Widget*>();
    widgets.pushBack(widget);
    dragTo(widgets, position);
}

void InputManager::dragTo(Vector<Widget*>& widgets, Vec2 position)
{
    // A force drag that simulate normal drag algorithm
    // Use in case of setting position not through normal mouse input (like online)

    // Only care for pile because client have to handle pile themselves
    //map<Pile*, Vector<Widget*>> pileChildCount;
    //for (auto widget : widgets)
    //{
    //    auto pile = widget->getPileParent();
    //    if (pile)
    //    {
    //        pileChildCount[pile].pushBack(widget);
    //    }
    //}

    //// If pile children count == actual widget dragged
    //for (auto& [pile, draggedChildren] : pileChildCount)
    //{
    //    if (draggedChildren.size() == pile->getWidgetChildren().size())
    //    {
    //        _draggingPiles.pushBack(pile);
    //    }
    //    else
    //    {
    //        // For each pile the only got drag a portion then it will be split
    //        _draggingPiles.pushBack(Pile::newPile(draggedChildren));
    //    }
    //}


    // Ignore all previous comment, currently this is just for bringing pile with the widget assume single pile
    for (auto widget : widgets)
    {
        auto pile = widget->getPileParent();
        if (pile)
            pile->setPosition(position + widget->getContentSize() / 2 * Vec2(-1, 1));
        widget->setPosition(position);
    }
}

void InputManager::startScaling(const Vec2& normalizedBorderPoint) {
    if (!_canScale)
        return;

    auto selectedAloneWidget = getSelectedAloneWidget();

    AXASSERT(selectedAloneWidget != nullptr, "Scaling widget is null");
    _scaling = true;
    _normalizedBorderPoint = normalizedBorderPoint;
    _previousAnchorPoint   = selectedAloneWidget->getAnchorPoint();
    //_scalingWidget->setAnchorPoint(Vec2(1, 1) - _normalizedBorderPoint); // Set anchor point to the opposite of the border point

    setNodeAnchorPointPreservePosition(selectedAloneWidget, Vec2(1, 1) - _normalizedBorderPoint);

    // Because setting anchor point will change the position of the widget (visually), we need to adjust
    //_scalingWidget->setPosition(_scalingWidget->getPosition() - (_normalizedBorderPoint - _previousAnchorPoint) * _scalingWidget->getContentSize());
}

void InputManager::endScaling() {
    if (!_scaling)
        return;
    _scaling = false;
    setNodeAnchorPointPreservePosition(getSelectedAloneWidget(), _previousAnchorPoint);
    //_selectedAloneWidget = nullptr;
}

void InputManager::updateScaling(const Vec2& mousePosition) {
    if (!_canScale || !_scaling)
        return;
    auto selectedAloneWidget           = getSelectedAloneWidget();

    Size size                          = selectedAloneWidget->getContentSize();
    float width                        = selectedAloneWidget->getContentSize().width;
    float height                       = selectedAloneWidget->getContentSize().height;
    Vec2 anchorPoint                   = selectedAloneWidget->getAnchorPoint();
    Vec2 anchorPointInPoints           = selectedAloneWidget->getAnchorPointInPoints();
    Vec2 worldAnchorPoint              = selectedAloneWidget->convertToWorldSpace(anchorPointInPoints);

    Vec2 opositeAnchorPoint = Vec2(1, 1) - _normalizedBorderPoint;
    Vec2 normalizedBorderPointInPoints = _normalizedBorderPoint * size;

    // Get the line passing through the diagonal
    // Scaling with ratio means the mouse position projected perpendicular to the diagonal line
    Vec2 pointA   = selectedAloneWidget->convertToWorldSpace(opositeAnchorPoint * size);
    Vec2 pointB   = selectedAloneWidget->convertToWorldSpace(_normalizedBorderPoint * size);
    Vec2 vectorAB = pointB - pointA;
    Vec3 line   = getLineEquationFromTwoPoints(pointA, pointB);

    Vec2 perpendicularIntersectedPoint = getSolutionForLineIntersection(
        line, Vec3(vectorAB.x, vectorAB.y, -(vectorAB.x * mousePosition.x + vectorAB.y * mousePosition.y))
    );
    Vec2 perpendicularIntersectedPointInNodeSpace =
        selectedAloneWidget->convertToNodeSpace(perpendicularIntersectedPoint);

    Vec2 delta = perpendicularIntersectedPointInNodeSpace - normalizedBorderPointInPoints;
    selectedAloneWidget->convertToNodeSpace(delta);

    delta = Vec2(delta.x, delta.y);

    if (anchorPoint.x > 0.5f)
    {
        delta.x = -delta.x;
    }
    if (anchorPoint.y > 0.5f)
    {
        delta.y = -delta.y;
    }
    selectedAloneWidget->setContentSize(Size(width, height) + delta);
    
}

void InputManager::startRotating() {
    if (!_canRotate)
        return;
    auto selectedAloneWidget = getSelectedAloneWidget();

    selectedAloneWidget->stopAllActions();
    _rotating = true;
    _previousAnchorPoint = selectedAloneWidget->getAnchorPoint();
    setNodeAnchorPointPreservePosition(selectedAloneWidget, Vec2(0.5f, 0.5f));
}

void InputManager::endRotating() {
    if (!_rotating)
        return;
    _rotating = false;
    auto selectedAloneWidget = getSelectedAloneWidget();
    setNodeAnchorPointPreservePosition(selectedAloneWidget, _previousAnchorPoint);
    selectedAloneWidget->rotateToNeareastAllowedRotation();

}

void InputManager::updateRotating(const Vec2& mousePosition) {
    if (!_canRotate || !_rotating)
        return;
    auto selectedAloneWidget = getSelectedAloneWidget();

    // anchor should be in the center
    Vec2 widgetCenter                     = selectedAloneWidget->getAnchorPointInPoints();
    Vec2 mousePositionInNodeSpace         = selectedAloneWidget->convertToNodeSpace(mousePosition);
    Vec2 previousMousePositionInNodeSpace = selectedAloneWidget->convertToNodeSpace(_mousePreviousPosition);

    Vec2 vectorA = mousePositionInNodeSpace - widgetCenter;
    Vec2 vectorB = previousMousePositionInNodeSpace - widgetCenter;

    float offsetAngleinRad = vectorA.getAngle(vectorB);
    float offsetAngleinDeg = AX_RADIANS_TO_DEGREES(offsetAngleinRad);

    selectedAloneWidget->setRotation(selectedAloneWidget->getRotation() + offsetAngleinDeg);
}

void InputManager::startClickEffect() {
    for (auto widget : _selectedWidgets)
    {
        if (_dragEmphasisEffect)
            widget->drawEmphasisEffect();
        else
            widget->drawTransparentEffect();
    }
}

void InputManager::endClickEffect()
{
    for (auto widget : _selectedWidgets)
    {
        if (_dragEmphasisEffect)
            widget->clearEmphasisEffect();
        else
            widget->clearTransparentEffect();
        widget->rotateToNeareastAllowedRotation();
    }
}

bool InputManager::isWidgetIntersectingRubberBand(Widget* widget) {
    if (!isRubberBanding())
        return false;

    auto widgetBox = widget->getWorldBoundingBox();
    auto rubberBandBox = getRectFromPoints(_startPoint, _mousePreviousPosition);

    bool isIntersecting = widgetBox.intersectsRect(rubberBandBox);

    if (isIntersecting)
    {
        addSelectedWidget(widget);
    }
    else
    {
        removeSelectedWidget(widget);
    }

    return isIntersecting;
}

bool InputManager::isWidgetSelected(Widget* widget)
{
    return _selectedWidgets.find(widget) != _selectedWidgets.end();
}

void InputManager::addSelectedWidget(Widget* widget)
{
    if (!_selectedWidgets.contains(widget))
        _selectedWidgets.pushBack(widget);
    widget->drawSelectedEffect();
    checkAloneWidget();
}

void InputManager::removeSelectedWidget(Widget* widget)
{
    // This is the only place where we clear the visuals of a widget when it is deselected
    widget->clearEffect();
    _selectedWidgets.eraseObject(widget, true);
    checkAloneWidget();
}

void InputManager::checkAloneWidget()
{
    auto selectedAloneWidget = getSelectedAloneWidget();

    if (selectedAloneWidget)
    {
        selectedAloneWidget->drawModifyTransformEffect();
    }
    else
    {
        for (auto widget : _selectedWidgets)
        {
            widget->clearModifyTransformEffect();
        }
    }
}

void InputManager::clearSelectedWidgets()
{
    for (auto widget : _selectedWidgets)
    {
        widget->clearEffect();
    }
    _selectedWidgets.clear();
}


std::vector<Widget*> InputManager::getSortedSelectedWidgets()
{
    auto sorted = std::vector<Widget*>(_selectedWidgets.begin(), _selectedWidgets.end());
    std::sort(sorted.begin(), sorted.end(),
              [](Widget* a, Widget* b) { return a->getLocalZOrder() < b->getLocalZOrder(); });
    return sorted;
}

void InputManager::clickOnSelectedWidgets() {
    for (auto widget : _selectedWidgets)
    {
        widget->clickEffect();
    }
}

void InputManager::justMouseDownInsideWidget(Widget* widget)
{
    _justClickedInsideWidget = true;
    // If click on the same set of selected widgets
    // Then we can drag all
    // Else this is the new selected widget

    bool isShiftPressed = _pressingKeys.find(EventKeyboard::KeyCode::KEY_SHIFT) != _pressingKeys.end();

    if (isShiftPressed && !_rightMouseDown)
    {
        // If shift is pressed then click effect will not be activated
        _justClickedInsideWidget = false;
        startDragging();
    }

    bool widgetSelected = isWidgetSelected(widget);
    if ((_toggleSelection || isShiftPressed) && widgetSelected)
    {
        removeSelectedWidget(widget);
    }
    else if ((_toggleSelection || isShiftPressed) && !widgetSelected)
    {
        addSelectedWidget(widget);
    }
    else if (!widgetSelected)
    {
        clearSelectedWidgets();
        addSelectedWidget(widget);
    }

    startClickEffect();
}

void InputManager::justDraggedWidget(Widget* widget) {}

bool InputManager::justClickedOnWidgetBorder(Widget* widget, Vec2 normalizedBorderPoint) {
    // Widget must be selected to scale it
    if (!_selectedWidgets.contains(widget))
        return false;
    // Currently we only support scaling one widget at a time
    if (_selectedWidgets.size() != 1)
        return false;

    startScaling(normalizedBorderPoint);
    return true;
}

bool InputManager::justClickedOnWidgetCircle(Widget* widget)
{
    // Widget must be selected to scale it
    if (_selectedWidgets.find(widget) == _selectedWidgets.end())
        return false;
    // Currently we only support scaling one widget at a time
    if (_selectedWidgets.size() != 1)
        return false;

    startRotating();
    return true;
}

void InputManager::hoveringInsideWidget(Widget* widget)
{
    if (_hoveringWidget == widget)
        return;

    // Hover event for enlargement

    if (_hoveringWidget != nullptr)
    {
        _eventDispatcher->dispatchCustomEvent("on_widget_stop_hover", static_cast<void*>(_hoveringWidget));
        _hoveringWidget->clearHoverEffect();
    }
    _hoveringWidget = widget;
    _hoveringWidget->drawHoverEffect();

    _eventDispatcher->dispatchCustomEvent("on_widget_hover", static_cast<void*>(widget));
}

void InputManager::justRightClicked() {
    ContextMenu::getInstance()->justRightClicked();
}

Widget* InputManager::getSelectedAloneWidget() const
{
    if (_selectedWidgets.size() != 1)
        return nullptr;
    return _selectedWidgets.at(0);
}
