// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPuddle.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Puddle::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a154u, 0x1048a158u, 0x100901e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100901d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100901c0u>>(type);
}

BOTW_EXPORT(0x02365fd4, &constructAction<Puddle, 0x10090200u>);
BOTW_EXPORT(0x02366038, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023662c8, &Puddle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
