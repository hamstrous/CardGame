#pragma once

#include "pch.h"

class EventMode;
class EventListenerMode;
class Widget;
class LayerManager;
class Inspector;

class DragService : public ax::Node
{
public:
    DragService();

    static DragService* getInstance();
    static void destroyInstance();

    void startRotating();
    void endRotating();
    void updateRotating(const ax::Vec2& mousePosition);



private:
    static DragService* _instance;

    LayerManager* _layerManager = nullptr;

    ax::EventListenerMouse* _mouseBeforeListener;
    ax::EventListenerMouse* _mouseAfterListener;
    ax::EventListenerKeyboard* _keyboardListener;
    EventListenerMode* _modeListener;

    ax::DrawNode* _drawNode;  // For drawing rubber band selection
    ax::Vector<Widget*> _selectedWidgets;  // Store selected widgets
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
