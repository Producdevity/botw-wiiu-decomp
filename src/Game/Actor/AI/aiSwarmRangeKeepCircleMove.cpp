// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSwarmRangeKeepCircleMove.h"

namespace uking::ai {

void SwarmRangeKeepCircleMove::loadParams_() {
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mUpdateCircleMoveDistance_s, "UpdateCircleMoveDistance");
}

bool SwarmRangeKeepCircleMove::init_(sead::Heap* heap) { return true; }

void SwarmRangeKeepCircleMove::leave_() {}

bool SwarmRangeKeepCircleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd48u, 0x1048dd44u, 0x10161a68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10161a58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10161a48u>>(type);
}

BOTW_EXPORT(0x0290cfd8, &SwarmRangeKeepCircleMove::loadParams_);

BOTW_EXPORT(0x0290c75c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0290c7b0, &SwarmRangeKeepCircleMove::init_);
BOTW_EXPORT(0x0290cfd4, &SwarmRangeKeepCircleMove::leave_);
BOTW_EXPORT(0x0290d560, &SwarmRangeKeepCircleMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
