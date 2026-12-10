// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionControllerRumble.h"

namespace uking::action {

bool ControllerRumble::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d00u, 0x10487d04u, 0x1002d34cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002d33cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002d32cu>>(type);
}

void ControllerRumble::loadParams_() {
    getStaticParam(&mPattern_s, "Pattern");
    getDynamicParam(&mCount_d, "Count");
}

BOTW_EXPORT(0x02148e34, &ControllerRumble::loadParams_);
BOTW_EXPORT(0x0214927c, &ControllerRumble::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02149338, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
