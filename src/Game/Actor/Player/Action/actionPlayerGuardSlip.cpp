// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGuardSlip.h"

namespace uking::action {

bool PlayerGuardSlip::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff34u, 0x10490fd4u, 0x101d0080u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d0070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d0060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d0050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d0040u>>(type);
}

BOTW_EXPORT(0x02c956fc, &PlayerGuardSlip::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c9583c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
