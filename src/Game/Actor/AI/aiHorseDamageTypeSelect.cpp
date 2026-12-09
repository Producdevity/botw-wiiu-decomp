#include "Game/Actor/AI/aiHorseDamageTypeSelect.h"

namespace uking::ai {

bool HorseDamageTypeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5b8u, 0x1048c5bcu, 0x1010f510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010f500u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010f4f0u>>(type);
}

BOTW_EXPORT(0x026b31cc, (&constructAiZero<HorseDamageTypeSelect, kAiCtor, 0x1010f548u>));
BOTW_EXPORT(0x026b3230, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026b3474, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026b34b0, &aiPostLeave);
BOTW_EXPORT(0x026b34bc, &HorseDamageTypeSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
