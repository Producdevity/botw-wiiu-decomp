// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkStalEnemyHeadShot.h"

namespace uking::action {

bool ForkStalEnemyHeadShot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488de8u, 0x10488de4u, 0x10059c0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10059bfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10059becu>>(type);
}

bool ForkStalEnemyHeadShot::init_(sead::Heap* heap) { return true; }

void ForkStalEnemyHeadShot::loadParams_() {
    getStaticParam(&mVisibleCount_s, "VisibleCount");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mUseAddVec_s, "UseAddVec");
    getStaticParam(&mHeadBoneKey_s, "HeadBoneKey");
    getStaticParam(&mAddVec_s, "AddVec");
    getStaticParam(&mRotVec_s, "RotVec");
}

BOTW_EXPORT(0x022220a0, &ForkStalEnemyHeadShot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022215fc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02221650, &ForkStalEnemyHeadShot::init_);
BOTW_EXPORT(0x02221e98, &ForkStalEnemyHeadShot::loadParams_);

} // namespace uking::action
