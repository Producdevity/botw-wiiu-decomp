// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckExistActor.h"

namespace uking::query {

void CheckExistActor::loadParams() {
    getDynamicParam(&mIsCheckEquipStand, "IsCheckEquipStand");
    getDynamicParam(&mIsCheckLife, "IsCheckLife");
    getDynamicParam(&mActorName, "ActorName");
}

void CheckExistActor::loadParams(const evfl::QueryArg& arg) {
    loadBool(arg.param_accessor, "IsCheckEquipStand");
    loadBool(arg.param_accessor, "IsCheckLife");
    loadString(arg.param_accessor, "ActorName");
}

BOTW_EXPORT_OVERLOAD(0x02a5a2fc, void (CheckExistActor::*)(const evfl::QueryArg&),
                     &CheckExistActor::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a5a3a4, void (CheckExistActor::*)(), &CheckExistActor::loadParams);

} // namespace uking::query
