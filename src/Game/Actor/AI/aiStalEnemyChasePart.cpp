#include "Game/Actor/AI/aiStalEnemyChasePart.h"

namespace uking::ai {

bool StalEnemyChasePart::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc10u, 0x1048dc14u, 0x1015cad8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015cac8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015cab8u>>(type);
}

void StalEnemyChasePart::loadParams_() {
    getDynamicParam(&mIsCarried_d, "IsCarried");
    getDynamicParam(&mIsCarriedByPlayer_d, "IsCarriedByPlayer");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x028ec3f4, &StalEnemyChasePart::loadParams_);
BOTW_EXPORT(0x028eba84, (&constructAiZero<StalEnemyChasePart, kAiCtor, 0x1015cc9cu>));
BOTW_EXPORT(0x028ebb10, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028ecfcc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028ed008, &aiPostLeave);
BOTW_EXPORT(0x028ed014, &StalEnemyChasePart::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
