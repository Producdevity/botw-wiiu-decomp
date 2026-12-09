// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysSetModelEffect.h"

namespace uking::action {

void ForkAlwaysSetModelEffect::loadParams_() { getStaticParam(&mTimer_s, "Timer"); }

bool ForkAlwaysSetModelEffect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048882cu, 0x10488830u, 0x1004bcc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004bcb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004bca8u>>(type);
}

BOTW_EXPORT(0x021e6314, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e6530, &ForkAlwaysSetModelEffect::loadParams_);
BOTW_EXPORT(0x021e6650, &ForkAlwaysSetModelEffect::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
