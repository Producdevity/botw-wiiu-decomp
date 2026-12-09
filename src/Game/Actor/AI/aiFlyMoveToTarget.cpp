// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFlyMoveToTarget.h"

namespace uking::ai {

void FlyMoveToTarget::loadParams_() {
    getStaticParam(&mMoveFailCount_s, "MoveFailCount");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mOffsetHeight_s, "OffsetHeight");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool FlyMoveToTarget::init_(sead::Heap* heap) { return true; }

void FlyMoveToTarget::leave_() {}

bool FlyMoveToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bfdcu, 0x1048bfe0u, 0x100f81c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f81b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f81a8u>>(type);
}

BOTW_EXPORT(0x0261c640, &FlyMoveToTarget::loadParams_);

BOTW_EXPORT(0x0261b0c8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0261b11c, &FlyMoveToTarget::init_);
BOTW_EXPORT(0x0261c63c, &FlyMoveToTarget::leave_);
BOTW_EXPORT(0x0261cda0, &FlyMoveToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
