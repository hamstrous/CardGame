#pragma once

#include "pch.h"

#include "core/object/Widget.h"

class Pile : public Widget
{

public:

    // Factory method
    static Pile* create();
    void addToLayer();
    bool init();
    Pile* clone() const override;

    void drawGui() override;

    void update(float delta) override;

    // Override
    void setContentSize(const ax::Size &size) override;
    void setUpMainVisual() override;

    InspectorData createInspectorData() override;


    Pile() = default;
    ~Pile() = default;    

    //InspectorData createInspectorData() override;

    std::string getType() const override { return "Pile"; }

    //Widget is hovering on this holder 
    //void otherHoveringOnAbove(Widget* widget) override;
    //void otherStopHoveringOnAbove(Widget* widget) override;

    //void onWidgetEnter(Widget* widget);
    //void onWidgetLeave(Widget* widget);

    //void moveWidgetBackToPosition();
    //void moveOtherWidgetsAside(int snapIndex);

protected:
    int _widgetHolderActionTag; 
    static int _count;
    int _id;

    float _roundedCorner = 0.5;
    bool _alignChilren   = true;
    ax::Vec2 _spreadDirection = ax::Vec2::UNIT_X;
    int _dropLimit       = -1;
    bool _showLimit      = false;
    bool _dropShadow     = true;
    bool _preventPile    = false;
    std::vector<std::string> _dropTarget;
    ax::Vec2 _targetDropPosition;
    bool _previouslyHoveredOn = false;
    ax::Sprite* _shadow       = nullptr;
    ax::Vec2 _stackOffset, _dropOffset;

    std::vector<ax::Vec2> _snapPositionList; // In node space
    std::vector<Widget*> _childrenWithOrder; //Index of children

    int _currentHoveringIndex = -1; //Where is the widget hover on


};
