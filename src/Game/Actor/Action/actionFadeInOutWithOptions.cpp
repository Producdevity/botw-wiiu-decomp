// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFadeInOutWithOptions.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool FadeInOutWithOptions::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048860cu, 0x10488610u, 0x100458ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100458dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100458ccu>>(type);
}

bool FadeInOutWithOptions::init_(sead::Heap* heap) { return true; }

void FadeInOutWithOptions::loadParams_() {
    getStaticParam(&mFadeType_s, "FadeType");
    getStaticParam(&mFadeStartFrame_s, "FadeStartFrame");
    getStaticParam(&mFadeFinishFrame_s, "FadeFinishFrame");
    getStaticParam(&mToggleAttention_s, "ToggleAttention");
    getStaticParam(&mToggleAwareness_s, "ToggleAwareness");
    getStaticParam(&mToggleEffects_s, "ToggleEffects");
    getStaticParam(&mToggleCollision_s, "ToggleCollision");
    getStaticParam(&mToggleHorseOptions_s, "ToggleHorseOptions");
}

void FadeInOutWithOptions::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mFadeType_s), 0x0);
    if (val_1 != 0) {
        return;
    }
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mToggleHorseOptions_s), 0x0);
    if (val_2 == 0) {
        return;
    }
    botw::abi::tail_call<void>(0x021ce5f4u, this);
}

BOTW_EXPORT(0x021ce644, &FadeInOutWithOptions::leave_);
BOTW_EXPORT(0x021ce890, &FadeInOutWithOptions::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021cddec, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021cde40, &FadeInOutWithOptions::init_);
BOTW_EXPORT(0x021ce668, &FadeInOutWithOptions::loadParams_);

} // namespace uking::action
