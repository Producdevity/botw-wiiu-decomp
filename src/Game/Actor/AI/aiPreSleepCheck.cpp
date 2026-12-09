#include "Game/Actor/AI/aiPreSleepCheck.h"

namespace uking::ai {

bool PreSleepCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d058u, 0x1048d05cu, 0x10137710u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10137700u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101376f0u>>(type);
}

BOTW_EXPORT(0x027ea3dc, (&constructAiZero<PreSleepCheck, kAiCtor, 0x10137778u>));
BOTW_EXPORT(0x027ea44c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027eac40, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027eac7c, &aiPostLeave);
BOTW_EXPORT(0x027eac88, &PreSleepCheck::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
