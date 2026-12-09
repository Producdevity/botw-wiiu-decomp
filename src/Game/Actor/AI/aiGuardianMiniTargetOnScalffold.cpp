#include "Game/Actor/AI/aiGuardianMiniTargetOnScalffold.h"

namespace uking::ai {

bool GuardianMiniTargetOnScalffold::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c4f0u, 0x1048c4ecu, 0x1010c174u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010c164u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010c154u>>(type);
}

BOTW_EXPORT(0x0269e908, (&constructAiZero<GuardianMiniTargetOnScalffold, kAiCtor, 0x1010c20cu>));
BOTW_EXPORT(0x0269e994, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0269f5ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0269f628, &aiPostLeave);
BOTW_EXPORT(0x0269f634, &GuardianMiniTargetOnScalffold::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
