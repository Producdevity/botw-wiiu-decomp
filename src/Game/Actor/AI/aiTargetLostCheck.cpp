// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTargetLostCheck.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool TargetLostCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048def4u, 0x1048def8u, 0x10167468u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10167458u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10167448u>>(type);
}

bool TargetLostCheck::init_(sead::Heap* heap) { return true; }

void TargetLostCheck::leave_() {}

void TargetLostCheck::loadParams_() {
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mIsLostByScaffold_s, "IsLostByScaffold");
    getStaticParam(&mIsLostByTeached_s, "IsLostByTeached");
}

bool TargetLostCheck::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool TargetLostCheck::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x02926b24, &TargetLostCheck::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029265d8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0292662c, &TargetLostCheck::init_);
BOTW_EXPORT(0x029269bc, &TargetLostCheck::leave_);
BOTW_EXPORT(0x029269c0, &TargetLostCheck::loadParams_);

BOTW_EXPORT(0x02926be0, &TargetLostCheck::isFinished);
BOTW_EXPORT(0x02926c44, &TargetLostCheck::isFailed);

} // namespace uking::ai
