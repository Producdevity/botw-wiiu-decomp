// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoVisibleOff.h"

namespace uking::action {

bool DemoVisibleOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd04u, 0x104925d8u, 0x10281548u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10281538u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10281528u>>(type);
}

BOTW_EXPORT(0x031135a8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03113fac, &DemoVisibleOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
