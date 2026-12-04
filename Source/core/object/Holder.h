#pragma once

#include "pch.h"

#include "core/object/Widget.h"

class Holder : public Widget
{

public:

    // Factory method
    static Holder* create();
    void addToLayer() override;
    bool init();
    Holder* clone() const override;

    void drawGui() override;

    void update(float delta) override;

    // Override
    void setContentSize(const ax::Size &size) override;
    void setUpMainVisual() override;

    InspectorData createInspectorData() override;


    Holder() = default;
    ~Holder() = default;    

    //InspectorData createInspectorData() override;

    std::string getType() const override { return "Holder"; }


    //Widget is checking to find the holder is touching the most
    //Even if this function return true is it not certain that it is hovering on this holder
    bool isWidgetHoveringOn(Widget* widget, ax::Vec2& mtv);


    void widgetInteraction();
    void reorderChildren(); // Reorder shadow and widget
    void moveChildrenToCorrectPosition();


    ax::Vec2 getShadowSnapPositionFromIndex(Widget* widget, int index);
    ax::Vec2 getWorldSnapPositionWithOffsetFromIndex(Widget* widget, int index);

    ax::Vec2 convertIndexToSnapPosition(int index, bool worldSpace = false);

    ax::Vec2 getAbsoluteSpreadDirection() { return _spreadDirection.rotateByAngle(ax::Vec2::ZERO, this->getRotation()); }

    float childrenRotation(Widget* widget);

    int getMinOrder();

    bool isPilable() override { return false; }


protected:
    int _widgetHolderActionTag; 
    static int _count;
    int _id;

    float _roundedCorner = 0.5;
    bool _alignChildren   = true; // False mean free form
    ax::Vec2 _spreadDirection = ax::Vec2::UNIT_X;
    int _dropLimit       = -1;
    bool _showLimit      = false;
    bool _dropShadow     = true;
    bool _preventPile    = false;
    std::vector<std::string> _dropTarget;
    ax::Vec2 _targetDropPosition;
    bool _previouslyHoveredOn = false;
    std::map<Widget*, ax::Sprite*> _shadowList; //These widget are currently hovering on this holder
    ax::Vec2 _stackOffset, _dropOffset;
    int _rotateToFit = -1; //Less than 0: rotate to fit, greater than 360: keep as it, other: set to other

    std::vector<ax::Vec2> _snapPositionList; //In node space
    std::vector<Widget*> _childrenWithOrder; //Index of children
    ax::Vector<Widget*> _hoverOnWidgets;
    ax::Vector<Widget*> _layingOnWidgets;
    ax::Vector<Widget*> _leavingWidgets;
    std::map<Widget*, int> _previousChildrenIndex; // For checking if z order change for action
    std::map<Widget*, int> _currentChildrenIndex; // For checking if z order change for action

    int _currentHoveringIndex = -1; //Where is the widget hover on


};
