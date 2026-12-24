#pragma once

#include "pch.h"

#include "core/object/Widget.h"

class Pile : public Widget
{

public:

    // Factory method
    static Pile* create();
    static Pile* newPile(const ax::Vector<Widget*>& widgets);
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

    ax::Vec2 getPilableSize() const { return _pilableSize; }
    void setPilableSize(const ax::Vec2& size) { _pilableSize = size; }
    float getPilableRotation() const { return _pilableRotation; }
    void setPilableRotation(float rotation) { _pilableRotation = rotation; }

    // Check if two pile is pilable
    bool overlapPile(const Pile* pile) const;

    void assignWidgets(const ax::Vector<Widget*>& widgets);

    void mergePile(Pile* pile);


    bool isPilable() override { return false; }

    // Not override, function hiding
    ax::Vector<ax::Sprite*> getShadow();
    void setShadowTransform(const ax::Vec2& position, float rotation = 0) override;
    void setShadowVisible(bool visible) override;

    Widget* getRepresentationWidget();

protected:
    int _widgetPileActionTag; 
    static int _count;
    int _id;

    ax::Vector<Pile*> _previousHoveringPiles;
    
    ax::Label* _countLabel;
    inline static float _snapDistance = 20.f;  // How far away from the center of pile to snap to
    int _limit          = -1;    // How many widget can be in the pile, -1 is unlimited
    bool _showLimit     = false;

    ax::Vec2 _pilableSize = ax::Vec2::ZERO;
    float _pilableRotation = 0;


};
