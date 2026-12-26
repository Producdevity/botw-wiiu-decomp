// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionUKingEmitEffectLoopAction.h"
#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/cameraCut.h"

namespace uking::action {

void UKingEmitEffectLoopAction::loadParams_() {
    getDynamicParam(&mScale_d, "Scale");
    getDynamicParam(&mX_d, "X");
    getDynamicParam(&mY_d, "Y");
    getDynamicParam(&mZ_d, "Z");
    getDynamicParam(&mRX_d, "RX");
    getDynamicParam(&mRY_d, "RY");
    getDynamicParam(&mRZ_d, "RZ");
    getDynamicParam(&mR_d, "R");
    getDynamicParam(&mG_d, "G");
    getDynamicParam(&mB_d, "B");
    getDynamicParam(&mA_d, "A");
    getDynamicParam(&mNoFade_d, "NoFade");
    getDynamicParam(&mOverWrite_d, "OverWrite");
    getDynamicParam(&mCutChangeReset_d, "CutChangeReset");
    getDynamicParam(&mActor_d, "Actor");
    getDynamicParam(&mInstanceName_d, "InstanceName");
    getDynamicParam(&mELinkKey_d, "ELinkKey");
    getDynamicParam(&mOption_d, "Option");
}

bool UKingEmitEffectLoopAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad94u, 0x1048ad98u, 0x100b5654u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b55dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b55ccu>>(type);
}

void UKingEmitEffectLoopAction::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0243c110u, this, params);
}

void UKingEmitEffectLoopAction::calc_() {
    constexpr u32 kKillLog = 0x100b56d0u;
    constexpr u32 kEmit = 0x0243c110u;
    if (!detail::readBool(*mCutChangeReset_d) || !actor::isCameraCut())
        return;
    mEffect.kill(kKillLog);
    mEffect.reset();
    botw::abi::call<void>(kEmit, this);
}

void UKingEmitEffectLoopAction::leave_() {
    constexpr u32 kFadeLog = 0x100b56b8u;
    if (!detail::readBool(*mNoFade_d))
        mEffect.fade(kFadeLog);
}

BOTW_EXPORT(0x0243cb74, &UKingEmitEffectLoopAction::enter_);
BOTW_EXPORT(0x0243c0b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0243ccf8, &UKingEmitEffectLoopAction::loadParams_);
BOTW_EXPORT(0x0243f190, &UKingEmitEffectLoopAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0243cb78, &UKingEmitEffectLoopAction::calc_);
BOTW_EXPORT(0x0243cc4c, &UKingEmitEffectLoopAction::leave_);

} // namespace uking::action
