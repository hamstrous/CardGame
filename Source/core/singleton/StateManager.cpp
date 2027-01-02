#include "pch.h"
#include "StateManager.h"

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

StateManager* StateManager::_instance = nullptr;

StateManager::StateManager()
{
   
}

StateManager* StateManager::getInstance()
{
    if (_instance == nullptr)
    {
        _instance = new StateManager();
    }
    return _instance;
}

void StateManager::destroyInstance()
{
    if (_instance)
    {
        _instance->removeFromParentAndCleanup(true);
        AX_SAFE_DELETE(_instance);
    }   
}
