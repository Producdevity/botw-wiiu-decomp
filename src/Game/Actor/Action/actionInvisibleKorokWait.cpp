// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionInvisibleKorokWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void InvisibleKorokWait::loadParams_() {
    getStaticParam(&mSpeedDecreRate_s, "SpeedDecreRate");
    getDynamicParam(&mDynStopTime_d, "DynStopTime");
}

bool InvisibleKorokWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104896c0u, 0x104896c4u, 0x10072760u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10072750u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10072740u>>(type);
}

void InvisibleKorokWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<f32>(this, 0x18, 0.0f);
}

void InvisibleKorokWait::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        f32 fval_2 = detail::readField<f32>(this, 0x18);
        f32 fval_3 = detail::readField<f32>(detail::ptrOf(mDynStopTime_d), 0x0);
        if (fval_2 < fval_3) {
            detail::writeField<f32>(this, 0x18, (fval_2 + 1.0f));
            return;
        }
        mFlags.set(Flag_Changeable);
        detail::setFinished(this);
        return;
    } else {
        botw::abi::call<void>(0x0344ae90u, res_1, detail::globalPtr(0x10549dd0u));
        f32 fval_5 = detail::readField<f32>(this, 0x18);
        f32 fval_6 = detail::readField<f32>(detail::ptrOf(mDynStopTime_d), 0x0);
        if (fval_5 < fval_6) {
            detail::writeField<f32>(this, 0x18, (fval_5 + 1.0f));
            return;
        }
        mFlags.set(Flag_Changeable);
        detail::setFinished(this);
        return;
    }
}

BOTW_EXPORT(0x022ac8c0, &InvisibleKorokWait::enter_);
BOTW_EXPORT(0x022ac8d0, &InvisibleKorokWait::calc_);
BOTW_EXPORT(0x022ac864, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022ac964, &InvisibleKorokWait::loadParams_);
BOTW_EXPORT(0x022acd9c, &InvisibleKorokWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
