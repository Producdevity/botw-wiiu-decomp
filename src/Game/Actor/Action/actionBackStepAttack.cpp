// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackStepAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool BackStepAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487824u, 0x10487828u, 0x10020120u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487814u, 0x10487818u, 0x10020110u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048780cu, 0x10487810u, 0x10020100u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100200c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100200b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100200a8u>>(type);
}

void BackStepAttack::loadParams_() {
    botw::abi::call<void>(0x020fcac8u, this);
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mMoveDist_s, "MoveDist");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
}

void BackStepAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x020fcabcu, this);
    detail::writeField<u32>(this, 0xd0, static_cast<u32>(0xffffffffu));
    botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 4u, detail::fieldPtr(this, 0x94));
}

BOTW_EXPORT(0x020fadcc, &BackStepAttack::enter_);
BOTW_EXPORT(0x020fb240, &BackStepAttack::loadParams_);
BOTW_EXPORT(0x020fb4f0, &BackStepAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
