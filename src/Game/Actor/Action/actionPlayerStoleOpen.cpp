// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerStoleOpen.h"

namespace uking::action {

void PlayerStoleOpen::loadParams_() {
    botw::abi::call<void>(0x02118ee8u, this); // base::loadParams_
    getStaticParam(&mEnlargeSpd_s, "EnlargeSpd");
}

bool PlayerStoleOpen::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a0d4u, 0x1048a0d8u, 0x1008ede8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487a38u, 0x10487a3cu, 0x1008edd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487a28u, 0x10487a2cu, 0x1008edc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1008edb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008ed98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008ed88u>>(type);
}

BOTW_EXPORT(0x0235e9b8, &PlayerStoleOpen::loadParams_);

BOTW_EXPORT(0x0235eb08, &PlayerStoleOpen::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
