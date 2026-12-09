// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDropCreateForReplace.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DropCreateForReplace::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488040u, 0x10488044u, 0x1003507cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003506cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003505cu>>(type);
}

BOTW_EXPORT(0x0217071c, &constructAction<DropCreateForReplace, 0x10035094u>);
BOTW_EXPORT(0x02170780, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021709bc, &DropCreateForReplace::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
