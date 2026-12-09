// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAscendingCurrentShieldable.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AscendingCurrentShieldable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486d70u, 0x10486d74u, 0x1000b044u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d68u, 0x10486d6cu, 0x1000b034u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000b024u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000b014u>>(type);
}

BOTW_EXPORT(0x0206b410, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020ea5bcu>);
BOTW_EXPORT(0x0206b63c, &AscendingCurrentShieldable::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0206b3ac,
            &constructActionWithPad<AscendingCurrentShieldable, 0x1000b060u, 0x020ea474u, 0x3cu>);

} // namespace uking::action
