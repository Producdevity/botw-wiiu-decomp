// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossFlyWaitTurnToTarget.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void LastBossFlyWaitTurnToTarget::loadParams_() {
    botw::abi::call<void>(0x022d1254u, this); // uking::action::LastBossFlyWait::loadParams_
    getStaticParam(&mTurnStartDiffAng_s, "TurnStartDiffAng");
    getStaticParam(&mTurnRate_s, "TurnRate");
    getStaticParam(&mTurnASName_s, "TurnASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LastBossFlyWaitTurnToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898e0u, 0x104898dcu, 0x100777a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104898d4u, 0x104898d8u, 0x10077790u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10077780u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10077770u>>(type);
}

void LastBossFlyWaitTurnToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x022d0ee4u, this, params);
    const f32 angle =
        botw::abi::call<f32>(0x03c6fcf0u, detail::fieldPtr(detail::ptrOf(mActor), 0x268));
    mInitialAngle = angle;
    mCurrentAngle = angle;
}

void LastBossFlyWaitTurnToTarget::leave_() {
    botw::abi::call<void>(0x022d11f8u, this);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        detail::writeField<u8>(this, 0xa4, static_cast<u8>(0u));
        return;
    }
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
    detail::writeField<u8>(this, 0xa4, static_cast<u8>(0u));
}

BOTW_EXPORT(0x022d1c14, &LastBossFlyWaitTurnToTarget::leave_);
BOTW_EXPORT(0x022d1c64, &LastBossFlyWaitTurnToTarget::enter_);
BOTW_EXPORT(0x022d1ca4, &LastBossFlyWaitTurnToTarget::loadParams_);

BOTW_EXPORT(0x022d1bc0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022d0e88u>);
BOTW_EXPORT(0x022d27d0, &LastBossFlyWaitTurnToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
