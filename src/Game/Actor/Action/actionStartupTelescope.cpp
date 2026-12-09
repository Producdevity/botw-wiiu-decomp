// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStartupTelescope.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool StartupTelescope::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a970u, 0x1048a974u, 0x100a94e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a94d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a94c4u>>(type);
}

BOTW_EXPORT(0x023f9a84, &constructAction<StartupTelescope, 0x100a94fcu>);
BOTW_EXPORT(0x023f9ae8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023f9c78, &StartupTelescope::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
