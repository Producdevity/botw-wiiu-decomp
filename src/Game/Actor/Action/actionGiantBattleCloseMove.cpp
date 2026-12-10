// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantBattleCloseMove.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GiantBattleCloseMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890e0u, 0x104890e4u, 0x10063afcu>,
        sead::RuntimeTypeInfo::TypeNode<0x104890d8u, 0x104890dcu, 0x10063aecu>,
        sead::RuntimeTypeInfo::TypeNode<0x104878a8u, 0x104878a4u, 0x10063adcu>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a8u, 0x104877a4u, 0x10063accu>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a0u, 0x1048779cu, 0x10063abcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10063aacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10063a9cu>>(type);
}

bool GiantBattleCloseMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0225953cu, this, heap);
}
void GiantBattleCloseMove::calc_() { botw::abi::tail_call<void>(0x02259544u, this); }
void GiantBattleCloseMove::leave_() { botw::abi::tail_call<void>(0x02259548u, this); }
void GiantBattleCloseMove::loadParams_() { botw::abi::tail_call<void>(0x0225954cu, this); }

void GiantBattleCloseMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02259540u, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10063b10u), 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x022591b0, &GiantBattleCloseMove::enter_);
BOTW_EXPORT(0x022591ac, &GiantBattleCloseMove::init_);
BOTW_EXPORT(0x02259200, &GiantBattleCloseMove::calc_);
BOTW_EXPORT(0x02259204, &GiantBattleCloseMove::leave_);
BOTW_EXPORT(0x02259208, &GiantBattleCloseMove::loadParams_);
BOTW_EXPORT(0x02259158, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022594e8u>);
BOTW_EXPORT(0x022592b8, &GiantBattleCloseMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022590f4,
            &constructActionWithPad<GiantBattleCloseMove, 0x10063b14u, 0x0225947cu, 0x6cu>);

} // namespace uking::action
