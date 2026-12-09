// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDungeonMoveReset.h"

namespace uking::action {

void DungeonMoveReset::loadParams_() {
    getStaticParam(&mAccel_s, "Accel");
    getDynamicParam(&mDynMoveDis_d, "DynMoveDis");
    getDynamicParam(&mDynMoveSpeed_d, "DynMoveSpeed");
    getMapUnitParam(&mInitDgnPriority_m, "InitDgnPriority");
}

bool DungeonMoveReset::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486ef4u, 0x10486ef8u, 0x1000d384u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000d374u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000d364u>>(type);
}

BOTW_EXPORT(0x02077430, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020778e0, &DungeonMoveReset::loadParams_);
BOTW_EXPORT(0x02077e48, &DungeonMoveReset::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
