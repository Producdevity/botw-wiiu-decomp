// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiConditionMoveActionSelect.h"

namespace uking::ai {

void ConditionMoveActionSelect::loadParams_() {
    getStaticParam(&mCheckLineReachable_s, "CheckLineReachable");
    getDynamicParam(&mDistanceKept_d, "DistanceKept");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool ConditionMoveActionSelect::init_(sead::Heap* heap) { return true; }

void ConditionMoveActionSelect::leave_() {}

bool ConditionMoveActionSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b8d0u, 0x1048b8d4u, 0x100dd510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dd500u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dd4f0u>>(type);
}

BOTW_EXPORT(0x025523d0, &ConditionMoveActionSelect::loadParams_);

BOTW_EXPORT(0x02551db8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02551e0c, &ConditionMoveActionSelect::init_);
BOTW_EXPORT(0x025523cc, &ConditionMoveActionSelect::leave_);
BOTW_EXPORT(0x02553098, &ConditionMoveActionSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
