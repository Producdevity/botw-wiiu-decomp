// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMoveToTarget.h"

namespace uking::action {

bool GuardianMoveToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489350u, 0x1048934cu, 0x10069cfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048926cu, 0x10489270u, 0x10069cecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10069cdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10069cccu>>(type);
}

BOTW_EXPORT(0x02277c5c, &GuardianMoveToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
