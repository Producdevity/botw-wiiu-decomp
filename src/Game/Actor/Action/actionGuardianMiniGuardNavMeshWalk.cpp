// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniGuardNavMeshWalk.h"

namespace uking::action {

bool GuardianMiniGuardNavMeshWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104892d8u, 0x104892dcu, 0x10068c94u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892d0u, 0x104892d4u, 0x10068c84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489128u, 0x1048912cu, 0x10068c74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10068c64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10068c54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10068c44u>>(type);
}

void GuardianMiniGuardNavMeshWalk::loadParams_() {
    botw::abi::call<void>(0x02306df8u, this);
    getStaticParam(&mASSlot_s, "ASSlot");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02271248, &GuardianMiniGuardNavMeshWalk::loadParams_);
BOTW_EXPORT(0x022714a0, &GuardianMiniGuardNavMeshWalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
