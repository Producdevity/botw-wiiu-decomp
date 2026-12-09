// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWillBallAttack.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WillBallAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b008u, 0x1048b00cu, 0x100bcbb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b000u, 0x1048b004u, 0x100bcba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bcb98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bcb88u>>(type);
}

BOTW_EXPORT(0x02465470, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02466430u>);
BOTW_EXPORT(0x02465748, &WillBallAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02465400, &constructActionWithPad<WillBallAttack, 0x100bcbf4u, 0x0246634cu, 0x4cu>);

} // namespace uking::action
