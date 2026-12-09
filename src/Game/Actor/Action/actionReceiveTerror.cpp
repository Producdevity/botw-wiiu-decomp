// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionReceiveTerror.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ReceiveTerror::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a1d8u, 0x1048a1dcu, 0x10091a04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100919f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100919e4u>>(type);
}

BOTW_EXPORT(0x0236f5e8, &constructAction<ReceiveTerror, 0x10091a4cu>);
BOTW_EXPORT(0x0236f64c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0236f820, &ReceiveTerror::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
