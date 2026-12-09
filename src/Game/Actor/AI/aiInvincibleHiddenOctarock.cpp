#include "Game/Actor/AI/aiInvincibleHiddenOctarock.h"

namespace uking::ai {

bool InvincibleHiddenOctarock::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c6f4u, 0x1048c6f8u, 0x10114234u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101141fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101141ecu>>(type);
}

BOTW_EXPORT(0x026d59d4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026d5a10, &aiPostLeave);
BOTW_EXPORT(0x026d5a1c, &InvincibleHiddenOctarock::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
