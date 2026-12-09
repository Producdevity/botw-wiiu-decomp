// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRecoverMasterSword.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool RecoverMasterSword::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a1e0u, 0x1048a1e4u, 0x10091b6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10091b5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10091b4cu>>(type);
}

BOTW_EXPORT(0x0236f8dc, &constructAction<RecoverMasterSword, 0x10091ba0u>);
BOTW_EXPORT(0x0236f940, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0236fe60, &RecoverMasterSword::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
