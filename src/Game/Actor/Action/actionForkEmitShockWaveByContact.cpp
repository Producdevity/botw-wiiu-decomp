// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkEmitShockWaveByContact.h"

namespace uking::action {

bool ForkEmitShockWaveByContact::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a84u, 0x10488a88u, 0x10051d84u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888e4u, 0x104888e8u, 0x10051d74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10051d64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10051d54u>>(type);
}

BOTW_EXPORT(0x022025ec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022012c0u>);
BOTW_EXPORT(0x022028c8, &ForkEmitShockWaveByContact::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
