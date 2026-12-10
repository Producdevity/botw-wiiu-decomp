// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleCloseMove.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BattleCloseMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104878f4u, 0x104878f8u, 0x10023494u>,
        sead::RuntimeTypeInfo::TypeNode<0x104878a8u, 0x104878a4u, 0x10023484u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a8u, 0x104877a4u, 0x10023474u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a0u, 0x1048779cu, 0x10023464u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10023454u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10023444u>>(type);
}

void BattleCloseMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0210da9cu, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100234a8u), 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x0210d764, &BattleCloseMove::enter_);
BOTW_EXPORT(0x0210d860, &BattleCloseMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0210d9e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020f4538u>);

BOTW_EXPORT(0x0210d700, &constructActionWithPad<BattleCloseMove, 0x100234acu, 0x0210da34u, 0x68u>);

} // namespace uking::action
