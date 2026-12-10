// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmDrivenMoveAttack.h"

namespace uking::action {

bool AnmDrivenMoveAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487560u, 0x10487564u, 0x10019860u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487558u, 0x1048755cu, 0x10019850u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10019840u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10019830u>>(type);
}

bool AnmDrivenMoveAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022fa484u, this, heap);
}
void AnmDrivenMoveAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022fa48cu, this, params);
}

void AnmDrivenMoveAttack::loadParams_() {
    botw::abi::call<void>(0x022fac6cu, this);
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mJustAvoidDist_s, "JustAvoidDist");
    getStaticParam(&mIsForceGuardBreak_s, "IsForceGuardBreak");
}

BOTW_EXPORT(0x020d0d74, &AnmDrivenMoveAttack::loadParams_);
BOTW_EXPORT(0x020d0b28, &AnmDrivenMoveAttack::init_);
BOTW_EXPORT(0x020d0b2c, &AnmDrivenMoveAttack::enter_);
BOTW_EXPORT(0x020d0ad4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022fa430u>);
BOTW_EXPORT(0x020d0f44, &AnmDrivenMoveAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
