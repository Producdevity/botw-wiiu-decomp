// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKorokTargetWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool KorokTargetWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489890u, 0x10489894u, 0x10076440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10076430u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10076420u>>(type);
}

void KorokTargetWait::loadParams_() {
    getStaticParam(&mSpeedDecreRate_s, "SpeedDecreRate");
    getDynamicParam(&mDynStopTime_d, "DynStopTime");
}

void KorokTargetWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<f32>(this, 0x18, 0.0f);
}

void KorokTargetWait::calc_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    botw::abi::call<void>(0x03489708u, val_1, detail::globalPtr(0x10549dd0u), 1.1920929e-07f);
    f32 fval_2 = detail::readField<f32>(this, 0x18);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mDynStopTime_d), 0x0);
    if (fval_2 < fval_3) {
        detail::writeField<f32>(this, 0x18, (fval_2 + 1.0f));
        return;
    }
    mFlags.set(Flag_Changeable);
    detail::setFinished(this);
}

BOTW_EXPORT(0x022ca2b0, &KorokTargetWait::enter_);
BOTW_EXPORT(0x022ca2c0, &KorokTargetWait::calc_);
BOTW_EXPORT(0x022ca354, &KorokTargetWait::loadParams_);
BOTW_EXPORT(0x022ca254, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022ca974, &KorokTargetWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
