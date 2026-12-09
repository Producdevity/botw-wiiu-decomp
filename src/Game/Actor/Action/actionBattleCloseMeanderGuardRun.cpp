// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleCloseMeanderGuardRun.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BattleCloseMeanderGuardRun::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104878ecu, 0x104878f0u, 0x100230b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104878e4u, 0x104878e8u, 0x100230a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104878a8u, 0x104878a4u, 0x10023090u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a8u, 0x104877a4u, 0x10023080u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a0u, 0x1048779cu, 0x10023070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10023060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10023050u>>(type);
}

BOTW_EXPORT(0x0210beec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0210c344u>);
BOTW_EXPORT(0x0210c000, &BattleCloseMeanderGuardRun::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0210be88,
            &constructActionWithPad<BattleCloseMeanderGuardRun, 0x100230d0u, 0x0210c1c4u, 0xb0u>);

} // namespace uking::action
