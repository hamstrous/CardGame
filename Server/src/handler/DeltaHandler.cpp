#include "DeltaHandler.h"

#include "manager/MessageRouter.h"
#include "manager/RoomManager.h"
#include "manager/PlayerManager.h"
#include "data/Player.h"
#include "data/Room.h"

using namespace std;
using namespace rapidjson;
using namespace ix;

void DeltaHandler::addAllHandlerCallback()
{
    addCommand("delta", this, &DeltaHandler::deltaCommand);
    addCommand("confirm", this, &DeltaHandler::deltaCommand);
}

bool DeltaHandler::conflictCheck(rapidjson::Value& oldDelta, rapidjson::Value& newDelta)
{
    for (auto& oldWidget : oldDelta.GetObj())
    {
        // Checking each widget modified in the old deltas
        auto oldWidgetID      = oldWidget.name.GetString();
        Value& oldWidgetDelta = oldWidget.value;

        if (newDelta.HasMember(oldWidgetID))
        {
            // New delta also has that widget
            Value& newWidgetDelta = newDelta["oldWidgetID"];

            // Both got deleted so is ok
            if (oldWidgetDelta.IsNull() && newWidgetDelta.IsNull())
                continue;
            // Deleted and edited so conflict
            else if (oldWidgetDelta.IsNull() || newWidgetDelta.IsNull())
            {
                return true;
            }

            // Both current and old delta edit with the same widget
            for (auto& oldProperty : oldWidgetDelta.GetObj())
            {
                auto oldPropertyName = oldProperty.name.GetString();
                // modified property
                Value& oldPropertyValue = oldProperty.value;

                if (newWidgetDelta.HasMember(oldPropertyName))
                {
                    // Both widget edit the same property
                    Value& newPropertyValue = newWidgetDelta[oldPropertyName];

                    // if property set to be the same then ok
                    // (need to make sure all property with object or array type arrange the same)
                    if (oldPropertyValue == newPropertyValue)
                        continue;
                    // Same property set to different value then conflict
                    else
                    {
                        return true;
                    }
                    // Also need to check if reference deleted on non exist widget like deck holder pile
                    
                }
            }
        }
    }
    return false;
}

// For changes, each widget expected to be either an object, or null
bool DeltaHandler::deltaCommand(rapidjson::Value& args, Player* player)
{
    // If client not update state due to conflict then skip delta
    if (player->waitingForStateConfirmation)
        return false;

    bool hasConflict = false;

    // Extract all keys
    Value changes, 
    int id, deltaSendID;
    string description;
    if (args.HasMember("id") && args["id"].IsInt())
    {
        id = args["id"].GetInt();
    }
    if (args.HasMember("deltaSendID") && args["deltaSendID"].IsInt())
    {
        deltaSendID = args["deltaSendID"].GetInt();
    }
    if (args.HasMember("description") && args["description"].IsString())
    {
        description = args["description"].GetString();
    }
    if (args.HasMember("changes") && args["changes"].IsObject())
    {
        changes = args["changes"];
    }

    //current state for this client is stale

    auto& deltaDeque = player->possiblyConflictingDeltas;
   
    if (id < player->latestDeltaIDbyDifferentPlayer)
    {
        // Clear old peer deltas before this because no conflict can happen
        // Only old peer delta but was suppose to process after this delta remain
        while (!deltaDeque.empty() && deltaDeque.front().id <= id)
        {
            deltaDeque.pop_front();
        }

        // Check conflict 
        for (auto& record : deltaDeque)
        {

            // Check each widget in the old delta
            auto& oldDelta = record.changes;
            if (conflictCheck(oldDelta, changes))
            {
                hasConflict = true;
                break;
            }
        }
    }

    // No conflict happen with old deltas
    // Now check if edit non exist widgets
    for (auto& widget : changes.GetObj())
    {
        auto widgetID = widget.name.GetString();
        Value& widgetDelta = widget.value;

        if (widgetDelta.IsNull())
            continue;

        if (player->room->checkWidgetExist(widgetID))
            continue;

        // Widget not exist then if not creation then conflict
        // Have id defined is considered too be creating
        if (widgetDelta.HasMember("id") && widgetDelta["id"].GetString() == widgetID)
            continue;

        hasConflict = true;
        break;
    }

    if (hasConflict)
    {
        player->getStateFromRoom();
        player->waitingForStateConfirmation = true; // Just to make sure
    }
    else
    {


    }

    return true;
}

bool DeltaHandler::confirmCommand(rapidjson::Value& args, Player* player)
{
    player->waitingForStateConfirmation = false;
    return true;
}
