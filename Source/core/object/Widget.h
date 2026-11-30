#pragma once

#include "pch.h"

#include "core/ui/data/InspectorData.h"
#include "core/ui/data/ContextMenuData.h"
 
class Holder;

class Widget : public ax::Node
{
public:
    enum BorderPosition
    {
        BOTTOM_LEFT,
        BOTTOM_RIGHT,
        TOP_RIGHT,
        TOP_LEFT,
        LEFT_BORDER,
        RIGHT_BORDER,
        TOP_BORDER,
        BOTTOM_BORDER,
        NONE
    };

public:

    // Factory method
    static Widget* create();
    void addToLayer();
    bool init();
    virtual Widget* clone() const;

    // Wrap this with a callable and send to GuiManager to draw gui that handle its private properties
    virtual void drawGui() {};

    void update(float delta) override;

    // Override
    void setContentSize(const ax::Size& contentSize) override;

    virtual void setUpInteractEffect();
    virtual void setUpMainVisual();

    Widget() = default;
    ~Widget() = default;    

    virtual bool onMouseDown(ax::Event* event);
    virtual bool onMouseMove(ax::Event* event);

    virtual InspectorData createInspectorData();
    InspectorData& getInspectorData() { return _inspectorData; }

    virtual ContextMenuData createContextMenuData();
    ContextMenuData& getContextMenuData() { return _contextMenuData; }

    virtual void redrawEffect();
    virtual void clearEffect();
    virtual void drawModifyTransformEffect();
    virtual void clearModifyTransformEffect();
    
    virtual void drawHoverEffect();
    virtual void clearHoverEffect();

    virtual void drawSelectedEffect();
    virtual void clearSelectedEffect();

    virtual void drawScalableBorder();
    virtual void clearScalableBorder();

    virtual void drawRotatableCircle();
    virtual void clearRotatableCircle();

    void drawEmphasisEffect();
    void clearEmphasisEffect();

    void drawTransparentEffect();
    void clearTransparentEffect();

    void propertyUpdated(); // Some properties got update, run to set in the effect

    int getCount() const { return _count; }

    virtual std::string getId() const { return getType() + "_" + std::to_string(_id); }

    virtual std::string getType() const { return "Widget"; }

    ax::Rect getWorldBoundingBox() const {
        // Axmol v3 has this
        auto& contentSize = getContentSize();
        ax::Rect rect         = ax::Rect(0, 0, contentSize.width, contentSize.height);
        return ax::RectApplyTransform(rect, getNodeToWorldTransform());
    }

    // Transform will update after this, setting property directly wont work without this
    void markTransformDirty();
    
    std::set<int>& getAllowedRotation() { return _allowedRotation; }
    void addAllowedRotation(int rotation);
    void removeAllowedRotation(int rotation);
    void rotateToNeareastAllowedRotation();

    virtual void clickEffect();

    void drag(ax::Vec2 delta);

    bool isClickable() const { return _clickable; }
    void setClickable(bool clickable) { _clickable = clickable; }
    bool isDraggable() const { return _draggable; }
    void setDraggable(bool draggable) { _draggable = draggable; }

    bool isDragging() const { return _dragging; }
    void setDragging(bool dragging) { _dragging = dragging; }

    void addFace(const std::string& faceImageLink);
    void updateFaceImage(int index, const std::string& faceImageLink);
    void removeFace(int index);
    void setActiveFace(int index);
    ax::Sprite* getActiveFace() { return _image; }
    std::string getActiveFaceFileLink() { return _faceImageLinkList[_activeFace]; }
    void setFaceCycle(int cycle) { _faceCycle = cycle; }
    bool haveActiveFace() { return !_faceImageLinkList.empty(); }

    void setEnlargeRatio(float ratio) { _enlargeRatio = ratio; }
    float getEnlargeRatio() { return _enlargeRatio; }

    ax::Vector<Widget*>& getWidgetChildren() { return _children; }
    void addWidgetChildren(Widget* widget) { _children.pushBack(widget); }
    void removeWidgetChildren(Widget* widget) { _children.eraseObject(widget); }


    // For holder interaction
    void draggingAlone();
    void droppedAlone();

    virtual void otherHoveringOnAbove(Widget* widget) {};
    virtual void otherHoveringOnAbove(ax::Vector<Widget*> widget) {};
    virtual void otherStopHoveringOnAbove(Widget* widget) { setHoverTarget(nullptr); }
    virtual void otherStopHoveringOnAbove(ax::Vector<Widget*> widget) {}
    virtual void otherHoveringDownBelow(Widget* widget);
    virtual void otherHoveringDownBelow(ax::Vector<Widget*> widget) {};
    virtual void otherStopHoveringDownBelow(Widget* widget) { setHoverParent(nullptr); }
    virtual void otherStopHoveringDownBelow(ax::Vector<Widget*> widget) {}

    void setHoverTarget(Widget* widget) { _hoverTarget = widget; }
    void setHoverParent(Widget* widget) { _hoverParent = widget; }

    // A holder is holding it
    bool isHeld() { return _holderParent != nullptr; }

    // Because the anchor fixed in the middle
    // Simulate setting position with different anchor 
    ax::Vec2 getPositionOffsetByDirection(ax::Vec2 postion, ax::Vec2 offsetDirection);

    Holder* getHolderParent() { return _holderParent; }
    void setHolderParent(Holder* holder) { _holderParent = holder; }

    ax::Sprite* getShadow() { return _shadow; }

protected:
    
    BorderPosition isPointOnBorder(const ax::Vec2& point, float threshold = 10.f) const;
    bool isPointOnRotatableCircle(const ax::Vec2& point, float threshold = 10.f) const;

    // TODO: change border map to VEC2 ANCHOR 
    std::unordered_map<BorderPosition, ax::Vec2> _borderPointsNormalized = {
        {BorderPosition::BOTTOM_LEFT, ax::Vec2(0, 0)},    {BorderPosition::BOTTOM_RIGHT, ax::Vec2(1, 0)},
        {BorderPosition::TOP_RIGHT, ax::Vec2(1, 1)},      {BorderPosition::TOP_LEFT, ax::Vec2(0, 1)},
        {BorderPosition::LEFT_BORDER, ax::Vec2(0, 0.5f)}, {BorderPosition::RIGHT_BORDER, ax::Vec2(1, 0.5f)},
        {BorderPosition::TOP_BORDER, ax::Vec2(0.5f, 1)},  {BorderPosition::BOTTOM_BORDER, ax::Vec2(0.5f, 0)}};

    const ax::Vec2 _rotatableCirclePosition = ax::Vec2(0.5f, -25.f); // x is normalize, y is absolute

    ax::Vec2 getBorderPoint(BorderPosition position, float offset = 0.f) const;

    static int _count;
    int _id;

    ax::EventListenerMouse* _mouseListener;

    //Appearance
    ax::Sprite* _image = nullptr;
    std::vector<std::string> _faceImageLinkList;
    int _activeFace = 0;
    int _faceCycle  = 0;  // 1: forward, -1: backward, 0: random
    int _faceCount  = 0;

    //Visuals Effect
    ax::DrawNode* _hoverVisual;
    ax::DrawNode* _selectedVisual;
    ax::DrawNode* _scalableBorderVisual;
    ax::DrawNode* _rotatableCircleVisual;
    bool _hoverVisualActive = false;
    bool _selectedVisualActive = false;
    bool _scalableBorderVisualActive = false;
    bool _rotatableCircleVisualActive = false;

    //Gui
    InspectorData _inspectorData;
    ContextMenuData _contextMenuData;

    ax::Sprite* _shadow;

    //Enlarge
    int _enlargeRatio = 1; 

    //Action
    float _previousRotation;

    std::set<int> _allowedRotation;

    // Click & Drag
    bool _clickable = true;
    bool _draggable = true;

    bool _dragging = false;

    // Draw Node Visual
    ax::DrawNode* _drawNodeVisual;

    ax::Vector<Widget*> _children;

    Widget* _hoverTarget = nullptr;
    Widget* _hoverParent = nullptr;

    Holder* _holderParent = nullptr;
};
