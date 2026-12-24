#include "pch.h"
#include "Widget.h"

#include "utils/helper.h"  
#include "utils/ScreenHelper.h"
#include "utils/Collision.h"

#include "core/const/GameConstants.h" 
#include "core/object/Holder.h" 
#include "core/object/Pile.h" 

#include "core/singleton/InputManager.h"
#include "core/singleton/LayerManager.h"
#include "core/singleton/ModeManager.h"

#include "core/model/DefaultModel.h"
#include "core/model/WidgetModel.h"
 
USING_NS_AX_EXT;
using namespace helper;
using namespace ax;
using namespace std;

int Widget::_count = 0;

Widget* Widget::create()
{
    Widget* widget = new (std::nothrow) Widget();
    if (widget && widget->init())
    {
        widget->autorelease();
        return widget;
    }
    AX_SAFE_DELETE(widget); 
    return nullptr;
}

WidgetModel Widget::getLoadedModel()
{
    WidgetModel constructModel;

    constructModel.id = getId();

    // Transform
    constructModel.x            = _position.x;
    constructModel.y            = _position.y;
    constructModel.z            = _localZOrder;
    constructModel.width        = _contentSize.width;
    constructModel.height       = _contentSize.height;
    constructModel.rotation     = _rotationX;
    constructModel.enlargeRatio = _enlargeRatio;

    // Face
    constructModel.faceImageLinkList = _faceImageLinkList;
    constructModel.activeFace        = _activeFace;
    constructModel.faceCycle         = _faceCycle;

    // Rotation
    constructModel.allowedRotation = _allowedRotation;

    // Click & Drag
    constructModel.clickable = _clickable;
    constructModel.draggable = _draggable;
    constructModel.rotatable = _rotatable;
    constructModel.scalable  = _scalable;

    // Hierarchy
    for (auto child : _children)
    {
        constructModel.children.push_back(child->getId());
    }

    constructModel.holderParent = _holderParent ? _holderParent->getId() : "";
    constructModel.pileParent   = _pileParent ? _pileParent->getId() : "";

    return constructModel;
}

void Widget::constructFieldFromDocument(rapidjson::Document& doc)
{
    WidgetModel constructModel;
    constructModel.deserialize(doc);

    _id = constructModel.id;

    // Transform
    setPosition(constructModel.x, constructModel.y);
    setContentSize(Vec2(constructModel.width, constructModel.height));
    setRotation(constructModel.rotation);
    _enlargeRatio = constructModel.enlargeRatio;

    // Face
    for (auto face : constructModel.faceImageLinkList)
    {
        addFace(face);
    }
    _activeFace        = constructModel.activeFace;
    _faceCycle         = constructModel.faceCycle;

    // Rotation
    _allowedRotation = constructModel.allowedRotation;

    // Click & Drag
    _clickable = constructModel.clickable;
    _draggable = constructModel.draggable;
    _rotatable = constructModel.rotatable;
    _scalable  = constructModel.scalable;

    addToLayer();
}

void Widget::constructRelationFromDocument(rapidjson::Document& doc)
{
    // Hierarchy
    // Expect all widget have been created
    WidgetModel relationModel;
    relationModel.deserialize(doc);

    for (auto strId : relationModel.children)
    {
        _children.pushBack(_layerManager->getWidgetFromID(strId));
    }
    if (!relationModel.holderParent.empty())
        // The id must be holder
        _holderParent = static_cast<Holder*>(_layerManager->getWidgetFromID(relationModel.holderParent));

    if (!relationModel.pileParent.empty())
        // The id must be pile
        _pileParent = static_cast<Pile*>(_layerManager->getWidgetFromID(relationModel.pileParent));
}

rapidjson::Document Widget::getDocument()
{
    return getLoadedModel().getParsedDocument();
}

rapidjson::Value Widget::getValue(Document::AllocatorType& alloc)
{
    return getLoadedModel().getValue(alloc);
}

std::string Widget::getJsonString()
{
    return getLoadedModel().getSerializeString();
}

// The layer that widget get added to is deterministic
void Widget::addToLayer()
{
    _layerManager->addWidgetToObjectLayer(this);
}

bool Widget::init()
{
    if (!Node::init())
    {
        return false;
    }  

    _mouseListener = ax::EventListenerMouse::create();
    _mouseListener->onMouseDown = AX_CALLBACK_1(Widget::onMouseDown, this);
    _mouseListener->onMouseMove = AX_CALLBACK_1(Widget::onMouseMove, this);
    _mouseListener->setSwallowMouse(true);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(_mouseListener, this);

    // Set up shadow for holder
    _shadow = Sprite::create();
    _shadow->setVisible(false);
    // Turn dark
    _shadow->setColor(Color3B::BLACK);
    _shadow->setOpacity(128);

    setUpMainVisual();  //Before effect
    setUpInteractEffect();

    scheduleUpdate();

    _inspectorData = createInspectorData();

    _id = getType() + to_string((_count++));
    this->setName(getId());

    _faceCycle = 1;

    // Shadow is behind widget but in front of every previous widget
    _shadow->setLocalZOrder(-1);
    this->addChild(_shadow);

    _inputManager = InputManager::getInstance();
    _layerManager = LayerManager::getInstance();

    // Pilable widget automatically have pile of itself
    if (isPilable())
    {
        _pileParent = Pile::create();
        _pileParent->addToLayer();
        // assume same world space
        _pileParent->setPosition(this->getPosition());
        _pileParent->addWidgetChildren(this);
        
    }

    return true;
}

Widget* Widget::clone() const
{
    Widget* widget = Widget::create();
    widget->setContentSize(this->getContentSize());
    widget->setPosition(this->getPosition() + ax::Vec2(30, -30));
    widget->setScale(this->getScale());
    widget->setRotation(this->getRotation());
    return widget;
}

void Widget::deleteFromAll()
{
    // TODO: implent widget vector that track all reference
    // Then at the end of frame check if widget is marked then call total removal
   
    //Temp
    removeFromParentAndCleanup(true);
}

void Widget::update(float delta) {
    // Rubberband is mouse input, so only check when visible
    if (isVisible())
    {
        _inputManager->isWidgetIntersectingRubberBand(this);
    }

    // Always check to find it holder parent, but the logic is on holder
    _holderParent = _layerManager->findHoveredOnHolder(this);
}

void Widget::setContentSize(const ax::Size& contentSize) {
    Node::setContentSize(contentSize);
    if (_image) {
        _image->setContentSize(contentSize);
        _shadow->setContentSize(contentSize);
    }
}

void Widget::setDefaultContentSize(const ax::Size& contentSize)
{
    auto orignalAnchor = this->getAnchorPoint();
    setNodeAnchorPointPreservePosition(this, Vec2::ANCHOR_TOP_LEFT);
    setContentSize(contentSize);
    setNodeAnchorPointPreservePosition(this, orignalAnchor);
}

void Widget::setUpInteractEffect()
{
    this->setAnchorPoint(Vec2(0.5f, 0.5f));

    _hoverVisual = ax::DrawNode::create();
    _hoverVisual->properties.setDrawOrder(true);
    this->addChild(_hoverVisual);

    _selectedVisual = ax::DrawNode::create();
    _selectedVisual->properties.setDrawOrder(true);
    this->addChild(_selectedVisual);

    _scalableBorderVisual = ax::DrawNode::create();
    _scalableBorderVisual->properties.setDrawOrder(true);
    this->addChild(_scalableBorderVisual);

    _rotatableCircleVisual = ax::DrawNode::create();
    _rotatableCircleVisual->properties.setDrawOrder(true);
    this->addChild(_rotatableCircleVisual);

    // Allow changing opacity and will affect children
    setCascadeOpacityEnabled(true);
}

void Widget::setUpMainVisual() {
    _drawNodeVisual = ax::DrawNode::create();
    _drawNodeVisual->properties.setDrawOrder(true);
    this->addChild(_drawNodeVisual);

    //_image = Sprite::create("virtualtabletop assets/cards-default/1B.svg");
    _image = Sprite::create();
    this->addChild(_image);

    schedule([this](float delta) {
        _drawNodeVisual->clear();
        _drawNodeVisual->drawRect(ax::Vec2(0, 0), this->getContentSize(), ax::Color4F::BLACK, 1.f);
        _drawNodeVisual->drawDot(this->getAnchorPointInPoints(), 1.f, ax::Color4F::RED);
    }, getId() + "_visual");
}

bool Widget::onMouseDown(ax::Event* event)
{
    EventMouse* e = static_cast<ax::EventMouse*>(event);

    bool isRightMouseButton = e->getMouseButton() == ax::EventMouse::MouseButton::BUTTON_RIGHT;
    
    auto mousePos = ScreenHelper::convertScreenPositionToWorld(ax::Vec2(e->getCursorX(), e->getCursorY()));

    // If click on border and in select mode alone then drag
    auto borderPos = isPointOnBorder(mousePos, 10);
    if (!isRightMouseButton && borderPos != BorderPosition::NONE)
    {
        if(_inputManager->justClickedOnWidgetBorder(this, _borderPointsNormalized[borderPos]))
            return true;
    }

    // If click on rotatable circle and in select mode alone then rotate
    if (!isRightMouseButton && isPointOnRotatableCircle(mousePos, 10))
    {
        if (_inputManager->justClickedOnWidgetCircle(this))
            return true;
    }

    //if (isWorldPositionInNode(this, mousePos))  // containPoint(this,mousePos))
    //if (Collision::overlap(this, mousePos))
    if (this->hitTest(mousePos))
    {
        //AXLOGD("Widget clicked");
        _inputManager->justMouseDownInsideWidget(this);
        return true;  // Event swallowed
    }
    return false;  // Propagate to other listeners
}

bool Widget::onMouseMove(ax::Event* event)
{
    ax::EventMouse* e = static_cast<ax::EventMouse*>(event);
    auto mousePos     = ScreenHelper::convertScreenPositionToWorld(ax::Vec2(e->getCursorX(), e->getCursorY()));
    if (Collision::overlap(this, mousePos))  // containPoint(this,mousePos))
    {
        _inputManager->hoveringInsideWidget(this);
        return true;  // Event swallowed
    }
    return false;  // Propagate to other listeners
}

InspectorData Widget::createInspectorData()
{
    InspectorData data;

    data.haveBasicData = true;
    data.position      = &this->_position;
    data.rotation      = &this->_rotationZ_X;
    data.size          = &this->_contentSize;

    data.isAllowClick = &this->_clickable;
    data.isAllowDrag  = &this->_draggable;

    data.allowedRotation       = &this->_allowedRotation;
    data.allowRotationCallback = AX_CALLBACK_1(Widget::addAllowedRotation, this);
    data.notAllowRotationCallback = AX_CALLBACK_1(Widget::removeAllowedRotation, this);

    data.faceCycle = &this->_faceCycle;
    data.enlargeRatio = &this->_enlargeRatio;

    return data;
}

ContextMenuData Widget::createContextMenuData()
{
    ContextMenuData data;
    data.deleteCallback = [this]() {
        this->removeFromParent();
    };
    return data;
}

void Widget::redrawEffect() {
    // if the visual is active then it can be redraw
    if (_hoverVisualActive)
    {
        drawHoverEffect();
    }
    if (_scalableBorderVisualActive)
    {
        drawScalableBorder();
    }
    if (_rotatableCircleVisualActive)
    {
        drawRotatableCircle();
    }
    if (_selectedVisualActive)
    {
        drawSelectedEffect();
    }
}

void Widget::clearEffect() {
    clearHoverEffect();
    clearSelectedEffect();
    clearScalableBorder();
    clearRotatableCircle();
}

void Widget::drawModifyTransformEffect()
{
    drawScalableBorder();
    drawRotatableCircle();
}

void Widget::clearModifyTransformEffect()
{
    clearScalableBorder();
    clearRotatableCircle();
}

void Widget::drawHoverEffect()
{
    if (_hoverVisual == nullptr)
        return;
    _hoverVisualActive = true;
    _hoverVisual->clear();
    Vec2 offset = Vec2(2.f, 2.f);
    _hoverVisual->drawRect(-offset, this->getContentSize() + offset, ax::Color4F::ORANGE, 2.f);
}

void Widget::clearHoverEffect()
{
    if (_hoverVisual == nullptr)
        return;
    _hoverVisualActive = false;
    _hoverVisual->clear();
}

void Widget::drawSelectedEffect() {
    if (_selectedVisual == nullptr)
        return;
    _selectedVisualActive = true;
    _selectedVisual->clear();
    Vec2 offset = Vec2(2.f, 2.f);
    _selectedVisual->drawRect(-offset, this->getContentSize() + offset, ax::Color4F::RED, 2.f);
}

void Widget::clearSelectedEffect() {
    if (_selectedVisual == nullptr)
        return;
    _selectedVisualActive = false;
    _selectedVisual->clear();
}

void Widget::drawScalableBorder() {
    if (_scalableBorderVisual == nullptr)
        return;

    if (ModeManager::currentMode != Mode::EDIT)
        return;

    _scalableBorderVisualActive = true;

    _scalableBorderVisual->clear();

    float offset = 1.f;
    auto bottomLeft   = getBorderPoint(BorderPosition::BOTTOM_LEFT, offset);
    auto bottomRight  = getBorderPoint(BorderPosition::BOTTOM_RIGHT, offset);
    auto topLeft      = getBorderPoint(BorderPosition::TOP_LEFT, offset);
    auto topRight     = getBorderPoint(BorderPosition::TOP_RIGHT, offset);
    auto leftBorder   = getBorderPoint(BorderPosition::LEFT_BORDER, offset);
    auto rightBorder  = getBorderPoint(BorderPosition::RIGHT_BORDER, offset);
    auto topBorder    = getBorderPoint(BorderPosition::TOP_BORDER, offset);
    auto bottomBorder = getBorderPoint(BorderPosition::BOTTOM_BORDER, offset);


    float dotSize = 4.f;
    // Draw a dot in 4 corners
    _scalableBorderVisual->drawDot(bottomLeft, dotSize, ax::Color4F::WHITE);
    _scalableBorderVisual->drawDot(bottomRight, dotSize, ax::Color4F::WHITE);
    _scalableBorderVisual->drawDot(topLeft, dotSize, ax::Color4F::WHITE);
    _scalableBorderVisual->drawDot(topRight, dotSize, ax::Color4F::WHITE);

    // Draw a short line in the middle of each edge
    float lineLength = 5.f;
    const float halfLineLength = lineLength / 2.f;
    float width                = this->getContentSize().width;
    float height               = this->getContentSize().height;
    float centerX              = width / 2.f;
    float centerY              = height / 2.f;
    _scalableBorderVisual->drawLine(leftBorder - Vec2(0, halfLineLength), leftBorder + Vec2(0, halfLineLength),
                                    ax::Color4F::WHITE, 8.f);
    _scalableBorderVisual->drawLine(topBorder - Vec2(halfLineLength, 0), topBorder + Vec2(halfLineLength, 0),
                                    ax::Color4F::WHITE, 8.f);
    _scalableBorderVisual->drawLine(rightBorder - Vec2(0, halfLineLength), rightBorder + Vec2(0, halfLineLength),
                                    ax::Color4F::WHITE, 8.f);
    _scalableBorderVisual->drawLine(bottomBorder - Vec2(halfLineLength, 0), bottomBorder + Vec2(halfLineLength, 0),
                                    ax::Color4F::WHITE, 8.f);
}

void Widget::clearScalableBorder()
{
    if (_scalableBorderVisual == nullptr)
        return;
    _scalableBorderVisualActive = false;
    _scalableBorderVisual->clear();
}

void Widget::drawRotatableCircle() {
    if (_rotatableCircleVisual == nullptr)
        return;
    _rotatableCircleVisualActive = true;

    _rotatableCircleVisual->clear();
    auto circleCenterLocal = _rotatableCirclePosition * Vec2(this->getContentSize().x, 1);
    _rotatableCircleVisual->drawSolidCircle(circleCenterLocal, 10.f, 0.f, 32, ax::Color4F::WHITE);
}
void Widget::clearRotatableCircle() {
    if (_rotatableCircleVisual == nullptr)
        return;
    _rotatableCircleVisualActive = false;
    _rotatableCircleVisual->clear();
}

void Widget::drawEmphasisEffect() {
    auto runningEmphasisAction = this->getActionByTag(constant::ActionTag::WIDGET_DRAG_EMPHASIS);
    if (runningEmphasisAction == nullptr)
    {
        _previousRotation = this->getRotation();
    }
    this->stopActionByTag(constant::ActionTag::WIDGET_DRAG_EMPHASIS);
    auto scaleTo = ax::ScaleTo::create(0.05f, 1.05f, 1.05f);
    auto rotateTo = ax::RotateTo::create(0.05f, _previousRotation + 2.f);
    auto action   = ax::Spawn::create(scaleTo, rotateTo, nullptr);

    action->setTag(constant::ActionTag::WIDGET_DRAG_EMPHASIS);
    this->runAction(action);
}

void Widget::clearEmphasisEffect() {
    // Reset the scale and rotation to their original values
    this->stopActionByTag(constant::ActionTag::WIDGET_ROTATION);
    this->stopActionByTag(constant::ActionTag::WIDGET_DRAG_EMPHASIS);
    if (_previousRotation == this->getRotation())
    {
        // Rotation hasnt change so emphasis havent started
        return;
    }
    auto scaleTo  = ax::ScaleTo::create(0.05f, 1.f, 1.f);
    auto rotateTo = ax::RotateTo::create(0.05f, _previousRotation);
    auto action   = ax::Spawn::create(scaleTo, rotateTo, nullptr);

    action->setTag(constant::ActionTag::WIDGET_DRAG_EMPHASIS);
    this->runAction(action);
}

void Widget::drawTransparentEffect() {
    this->setOpacity(128);  // Set opacity to 50%
}

void Widget::clearTransparentEffect() {
    this->setOpacity(255);  // Set opacity to 100%
}

void Widget::markTransformDirty()
{
    this->_rotationZ_Y = this->_rotationZ_X;
    _transformUpdated = _transformDirty = _inverseDirty = true;
    _anchorPointInPoints.set(_contentSize.width * _anchorPoint.x, _contentSize.height * _anchorPoint.y);
    updateRotationQuat();  // for updating rotation
    redrawEffect();
}

void Widget::addAllowedRotation(int rotation)
{
    if (rotation == 360 || rotation == 0)
    {
        _allowedRotation.insert(0);
        _allowedRotation.insert(-360);
        _allowedRotation.insert(360);
        return;
    }
    _allowedRotation.insert(rotation % 360);
    _allowedRotation.insert(-(360 - (rotation % 360)));
}

void Widget::removeAllowedRotation(int rotation)
{
    if (rotation == 360 || rotation == 0)
    {
        _allowedRotation.erase(0);
        _allowedRotation.erase(-360);
        _allowedRotation.erase(360);
        return;
    }
    _allowedRotation.erase(rotation % 360);
    _allowedRotation.erase(-(360 - (rotation % 360)));
}

void Widget::rotateToNeareastAllowedRotation() {
    if (_allowedRotation.empty())
        return;
    int nearest = (*_allowedRotation.begin());
    int currentRotation = this->getRotation();
    for (auto degree : _allowedRotation)
    {
        if (abs(currentRotation - degree) < abs(currentRotation - nearest))
            nearest = degree;
    }
    auto rotateTo = ax::RotateTo::create(0.1f, nearest);
    rotateTo->setTag(constant::ActionTag::WIDGET_ROTATION);
    runAction(rotateTo);
}

void Widget::clickEffect()
{
    if (!isClickable())
        return;

    if (_faceCount == 0)
        return;

    if (_faceCycle == 0)
    {
        _activeFace = random(0, _faceCount - 1);
    }
    else
    {
        _activeFace = (_activeFace + _faceCycle + _faceCount) % _faceCount;  // Ensure positive modulo
    }
    setActiveFace(_activeFace);
    AXLOGD("{} got clicked; face: {}", this->getName(), _activeFace);
}

void Widget::drag(Vec2 delta)
{
    this->setPosition(this->getPosition() + delta);
}

void Widget::addFace(const std::string& faceImageLink)
{
    _faceImageLinkList.push_back(faceImageLink);
    _faceCount++;
    if (_faceCount == 1)
    {
        //Default face
        setActiveFace(0);
    }
}

void Widget::removeFace(int index)
{
    if (index < 0 || index >= _faceCount)
        return;
    _faceImageLinkList.erase(_faceImageLinkList.begin() + index);
    _faceCount--;
    if (index == _activeFace)
    {
        if (_faceCount > 0)
            setActiveFace(0);
    }
    else if (index < _activeFace)
    {
        _activeFace--;
    }
}

void Widget::setActiveFace(int index)
{

    helper::spriteSetUpWithFileName(_image, this->getActiveFaceFileLink(), Vec2(0.f, 0.f), getContentSize());
    helper::spriteSetUpWithFileName(_shadow, this->getActiveFaceFileLink(), Vec2(0.5f, 0.5f), getContentSize());
    _shadow->setVisible(false);
}

void Widget::addWidgetChildren(Widget* widget)
{
    if (!_children.contains(widget))
        _children.pushBack(widget);
}

// assume that we want to set the anchor in the oposite direction
// so we move it the oposite way to simulate the snap
ax::Vec2 Widget::getPositionOffsetByDirection(Vec2 position, Vec2 offsetDirection)
{
    offsetDirection.normalize();
    return position + _contentSize / 2 * offsetDirection;
}

void Widget::setPileParent(Pile* pile)
{
    if (_pileParent == pile)
        return;
   
    _pileParent = pile;
    
}

Widget::BorderPosition Widget::isPointOnBorder(const Vec2& point, float threshold) const
{
    if (ModeManager::currentMode != Mode::EDIT)
        return BorderPosition::NONE;
    if (!_scalable)
        return BorderPosition::NONE;

    float width = this->getContentSize().width;
    float height = this->getContentSize().height;

    for (auto& [position, normalizedPoint] : _borderPointsNormalized)
    {
        Vec2 borderPointLocal = Vec2(normalizedPoint.x * width, normalizedPoint.y * height);
        Vec2 borderPoint      = this->convertToWorldSpace(borderPointLocal);

        if (point.distance(borderPoint) <= threshold)
        {
            return position;
        }
    }

    return BorderPosition::NONE;
}

bool Widget::isPointOnRotatableCircle(const Vec2& point, float threshold) const
{
    if (!_rotatable)
        return false;
    auto circleCenterLocal = _rotatableCirclePosition * Vec2(this->getContentSize().x, 1);
    Vec2 circleCenter = this->convertToWorldSpace(circleCenterLocal);
    return point.distance(circleCenter) <= threshold;
}

Vec2 Widget::getBorderPoint(BorderPosition position, float offset) const
{
    Vec2 point;
    float width   = this->getContentSize().width;
    float height  = this->getContentSize().height;
    float centerX = width / 2.f;
    float centerY = height / 2.f;
    switch (position)
    {
    case BorderPosition::BOTTOM_LEFT:
        point = Vec2(0, 0) - Vec2(offset, offset);
        break;
    case BorderPosition::BOTTOM_RIGHT:
        point = Vec2(width, 0) + Vec2(offset, -offset);
        break;
    case BorderPosition::TOP_RIGHT:
        point = Vec2(width, height) + Vec2(offset, offset);
        break;
    case BorderPosition::TOP_LEFT:
        point = Vec2(0, height) + Vec2(-offset, offset);
        break;
    case BorderPosition::LEFT_BORDER:
        point = Vec2(0, centerY) + Vec2(-offset, 0);
        break;
    case BorderPosition::RIGHT_BORDER:
        point = Vec2(width, centerY) + Vec2(offset, 0);
        break;
    case BorderPosition::TOP_BORDER:
        point = Vec2(centerX, height) + Vec2(0, offset);
        break;
    case BorderPosition::BOTTOM_BORDER:
        point = Vec2(centerX, 0) + Vec2(0, -offset);
        break;
    default:
        point = Vec2(0, 0);
        AXLOGD("Widget::getCornerOrBorderPoint: Invalid position enum value");
        break;
    }
    return point + Vec2(offset, offset);
}

// hide mean widget not visible and not interactable via mouse
// but still exist and other can interact with it
void Widget::hide()
{
    _eventDispatcher->removeEventListener(_mouseListener);
    setVisible(false);
}

void Widget::show()
{
    _eventDispatcher->addEventListenerWithSceneGraphPriority(_mouseListener, this);
    setVisible(true);
}
