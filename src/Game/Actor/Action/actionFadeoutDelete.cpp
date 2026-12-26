// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFadeoutDelete.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool FadeoutDelete::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488614u, 0x10488618u, 0x10045ad0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10045ac0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10045ab0u>>(type);
}

bool FadeoutDelete::init_(sead::Heap* heap) { return true; }

void FadeoutDelete::leave_() {}

void FadeoutDelete::loadParams_() {
    getStaticParam(&mFadeoutTime_s, "FadeoutTime");
    getStaticParam(&mDeleteType_s, "DeleteType");
}

void FadeoutDelete::calc_() {
    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x18));
    f32 fval_1 = detail::readField<f32>(this, 0x18);
    if (fval_1 > 1.1920929e-07f) {
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mDeleteType_s), 0x0);
    if (val_2 != 1u) {
        botw::abi::call<void>(0x03797a04u, detail::ptrOf(mActor), 1u, 0u, 0x0u);
        return;
    } else {
        botw::abi::call<void>(0x03797a04u, detail::ptrOf(mActor), 4u, 0u, 0x0u);
        return;
    }
}

BOTW_EXPORT(0x021cea60, &FadeoutDelete::calc_);
BOTW_EXPORT(0x021cec38, &FadeoutDelete::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021cecf4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021ce9e8, &FadeoutDelete::init_);
BOTW_EXPORT(0x021ceae0, &FadeoutDelete::leave_);
BOTW_EXPORT(0x021ceae4, &FadeoutDelete::loadParams_);

} // namespace uking::action
