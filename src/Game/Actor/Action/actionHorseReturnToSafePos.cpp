// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseReturnToSafePos.h"

namespace uking::action {

bool HorseReturnToSafePos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489450u, 0x10489454u, 0x1006ca58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006ca48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006ca38u>>(type);
}

bool HorseReturnToSafePos::init_(sead::Heap* heap) { return true; }

void HorseReturnToSafePos::loadParams_() {
    getStaticParam(&mStartFadeOutFrame_s, "StartFadeOutFrame");
    getStaticParam(&mHiddenFrames_s, "HiddenFrames");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02285e84, &HorseReturnToSafePos::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022857b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02285808, &HorseReturnToSafePos::init_);
BOTW_EXPORT(0x02285d18, &HorseReturnToSafePos::loadParams_);

} // namespace uking::action
