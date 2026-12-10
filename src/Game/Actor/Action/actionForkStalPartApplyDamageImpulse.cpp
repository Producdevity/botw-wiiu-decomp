// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkStalPartApplyDamageImpulse.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkStalPartApplyDamageImpulse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488df0u, 0x10488decu, 0x10059db8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10059da8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10059d98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10059d88u>>(type);
}

bool ForkStalPartApplyDamageImpulse::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221d9ecu, this, heap);
}

void ForkStalPartApplyDamageImpulse::leave_() { botw::abi::tail_call<void>(0x0221da18u, this); }

void ForkStalPartApplyDamageImpulse::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this); // base::loadParams_
    getStaticParam(&mMaxAddSpeed_s, "MaxAddSpeed");
    getStaticParam(&mSwordRate_s, "SwordRate");
    getStaticParam(&mSpearRate_s, "SpearRate");
    getStaticParam(&mLswordRate_s, "LswordRate");
    getStaticParam(&mArrowRate_s, "ArrowRate");
    getStaticParam(&mBombRate_s, "BombRate");
    getStaticParam(&mGustRate_s, "GustRate");
    getStaticParam(&mLargeAttackAddRate_s, "LargeAttackAddRate");
    getStaticParam(&mMaxAddSpeedY_s, "MaxAddSpeedY");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mRotAccRatio_s, "RotAccRatio");
    getStaticParam(&mRotAccMaxSpeedRatio_s, "RotAccMaxSpeedRatio");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mIsViewHitDir_s, "IsViewHitDir");
}

void ForkStalPartApplyDamageImpulse::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0221d9f4u, this);
    detail::writeField<u8>(this, 0x54, static_cast<u8>(0u));
    detail::writeField<f32>(this, 0x5c, 0.0f);
    detail::writeField<f32>(this, 0x60, 0.0f);
    detail::writeField<f32>(this, 0x58, 0.0f);
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x70), detail::ptrOf(mActor));
}

BOTW_EXPORT(0x022222a8, &ForkStalPartApplyDamageImpulse::enter_);
BOTW_EXPORT(0x02222ca8, &ForkStalPartApplyDamageImpulse::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02222250, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221d998u>);
BOTW_EXPORT(0x022222a4, &ForkStalPartApplyDamageImpulse::init_);
BOTW_EXPORT(0x02222974, &ForkStalPartApplyDamageImpulse::leave_);
BOTW_EXPORT(0x02222978, &ForkStalPartApplyDamageImpulse::loadParams_);

} // namespace uking::action
