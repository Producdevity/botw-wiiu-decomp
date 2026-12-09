// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAttackGraveChase.h"

namespace uking::ai {

bool AttackGraveChase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b53cu, 0x1048b538u, 0x100d1f40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d1f30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d1f20u>>(type);
}

bool AttackGraveChase::init_(sead::Heap* heap) { return true; }

void AttackGraveChase::leave_() {}

void AttackGraveChase::loadParams_() {
    getStaticParam(&mActionTime_s, "ActionTime");
    getStaticParam(&mNearTime_s, "NearTime");
    getStaticParam(&mEndHeight_s, "EndHeight");
    getStaticParam(&mEndNear_s, "EndNear");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x02506b30, &AttackGraveChase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02505c64, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02505cb8, &AttackGraveChase::init_);
BOTW_EXPORT(0x025063e0, &AttackGraveChase::leave_);
BOTW_EXPORT(0x025063e4, &AttackGraveChase::loadParams_);

} // namespace uking::ai
