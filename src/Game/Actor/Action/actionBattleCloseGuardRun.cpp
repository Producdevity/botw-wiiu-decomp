// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleCloseGuardRun.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BattleCloseGuardRun::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104878c4u, 0x104878c8u, 0x100229d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104878a8u, 0x104878a4u, 0x100229c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a8u, 0x104877a4u, 0x100229b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a0u, 0x1048779cu, 0x100229a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10022998u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10022988u>>(type);
}

BOTW_EXPORT(0x02109754, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020f4538u>);
BOTW_EXPORT(0x021098a4, &BattleCloseGuardRun::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021096f0,
            &constructActionWithPad<BattleCloseGuardRun, 0x100229f8u, 0x0210da34u, 0x68u>);

} // namespace uking::action
