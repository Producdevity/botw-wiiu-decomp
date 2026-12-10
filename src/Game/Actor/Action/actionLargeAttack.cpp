// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLargeAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool LargeAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898b0u, 0x104898acu, 0x10076b58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10076b20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10076b10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10076b00u>>(type);
}

void LargeAttack::loadParams_() {
    getStaticParam(&mRotSpd_s, "RotSpd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mAttackRatio_s, "AttackRatio");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
}

void LargeAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x50), detail::ptrOf(mActor));
    detail::writeField<u32>(this, 0x74, static_cast<u32>(0u));
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10076b6cu), 0u, 0u, 0u, -1.0f);
    botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 4u, detail::fieldPtr(this, 0x2c));
}

BOTW_EXPORT(0x022cce74, &LargeAttack::enter_);
BOTW_EXPORT(0x022cd664, &LargeAttack::loadParams_);
BOTW_EXPORT(0x022cdb34, &LargeAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
