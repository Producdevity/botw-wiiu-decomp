// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSetComebackPosition.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkSetComebackPosition::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d8cu, 0x10488d90u, 0x10058b1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10058b0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10058afcu>>(type);
}

BOTW_EXPORT(0x0221cd54, &constructAction<ForkSetComebackPosition, 0x10058b44u>);
BOTW_EXPORT(0x0221cdb8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0221d268, &ForkSetComebackPosition::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
