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

    void drawModifyTransformEffect() override {};  // Not draw for pile


    InspectorData createInspectorData() override;


    Pile() = default;
    ~Pile() = default;    

    std::string getType() const override { return "Pile"; }

    void getPilableSize(ax::Vec2& size) const { size = _pilableSize; }
    void setPilableSize(const ax::Vec2& size) { _pilableSize = size; }

protected:
    int _widgetPileActionTag; 
    static int _count;
    int _id;

        
    ax::Label* _countLabel;
    inline static float _snapDistance = 20.f;  // How far away from the center of pile to snap to
    int _limit          = -1;    // How many widget can be in the pile, -1 is unlimited
    bool _showLimit     = false;

    ax::Vec2 _pilableSize = ax::Vec2::ZERO;

    std::vector<ax::Vec2> _snapPositionList; // In node space
    std::vector<Widget*> _childrenWithOrder; //Index of children

    int _currentHoveringIndex = -1; //Where is the widget hover on


};
