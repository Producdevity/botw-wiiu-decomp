// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleCloseWalk.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BattleCloseWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487914u, 0x10487918u, 0x10023b80u>,
        sead::RuntimeTypeInfo::TypeNode<0x104878a8u, 0x104878a4u, 0x10023b70u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a8u, 0x104877a4u, 0x10023b60u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a0u, 0x1048779cu, 0x10023b50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10023b40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10023b30u>>(type);
}

void BattleCloseWalk::loadParams_() { botw::abi::tail_call<void>(0x020f464cu, this); }

void BattleCloseWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0210da9cu, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10023b94u), 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x0210e5e4, &BattleCloseWalk::enter_);
BOTW_EXPORT(0x0210e63c, &BattleCloseWalk::loadParams_);
BOTW_EXPORT(0x0210e6ec, &BattleCloseWalk::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0210e86c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020f4538u>);

BOTW_EXPORT(0x0210e57c, &constructActionWithPad<BattleCloseWalk, 0x10023ba0u, 0x0210da34u, 0x68u>);

} // namespace uking::action
