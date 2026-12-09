// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGanonBeastWeakPointOn.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkGanonBeastWeakPointOn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b50u, 0x10488b54u, 0x10053ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488b30u, 0x10488b34u, 0x10053ed0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10053eb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10053ea0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10053e90u>>(type);
}

BOTW_EXPORT(0x0220c228, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0220926cu>);
BOTW_EXPORT(0x0220c484, &ForkGanonBeastWeakPointOn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0220c1c4,
            &constructActionWithPad<ForkGanonBeastWeakPointOn, 0x10053f08u, 0x022091d8u, 0x1cu>);

} // namespace uking::action
