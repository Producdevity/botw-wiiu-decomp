// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerReleaseMasterSowrd.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerReleaseMasterSowrd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffdcu, 0x1049107cu, 0x101d61a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d6190u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d6180u>>(type);
}

BOTW_EXPORT(0x02cc11dc, &constructAction<PlayerReleaseMasterSowrd, 0x101d6214u>);
BOTW_EXPORT(0x02cc1240, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cc15f8, &PlayerReleaseMasterSowrd::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
