// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleCloseGuardWalk.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BattleCloseGuardWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104878ccu, 0x104878d0u, 0x10022b88u>,
        sead::RuntimeTypeInfo::TypeNode<0x104878a8u, 0x104878a4u, 0x10022b78u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a8u, 0x104877a4u, 0x10022b68u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a0u, 0x1048779cu, 0x10022b58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10022b48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10022b38u>>(type);
}

bool BattleCloseGuardWalk::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0210da98u, this, heap);
}
void BattleCloseGuardWalk::calc_() { botw::abi::tail_call<void>(0x0210daa0u, this); }
void BattleCloseGuardWalk::leave_() { botw::abi::tail_call<void>(0x0210daa4u, this); }
void BattleCloseGuardWalk::loadParams_() { botw::abi::tail_call<void>(0x020f464cu, this); }

void BattleCloseGuardWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0210da9cu, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10022b9cu), 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x02109a8c, &BattleCloseGuardWalk::enter_);
BOTW_EXPORT(0x02109a88, &BattleCloseGuardWalk::init_);
BOTW_EXPORT(0x02109adc, &BattleCloseGuardWalk::calc_);
BOTW_EXPORT(0x02109ae0, &BattleCloseGuardWalk::leave_);
BOTW_EXPORT(0x02109ae4, &BattleCloseGuardWalk::loadParams_);
BOTW_EXPORT(0x02109b94, &BattleCloseGuardWalk::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02109d14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020f4538u>);

BOTW_EXPORT(0x02109a24,
            &constructActionWithPad<BattleCloseGuardWalk, 0x10022ba8u, 0x0210da34u, 0x68u>);

} // namespace uking::action
