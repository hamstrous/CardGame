#pragma once

#include "pch.h"

class Widget;
class Holder;
class EventListenerMode;
class EventMode;
// This class organize the order each widget appear on screen
// object -> collection -> interactive -> non interactive
// Ensure the order of each widget is from 0 to count, with no gap or duplicate

class LayerManager : public ax::Node
{
public:
    LayerManager();

    static LayerManager* getInstance();
    static void destroyInstance();

    // Event
    void onWidgetHover(ax::EventCustom* event);
    void onWidgetStopHover(ax::EventCustom* event);

    bool onModeChanged(EventMode* event);

    bool onMouseDown(ax::Event* event);
    bool onMouseUp(ax::Event* event);

    void enlargeWidget(Widget* widget);
    void stopEnlargeWidget();
    void disruptEnlargeWidget();

    ax::Vector<Node*>& getObjectLayerNode() const;
    int getObjectLayerCount() const;

    void addNodeToPileLayer(Node* widget);
    void addNodeToObjectLayer(Node* widget);
    void addNodeToCollectionLayer(Node* widget);
    void addNodeToInteractiveLayer(Node* widget);
    void addNodeToNonInteractiveLayer(Node* widget);

    void removeWidgetFromObjectLayer(Widget* widget);
    void removeWidgetFromCollectionLayer(Widget* widget);
    void removeWidgetFromInteractiveLayer(Widget* widget);
    void removeWidgetFromNonInteractiveLayer(Widget* widget);

    void removeWidgetFromAllLayers(Widget* widget);
    
    bool isWidgetInLayer(Widget* widget);

    void moveWidgetToFront(Widget* widget);
    void moveWidgetToBack(Widget* widget);
    void moveWidgetForward(Widget* widget);
    void moveWidgetBackward(Widget* widget);
    void moveWidgetToSpecificOrder(Widget* widget, int order);

    void moveWidgetsToFront(ax::Vector<Widget*>& widgets);
    void moveWidgetsToBack(ax::Vector<Widget*>& widgets);
    void moveWidgetsForward(ax::Vector<Widget*>& widgets);
    void moveWidgetsBackward(ax::Vector<Widget*>& widgets);
    void moveWidgetsByOffset(ax::Vector<Widget*>& widgets, int offset);

    void moveWidgetsByOffsetPreparation(ax::Vector<Widget*>& widgets, int type, int offset = 0); //type 0 : front, 1: forward, 2: back, 3: backward
    void moveWidgetsOnSpecificLayerByOffset(ax::Vector<Node*>& layerChildren, ax::Vector<Widget*>& needMovingWidgets, long long offset);

    void hideWidget(Widget* widget);
    void showWidget(Widget* widget);

    void deleteWidgets(ax::Vector<Widget*>& widgets);
    void duplicateWidgets(ax::Vector<Widget*>& widgets);

    void sortAllLayersChildren();

    Holder* findHoveredOnHolder(Widget* widget);
    Widget* findHoveredOnPilableWidget(Widget* widget); // This will return pile or widget if is it alone

private:
    static LayerManager* _instance;

    ax::Node* _objectLayer         = nullptr;
    ax::Node* _collectionLayer     = nullptr;
    ax::Node* _interactiveLayer    = nullptr;
    ax::Node* _nonInteractiveLayer = nullptr;
    ax::Node* _pileLayer           = nullptr; // For storing temporary pile

    bool _enlarging            = false;
    ax::Sprite* _enlargeSprite = nullptr;
    Widget* _hoverWidget       = nullptr;

    ax::Vector<ax::Node*> _layerList;

    // Event
    ax::EventListenerCustom* _customListener = nullptr;
    EventListenerMode* _modeListener;
    ax::EventListenerMouse* _mouseListener = nullptr;
};
