// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSeqNoWeaponAttack.h"

#include "Game/Actor/Action/actionCommon.h"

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

void ForkSeqNoWeaponAttack::calc_() {
    botw::abi::tail_call<void>(0x02b55550u, detail::fieldPtr(this, 0x40));
}

void ForkSeqNoWeaponAttack::leave_() {
    botw::abi::tail_call<void>(0x02b5570cu, detail::fieldPtr(this, 0x40));
}

BOTW_EXPORT(0x0221c7ac, &ForkSeqNoWeaponAttack::calc_);
BOTW_EXPORT(0x0221c7b4, &ForkSeqNoWeaponAttack::leave_);
BOTW_EXPORT(0x0221c7a8, &ForkSeqNoWeaponAttack::enter_);
BOTW_EXPORT(0x0221cc58, &ForkSeqNoWeaponAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
