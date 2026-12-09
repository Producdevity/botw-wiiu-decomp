// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossDemoWarp.h"

namespace uking::action {

bool LastBossDemoWarp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898d0u, 0x104898ccu, 0x10077380u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10077370u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10077360u>>(type);
}

bool LastBossDemoWarp::init_(sead::Heap* heap) { return true; }

void LastBossDemoWarp::loadParams_() {
    getStaticParam(&mWarpTime_s, "WarpTime");
    getStaticParam(&mIsUpdateHomePos_s, "IsUpdateHomePos");
    getStaticParam(&mWarpAnchorUniqName_s, "WarpAnchorUniqName");
}

BOTW_EXPORT(0x022d0c7c, &LastBossDemoWarp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022cfeb0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022cff04, &LastBossDemoWarp::init_);
BOTW_EXPORT(0x022d0920, &LastBossDemoWarp::loadParams_);

} // namespace uking::action
