// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantBattleCloseWalk.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GiantBattleCloseWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890e8u, 0x104890ecu, 0x10063e64u>,
        sead::RuntimeTypeInfo::TypeNode<0x104890d8u, 0x104890dcu, 0x10063e54u>,
        sead::RuntimeTypeInfo::TypeNode<0x104878a8u, 0x104878a4u, 0x10063e44u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a8u, 0x104877a4u, 0x10063e34u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a0u, 0x1048779cu, 0x10063e24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10063e14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10063e04u>>(type);
}

bool GiantBattleCloseWalk::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0225953cu, this, heap);
}
void GiantBattleCloseWalk::calc_() { botw::abi::tail_call<void>(0x02259544u, this); }
void GiantBattleCloseWalk::leave_() { botw::abi::tail_call<void>(0x02259548u, this); }
void GiantBattleCloseWalk::loadParams_() { botw::abi::tail_call<void>(0x0225954cu, this); }

void GiantBattleCloseWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02259540u, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10063e78u), 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x02259888, &GiantBattleCloseWalk::enter_);
BOTW_EXPORT(0x02259884, &GiantBattleCloseWalk::init_);
BOTW_EXPORT(0x022598d8, &GiantBattleCloseWalk::calc_);
BOTW_EXPORT(0x022598dc, &GiantBattleCloseWalk::leave_);
BOTW_EXPORT(0x022598e0, &GiantBattleCloseWalk::loadParams_);
BOTW_EXPORT(0x02259830, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022594e8u>);
BOTW_EXPORT(0x02259990, &GiantBattleCloseWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022597cc,
            &constructActionWithPad<GiantBattleCloseWalk, 0x10063e84u, 0x0225947cu, 0x6cu>);

} // namespace uking::action
