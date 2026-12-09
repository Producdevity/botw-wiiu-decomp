// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkPreJump.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkPreJump::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d38u, 0x10488d3cu, 0x100581f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100581e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100581d0u>>(type);
}

BOTW_EXPORT(0x0221aab4, &constructAction<ForkPreJump, 0x10058208u>);
BOTW_EXPORT(0x0221ab18, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0221acac, &ForkPreJump::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
