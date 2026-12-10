// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSeqNoWeaponAttack.h"

namespace uking::action {

bool ForkSeqNoWeaponAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d84u, 0x10488d88u, 0x1005894cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x1005893cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005892cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005891cu>>(type);
}

void ForkSeqNoWeaponAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021f5eccu, this, params);
}

BOTW_EXPORT(0x0221c7a8, &ForkSeqNoWeaponAttack::enter_);
BOTW_EXPORT(0x0221cc58, &ForkSeqNoWeaponAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
