#pragma once

#include "pch.h"

class EventMode;
class EventListenerMode;
class Widget;
class Pile;
class LayerManager;
class Inspector;

class InputManager : public ax::Node
{
public:
    InputManager();

    static InputManager* getInstance();
    static void destroyInstance();

    bool onMouseDownBefore(ax::Event* event);
    bool onMouseDownAfter(ax::Event* event);
    bool onMouseMoveBefore(ax::Event* event);
    bool onMouseMoveAfter(ax::Event* event);
    bool onMouseUp(ax::Event* event);
    bool onMouseScroll(ax::Event* event);

    bool onKeyPressed(ax::EventKeyboard::KeyCode keyCode, ax::Event* event);
    bool onKeyReleased(ax::EventKeyboard::KeyCode keyCode, ax::Event* event);

    bool onModeChanged(EventMode* mode);

    void startRubberBandSelection(const ax::Vec2& startPoint);
    void endRubberBandSelection(const ax::Vec2& endPoint);
    void updateRubberBandSelection(const ax::Vec2& mousePosition);

    void startDragging();
    void endDragging();
    void updateDragging(const ax::Vec2& mousePosition);
    void draggingInteraction(const ax::Vector<Widget*> widgets);
    void dragTo(Widget* widget, ax::Vec2 position);
    void dragTo(ax::Vector<Widget*>& widgets, ax::Vec2 position);

    void startScaling(const ax::Vec2& normalizedBorderPoint);
    void endScaling();
    void updateScaling(const ax::Vec2& mousePosition);

    void startRotating();
    void endRotating();
    void updateRotating(const ax::Vec2& mousePosition);
    ;
    void startClickEffect();
    void endClickEffect();

    bool isWidgetIntersectingRubberBand(Widget* widget);
    bool isWidgetSelected(Widget* widget);

    void addSelectedWidget(Widget* widget);
    void removeSelectedWidget(Widget* widget);

    void checkAloneWidget();

    void clearSelectedWidgets();
    
    ax::Vector<Widget*>& getSelectedWidgets() { return _selectedWidgets; }
    std::vector<Widget*> getSortedSelectedWidgets();

    ax::Vector<Widget*>& getDraggingWidgets() { return _draggingWidgets; }
    ax::Vector<Pile*>& getDraggingPiles() { return _draggingPiles; }

    ax::Vec2 getMousePosition() const { return _mousePreviousPosition; }

    bool isDragging() const { return _dragging; }
    bool isRubberBanding() const { return _rubberBanding; }
    bool isScaling() const { return _scaling; }
    bool isRotating() const { return _rotating; }

    void clickOnSelectedWidgets();

    void justMouseDownInsideWidget(Widget* widget);
    void justDraggedWidget(Widget* widget);             
    bool justClickedOnWidgetBorder(Widget* widget, ax::Vec2 normalizedBorderPoint);
    bool justClickedOnWidgetCircle(Widget* widget);
    void hoveringInsideWidget(Widget* widget);

    void justRightClicked();

    //void changeMode(const Mode& mode);

    Widget* getSelectedAloneWidget() const;
    Widget* getHoveringWidget() const { return _hoveringWidget; }
    void setHoveringWidget(Widget* widget) { _hoveringWidget = widget; }

private:
    static InputManager* _instance;

    LayerManager* _layerManager = nullptr;

    ax::EventListenerMouse* _mouseBeforeListener;
    ax::EventListenerMouse* _mouseAfterListener;
    ax::EventListenerKeyboard* _keyboardListener;
    EventListenerMode* _modeListener;

    ax::DrawNode* _drawNode;  // For drawing rubber band selection
    ax::Vector<Widget*> _selectedWidgets;  // Store selected widgets
    ax::Vector<Widget*> _draggingWidgets;  // Use in update dragging
    ax::Vector<Pile*> _draggingPiles;      // Use for piling
    Widget* _hoveringWidget = nullptr;

    std::set<ax::EventKeyboard::KeyCode> _pressingKeys;

    ax::Vec2 _startPoint;  // Starting point of the selection rectangle
    ax::Vec2 _mousePreviousPosition;  // Previous mouse position for dragging/scaling/rotating

    bool _justClickedInsideWidget = false;
    bool _rightMouseDown          = false;
    bool _dragging                = false;
    bool _scaling                 = false;
    bool _rotating                = false;
    bool _rubberBanding           = false;

    // Transform related
    ax::Vec2 _normalizedBorderPoint;  // Normalized point on the widget border where scaling started
    ax::Vec2 _previousAnchorPoint;   

    // Start with edit mode
    bool _canClick               = true;
    bool _canDrag                = true;
    bool _canScale               = true;
    bool _canRotate              = true;
    bool _canRubberband          = true;
    bool _canEnlarge             = false;
    bool _toggleSelection        = false;  // Click on widget to toggle select
    bool _dragMoveWidgetsToFront = false;
    bool _dragEmphasisEffect     = false;

};
