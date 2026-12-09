#include "Game/Actor/AI/aiGuardFlagSelect.h"

namespace uking::ai {

bool GuardFlagSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c32cu, 0x1048c330u, 0x10105c28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10105c18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10105c08u>>(type);
}

BOTW_EXPORT(0x026721b0, (&constructAiZero<GuardFlagSelect, kAiCtor, 0x10105ca0u>));
BOTW_EXPORT(0x02672214, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0267271c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02672758, &aiPostLeave);
BOTW_EXPORT(0x02672764, &GuardFlagSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
