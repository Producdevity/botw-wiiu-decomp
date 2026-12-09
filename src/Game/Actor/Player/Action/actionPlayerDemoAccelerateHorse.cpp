// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDemoAccelerateHorse.h"

namespace uking::action {

void PlayerDemoAccelerateHorse::loadParams_() {
    getStaticParam(&mInputAccelerateFrame_s, "InputAccelerateFrame");
    getStaticParam(&mASName_s, "ASName");
}

bool PlayerDemoAccelerateHorse::init_(sead::Heap* heap) { return true; }

void PlayerDemoAccelerateHorse::leave_() {}

bool PlayerDemoAccelerateHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048febcu, 0x10490f60u, 0x101cc668u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cc658u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cc648u>>(type);
}

BOTW_EXPORT(0x02c7c9cc, &PlayerDemoAccelerateHorse::loadParams_);

BOTW_EXPORT(0x02c7c448, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c7c49c, &PlayerDemoAccelerateHorse::init_);
BOTW_EXPORT(0x02c7c9c8, &PlayerDemoAccelerateHorse::leave_);
BOTW_EXPORT(0x02c7cb20, &PlayerDemoAccelerateHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
