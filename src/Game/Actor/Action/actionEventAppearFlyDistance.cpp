// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventAppearFlyDistance.h"

namespace uking::action {

void EventAppearFlyDistance::loadParams_() {
    getDynamicParam(&mGameDataFloatDistance_d, "GameDataFloatDistance");
}

bool EventAppearFlyDistance::init_(sead::Heap* heap) { return true; }

bool EventAppearFlyDistance::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104882ccu, 0x104882d0u, 0x1003bdb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003bda0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003bd90u>>(type);
}

bool EventAppearFlyDistance::oneShot_() {
    botw::abi::call<void>(0x0307763cu, &mGameDataFloatDistance_d);
    return true;
}

BOTW_EXPORT(0x0219871c, &EventAppearFlyDistance::oneShot_);
BOTW_EXPORT(0x0219874c, &EventAppearFlyDistance::loadParams_);

BOTW_EXPORT(0x021986c8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02198744, &EventAppearFlyDistance::init_);
BOTW_EXPORT(0x02198d24, &EventAppearFlyDistance::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
