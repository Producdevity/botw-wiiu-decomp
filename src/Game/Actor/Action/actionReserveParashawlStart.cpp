// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionReserveParashawlStart.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ReserveParashawlStart::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a2f8u, 0x1048a2fcu, 0x100954d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100954c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100954b0u>>(type);
}

BOTW_EXPORT(0x023869b4, &constructAction<ReserveParashawlStart, 0x100954f4u>);
BOTW_EXPORT(0x02386a18, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02386da0, &ReserveParashawlStart::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
