// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionJumpAttack.h"

namespace uking::action {

void JumpAttack::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
    getStaticParam(&mIsForceGuardBreak_s, "IsForceGuardBreak");
}

bool JumpAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104897e0u, 0x104897dcu, 0x10073cc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10073c8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10073c7cu>>(type);
}

void JumpAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x026dcc24u, this, params);
}

BOTW_EXPORT(0x026dcccc, &JumpAttack::enter_);
BOTW_EXPORT(0x022bbd78, &JumpAttack::loadParams_);
BOTW_EXPORT(0x022bc30c, &JumpAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026dd6ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::action
