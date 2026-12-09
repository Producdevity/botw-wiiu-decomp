// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysColTgOff.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkAlwaysColTgOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887f4u, 0x104887f8u, 0x1004b298u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004b288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004b278u>>(type);
}

BOTW_EXPORT(0x021e3eec, &constructAction<ForkAlwaysColTgOff, 0x1004b2b0u>);
BOTW_EXPORT(0x021e3f50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e40d8, &ForkAlwaysColTgOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
