#include "pch.h"
#include "LayerManager.h"

#include "utils/ScreenHelper.h"

#include "InputManager.h"
#include "ModeManager.h"
#include "core/ui/GuiManager.h"
#include "ImGui/ImGuiPresenter.h"

#include "core/object/Widget.h"
#include "core/object/Holder.h"
#include "core/const/GameConstants.h"
#include "utils/helper.h"

#include "core/event/EventMode.h"
#include "core/event/EventListenerMode.h"

USING_NS_AX_EXT;
using namespace ax;
using namespace std;
using namespace constant;
using namespace rapidjson;

using namespace helper;

LayerManager* LayerManager::_instance = nullptr;

LayerManager::LayerManager()
{
    //_customListener = EventListenerCustom::create("on_widget_hover", AX_CALLBACK_1(LayerManager::onWidgetHovered, this));
    _eventDispatcher->addCustomEventListener("on_widget_hover", AX_CALLBACK_1(LayerManager::onWidgetHover, this));
    _eventDispatcher->addCustomEventListener("on_widget_stop_hover", AX_CALLBACK_1(LayerManager::onWidgetStopHover, this));

    _modeListener = EventListenerMode::create();
    _modeListener->onModeChanged = AX_CALLBACK_1(LayerManager::onModeChanged, this);
    _eventDispatcher->addEventListenerWithFixedPriority(_modeListener, 1);

    _mouseListener = EventListenerMouse::create();
    _mouseListener->onMouseDown = AX_CALLBACK_1(LayerManager::onMouseDown, this);
    _mouseListener->onMouseUp = AX_CALLBACK_1(LayerManager::onMouseUp, this);
    _eventDispatcher->addEventListenerWithFixedPriority(_mouseListener, -1);

    _objectLayer = Node::create();
    _collectionLayer = Node::create();
    _interactiveLayer = Node::create();
    _nonInteractiveLayer = Node::create();
    _pileLayer = Node::create();

    maxZMap[_objectLayer]         = 0;
    maxZMap[_collectionLayer]     = 0;
    maxZMap[_interactiveLayer]    = 0;
    maxZMap[_nonInteractiveLayer] = 0;
    maxZMap[_pileLayer]           = 0;

    this->addChild(_objectLayer, 4);
    this->addChild(_pileLayer, 3);  // Render before object
    this->addChild(_interactiveLayer, 2);
    this->addChild(_collectionLayer, 1);
    this->addChild(_nonInteractiveLayer, 0);

    _layerList.pushBack(_objectLayer);
    _layerList.pushBack(_pileLayer);
    _layerList.pushBack(_collectionLayer);
    _layerList.pushBack(_interactiveLayer);
    _layerList.pushBack(_nonInteractiveLayer);

    _enlargeSprite = Sprite::create();
    _enlargeSprite->setGlobalZOrder(helper::enumToNum(constant::ZOrder::TOP_MOST));
    _enlargeSprite->setVisible(false);
    this->addChild(_enlargeSprite);

    GuiManager::getInstance()->addCallbackToImGuiDrawLoop(
        [this](){
        ImGui::Begin("Layer");

        auto drawHeader = [](const char* text) {
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
            ImGui::PushFont(NULL, 20.0f);
            ImGui::Text("%s", text);
            ImGui::PopFont();
            ImGui::PopStyleColor();
        };

        sortAllLayersChildren();

        drawHeader("Object");
        auto children = _objectLayer->getChildren();
        for (auto it = children.rbegin(); it != children.rend(); ++it)
        {
            auto widget = static_cast<Widget*>(*it);
            ImGui::Text("%s", widget->getId().c_str());
        }

        drawHeader("Interactive");
        children = _interactiveLayer->getChildren();
        for (auto it = children.rbegin(); it != children.rend(); ++it)
        {
            auto widget = static_cast<Widget*>(*it);
            ImGui::Text("%s", widget->getId().c_str());
        }

        drawHeader("Collection");
        children = _collectionLayer->getChildren();
        for (auto it = children.rbegin(); it != children.rend(); ++it)
        {
            auto widget = static_cast<Widget*>(*it);
            ImGui::Text("%s", widget->getId().c_str());
        }

        drawHeader("Non Interactive");
        children = _nonInteractiveLayer->getChildren();
        for (auto it = children.rbegin(); it != children.rend(); ++it)
        {
            auto widget = static_cast<Widget*>(*it);
            ImGui::Text("%s", widget->getId().c_str());
        }

        ImGui::End();
        }
    );
}

LayerManager* LayerManager::getInstance()
{
    if (_instance == nullptr)
    {
        _instance = new LayerManager();
    }
    return _instance;
}

void LayerManager::destroyInstance()
{
    if (_instance)
    {
        _instance->removeFromParentAndCleanup(true);
        AX_SAFE_DELETE(_instance);
    }   
}

void LayerManager::onWidgetHover(ax::EventCustom* event)
{
    Widget* hoveredWidget = static_cast<Widget*>(event->getUserData());

    _hoverWidget = hoveredWidget;

    stopEnlargeWidget();
    _enlarging = true;
    scheduleOnce([=](float delta) { enlargeWidget(hoveredWidget); }, 1.f, "enlarge_widget");
}

void LayerManager::onWidgetStopHover(ax::EventCustom* event)
{
    Widget* stopHoveredWidget = static_cast<Widget*>(event->getUserData());
    stopEnlargeWidget();
    _hoverWidget = nullptr;
    _enlarging   = false;
}

bool LayerManager::onModeChanged(EventMode* event)
{
    return false;
}

bool LayerManager::onMouseDown(Event* event)
{
    if (_enlarging)
        disruptEnlargeWidget();
    return false;
}

bool LayerManager::onMouseUp(Event* event)
{
    if (_enlarging) //Disrupted and still hover same widget
    {
        scheduleOnce([=](float delta) { enlargeWidget(_hoverWidget); }, 1.f, "enlarge_widget");
    }
    return false;
}

void LayerManager::enlargeWidget(Widget* widget)
{
    if (_hoverWidget != widget)
    {
        AXLOGD("Enlarge widget different from hover widget");
        return;
    }

    // Only for play mode
    if (widget->getEnlargeRatio() == 0 || ModeManager::currentMode != Mode::PLAY || !widget->haveActiveFace())
        return;

    helper::spriteSetUpWithFileName(_enlargeSprite, widget->getActiveFaceFileLink(), Vec2(0.5, 0.5f));

    ScreenHelper::getWorldPositionForEnlargePreview(widget, _enlargeSprite, widget->getEnlargeRatio());
    _enlargeSprite->setVisible(true);
}

void LayerManager::stopEnlargeWidget()
{
    unschedule("enlarge_widget");
    _enlargeSprite->setVisible(false);
}

void LayerManager::disruptEnlargeWidget()
{
    // Mouse down while enlarging
    if (_enlarging)
    {
        stopEnlargeWidget();
        _enlarging = true;
    }
}

ax::Vector<Node*>& LayerManager::getObjectLayerNode() const
{
    return _objectLayer->getChildren();
}

int LayerManager::getObjectLayerCount() const
{
    return _objectLayer->getChildrenCount();
}

ax::Vector<Node*>& LayerManager::getWidgetLayerChildren(Widget* widget) const
{
    return widget->getParent()->getChildren();
}

int LayerManager::getWidgetLayerChildrenCount(Widget* widget) const
{
    return widget->getParent()->getChildren().size();
}

int LayerManager::getIndexInLayer(Widget* widget)
{
    return getWidgetLayerChildren(widget).getIndex(widget);
}

void LayerManager::addWidgetToPileLayer(Widget* widget)
{
    _pileLayer->addChild(widget, ++maxZMap[_pileLayer]);
    widgetMap[widget->getId()] = widget;
}

void LayerManager::addWidgetToObjectLayer(Widget* widget)
{
    _objectLayer->addChild(widget, ++maxZMap[_objectLayer]);
    widgetMap[widget->getId()] = widget;
}

void LayerManager::addWidgetToCollectionLayer(Widget* widget)
{
    _collectionLayer->addChild(widget, ++maxZMap[_collectionLayer]);
    widgetMap[widget->getId()] = widget;
}

void LayerManager::addWidgetToInteractiveLayer(Widget* widget)
{
    _interactiveLayer->addChild(widget, ++maxZMap[_interactiveLayer]);
    widgetMap[widget->getId()] = widget;
}

void LayerManager::addWidgetToNonInteractiveLayer(Widget* widget)
{
    _nonInteractiveLayer->addChild(widget, ++maxZMap[_nonInteractiveLayer]);
}

void LayerManager::removeWidgetFromObjectLayer(Widget* widget)
{
    _objectLayer->removeChild(widget);
}

void LayerManager::removeWidgetFromCollectionLayer(Widget* widget)
{
    _collectionLayer->removeChild(widget);
}

void LayerManager::removeWidgetFromInteractiveLayer(Widget* widget)
{
    _interactiveLayer->removeChild(widget);
}

void LayerManager::removeWidgetFromNonInteractiveLayer(Widget* widget)
{
    _nonInteractiveLayer->removeChild(widget);
}

void LayerManager::removeWidgetFromAllLayers(Widget* widget)
{
    removeWidgetFromObjectLayer(widget);
    removeWidgetFromCollectionLayer(widget);
    removeWidgetFromInteractiveLayer(widget);
    removeWidgetFromNonInteractiveLayer(widget);
}

bool LayerManager::isWidgetInLayer(Widget* widget)
{
    Node* parent = widget->getParent();
    return parent == _objectLayer || parent == _collectionLayer || parent == _interactiveLayer ||
           parent == _nonInteractiveLayer;
}

void LayerManager::bringWidgetToFront(Widget* widget) {
    AXASSERT(isWidgetInLayer(widget), "Widget bring to front not in layer");
    widget->setLocalZOrder(++maxZMap[widget->getParent()]);
}

void LayerManager::bringWidgetsToFront(ax::Vector<Widget*> widgets)
{
    sort(widgets.begin(), widgets.end(),
         [](Widget* a, Widget* b) { return a->getLocalZOrder() < b->getLocalZOrder(); });

    for (auto widget : widgets)
    {
        widget->setLocalZOrder(++maxZMap[widget->getParent()]);
    }
}

void LayerManager::moveWidgetToFront(Widget* widget) {
    moveWidgetToSpecificOrder(widget, getWidgetLayerChildrenCount(widget) - 1);
}

void LayerManager::moveWidgetToBack(Widget* widget) {
    moveWidgetToSpecificOrder(widget, 0);
}

void LayerManager::moveWidgetForward(Widget* widget) {
    moveWidgetToSpecificOrder(widget, getWidgetLayerChildren(widget).getIndex(widget) + 1);
}

void LayerManager::moveWidgetBackward(Widget* widget) {
    moveWidgetToSpecificOrder(widget, getWidgetLayerChildren(widget).getIndex(widget) - 1);
}

void LayerManager::moveWidgetToSpecificOrder(Widget* widget, int newIndex) {
    // Z order (or just z) is the actual value which can be any
    // Index is where it is in the layer, range from 0 to count - 1

    AXASSERT(isWidgetInLayer(widget), "Widget has no parent layer");

    // Change zorder of the widget
    Node* layer = widget->getParent();
    layer->sortAllChildren();  // Ensure children are sorted so the algo correct

    int count = layer->getChildrenCount();
    auto& children = layer->getChildren();
    
    // make sure order is within bounds
    if (newIndex < 0) newIndex = 0;
    if (newIndex >= count) newIndex = count - 1;

    int currentIndex = children.getIndex(widget);
    int offset       = newIndex > currentIndex ? 1 : -1;

    while (currentIndex != newIndex)
    {
        auto widget1 = children[currentIndex];
        auto widget2 = children[currentIndex + offset];

        // Swap the order, not the object at index
        int tempZ = widget1->getLocalZOrder();
        widget1->setLocalZOrder(widget2->getLocalZOrder());
        widget2->setLocalZOrder(tempZ);

        currentIndex += offset;
    }

}

void LayerManager::moveWidgetsToFront(Vector<Widget*>& widgets) {
    moveWidgetsByOffsetPreparation(widgets, 0);
}

void LayerManager::moveWidgetsToBack(Vector<Widget*>& widgets) {
    moveWidgetsByOffsetPreparation(widgets, 2);
}

void LayerManager::moveWidgetsForward(Vector<Widget*>& widgets) {
    moveWidgetsByOffsetPreparation(widgets, 1);
}

void LayerManager::moveWidgetsBackward(Vector<Widget*>& widgets) {
    moveWidgetsByOffsetPreparation(widgets, 3);
}

void LayerManager::moveWidgetsByOffset(ax::Vector<Widget*>& widgets, int offset)
{
    moveWidgetsByOffsetPreparation(widgets, -1, offset);
}

void LayerManager::moveWidgetsByOffsetPreparation(Vector<Widget*>& widgets, int type, int offset) {

    sortAllLayersChildren();
    map<Node*, Vector<Widget*>> needMovingWidgets;
    map<Node*, Vector<Node*>> layerChildren;

    for (auto& layer : _layerList)
    {
        layerChildren[layer] = layer->getChildren();
    }

    for (auto& [layer, children] : layerChildren)
    {
        needMovingWidgets[layer] = Vector<Widget*>();
        for (auto& child : children)
        {
            if (widgets.contains(static_cast<Widget*>(child)))
            {
                needMovingWidgets[layer].pushBack(static_cast<Widget*>(child));
            }
        }

        if (needMovingWidgets[layer].empty())
            continue;

        long long minIndex, maxIndex;
        minIndex = children.getIndex(needMovingWidgets[layer].front());
        maxIndex = children.getIndex(needMovingWidgets[layer].back());
        if(offset == 0)
        {
            if (type == 0)  // move to front
            {
                offset = max(layer->getChildrenCount() - 1 - maxIndex, 1LL);
            }
            else if (type == 1)  // move forward
            {
                offset = 1;
            }
            else if (type == 2)  // move to back
            {
                offset = min(-minIndex, -1LL);
            }
            else if (type == 3)  // move backward
            {
                offset = -1;
            }
        }
        moveWidgetsOnSpecificLayerByOffset(layerChildren[layer], needMovingWidgets[layer], offset);

    }


}

void LayerManager::moveWidgetsOnSpecificLayerByOffset(ax::Vector<Node*>& layerChildren,
                                                      ax::Vector<Widget*>& needMovingWidgets,
                                                      long long offset)
{
    // Direction of moving (forward or backward)
    int increment  = (offset > 0) ? 1 : -1;

    // Final index
    int bound = (offset > 0) ? min(layerChildren.size() - 1, layerChildren.getIndex(needMovingWidgets.back()) + offset)
                             : max(0LL, layerChildren.getIndex(needMovingWidgets.front()) + offset);

    int startIndex = (offset > 0) ? layerChildren.getIndex(needMovingWidgets.front())
                                  : layerChildren.getIndex(needMovingWidgets.back());
    int lowIndex = startIndex;
    int highIndex = bound + increment * (-needMovingWidgets.size() + 1);

    // Store previous order to update new order
    std::vector<int> previousOrderList;
    for (auto child : layerChildren)
        previousOrderList.push_back(child->getLocalZOrder());

    for (int i = startIndex; (offset > 0) ? (i <= bound) : (i >= bound); i += increment)
    {
        auto child = static_cast<Widget*>(layerChildren.at(i));
        AXASSERT(child != nullptr, "Layer child is null");
        if (std::find(needMovingWidgets.begin(), needMovingWidgets.end(), child) != needMovingWidgets.end())
        {
            child->setLocalZOrder(previousOrderList[highIndex]);
            highIndex += increment;
        }
        else
        {
            child->setLocalZOrder(previousOrderList[lowIndex]);
            lowIndex += increment;
        }
    }
}

void LayerManager::hideWidget(Widget* widget)
{
    widget->hide();
}

void LayerManager::showWidget(Widget* widget)
{
    widget->show();
}

void LayerManager::deleteWidgets(Vector<Widget*>& widgets) {
    auto inputManager = InputManager::getInstance();
    AXASSERT(inputManager != nullptr, "InputManager instance is null");
    for (auto widget : widgets)
    {
        widget->removeFromParentAndCleanup(true);
    }
    // Dont use the clearSelectedWidgets() function here,
    // because it will clear the visuals of the widgets, which are already deleted
    if (inputManager->isWidgetSelected(inputManager->getHoveringWidget()))
    {
        inputManager->setHoveringWidget(nullptr);
    }
    widgets.clear();
}

void LayerManager::duplicateWidgets(Vector<Widget*>& widgets) {
    // Sort the widgets by their z-order to maintain the order when duplicating
    ax::Vector<Widget*> sortedWidgets = widgets;
    Vector<Widget*> newWidgets;
    std::sort(sortedWidgets.begin(), sortedWidgets.end(),
              [](Widget* a, Widget* b) { return a->getLocalZOrder() < b->getLocalZOrder(); }
    );
    for (auto widget : widgets)
    {
        Widget* newWidget = widget->clone();
        newWidget->addToLayer();
        newWidgets.pushBack(newWidget);
    }
    // The newly duplicated widgets should be selected
    // And the previous selection should be cleared
    InputManager::getInstance()->clearSelectedWidgets();
    for (auto newWidget : newWidgets)
    {
        InputManager::getInstance()->addSelectedWidget(newWidget);
    }
}

void LayerManager::sortAllLayersChildren() {
    for (auto& layer : _layerList)
    {
        layer->sortAllChildren();
    }
}

Holder* LayerManager::findHoveredOnHolder(Widget* widget)
{
    // Holder on non interactive layer
    auto nonInteractiveWidgets = _nonInteractiveLayer->getChildren();
    float mtvMaxLength            = 0;
    Holder* bestFitHolder      = nullptr;
    for (auto node : nonInteractiveWidgets)
    {
        Holder* holder = dynamic_cast<Holder*>(node);
        if (holder == nullptr || holder->getType() != "Holder" || holder == widget)
            continue;
        Vec2 mtv(0, 0);
        if (holder->isWidgetHoveringOn(widget, mtv))
        {
            float mtvLength = mtv.length();
            if (mtvLength > mtvMaxLength)
            {
                mtvMaxLength = mtvLength;
                bestFitHolder = holder;
            }
        }
    }
    return bestFitHolder;
}

Widget* LayerManager::getWidgetFromID(std::string id)
{
    if (widgetMap.contains(id))
    {
        return widgetMap[id];
    }
    return nullptr;
}

rapidjson::Document LayerManager::getStateDocument()
{
    Document doc;
    doc.SetObject();
    auto& alloc = doc.GetAllocator();

    //for (auto layer : _layerList)
    //{
    //for (auto node : _objectLayer->getChildren())
    //    {
    //        auto widget = dynamic_cast<Widget*>(node);
    //        if (!widget)
    //            continue;

    //        auto widgetValue = widget->getValue(alloc);
    //        AXLOGD("{}", widget->getJsonString());

    //        //value.CopyFrom(widgetDoc, alloc);

    //        doc.AddMember(rapidjson::Value(widget->getId().c_str(), alloc), widgetValue, alloc);
    //    }
    ////}
        StringBuffer buffer;
        PrettyWriter<StringBuffer> writer(buffer);
        doc.Accept(writer);

    AXLOGD("{}", buffer.GetString());
    return doc;
}
