#pragma once

#include "pch.h"

#include "core/ui/data/InspectorData.h"
#include "core/ui/data/ContextMenuData.h"
 
class Holder;
class Pile;
class InputManager;
class LayerManager;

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
    static Widget* create(rapidjson::Document& doc);

    bool init();
    bool init(rapidjson::Document& doc);

    void applyDelta(rapidjson::Document& doc);


    //WidgetModel getLoadedModel();

    //virtual void constructFieldFromDocument(rapidjson::Document& doc);
    //virtual void constructRelationFromDocument(rapidjson::Document& doc);

    //virtual rapidjson::Document getDocument();
    //virtual rapidjson::Value getValue(Document::AllocatorType& alloc);
    //virtual std::string getJsonString();


    virtual void addToLayer();
    virtual Widget* clone() const;

    void deleteFromAll();

    // Wrap this with a callable and send to GuiManager to draw gui that handle its private properties
    virtual void drawGui() {};

    void update(float delta) override;

    // Override
    void setContentSize(const ax::Size& contentSize) override;

    // Set anchor point to top left then change size
    void setDefaultContentSize(const ax::Size& contentSize);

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

    virtual std::string getId() const { return _id; }

    virtual std::string getType() const { return "widget"; }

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
    void addWidgetChildren(Widget* widget);
    void removeWidgetChildren(Widget* widget) { _children.eraseObject(widget); }
    void removeWidgetsChildren(ax::Vector<Widget*>& widgets)
    {
        for (auto widget : widgets)
            _children.eraseObject(widget);
    }

    // A holder is holding it
    bool isHeld() { return _holderParent != nullptr; }

    // Because the anchor fixed in the middle
    // Simulate setting position with different anchor 
    ax::Vec2 getPositionOffsetByDirection(ax::Vec2 postion, ax::Vec2 offsetDirection);

    Holder* getHolderParent() { return _holderParent; }
    void setHolderParent(Holder* holder) { _holderParent = holder; }

    Pile* getPileParent() { return _pileParent; }
    void setPileParent(Pile* pile);

    ax::Sprite* getShadow() { return _shadow; }
    virtual void setShadowTransform(const ax::Vec2& position, float rotation = 0)
    {
        // Get world position in, then must convert to node space
        _shadow->setPosition(convertToNodeSpace(position));
        _shadow->setRotation(rotation);
    }
    virtual void setShadowVisible(bool visible) { _shadow->setVisible(visible); }

    virtual bool isPilable() { return true; }
    void hide();
    void show();

protected:
    InputManager* _inputManager;
    LayerManager* _layerManager;
    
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
    std::string _id;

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
    bool _rotatable = true;
    bool _scalable  = true;

    bool _dragging = false;

    // Draw Node Visual
    ax::DrawNode* _drawNodeVisual;

    ax::Vector<Widget*> _children;

    Holder* _holderParent = nullptr;
    Pile* _pileParent = nullptr;
};
