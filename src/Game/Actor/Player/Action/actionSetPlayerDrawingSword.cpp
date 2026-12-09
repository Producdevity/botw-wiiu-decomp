// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionSetPlayerDrawingSword.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SetPlayerDrawingSword::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049010cu, 0x10491184u, 0x101de06cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101de05cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101de04cu>>(type);
}

BOTW_EXPORT(0x02cfea24, &constructAction<SetPlayerDrawingSword, 0x101de0e0u>);
BOTW_EXPORT(0x02cfea88, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cfee5c, &SetPlayerDrawingSword::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
