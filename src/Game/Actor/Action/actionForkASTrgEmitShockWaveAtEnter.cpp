// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgEmitShockWaveAtEnter.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkASTrgEmitShockWaveAtEnter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104888ecu, 0x104888f0u, 0x1004da3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104888e4u, 0x104888e8u, 0x1004da2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004da1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004da0cu>>(type);
}

bool ForkASTrgEmitShockWaveAtEnter::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02201940u, this, heap);
}
void ForkASTrgEmitShockWaveAtEnter::calc_() { botw::abi::tail_call<void>(0x02201dbcu, this); }
void ForkASTrgEmitShockWaveAtEnter::leave_() { botw::abi::tail_call<void>(0x02201e58u, this); }

void ForkASTrgEmitShockWaveAtEnter::loadParams_() {
    botw::abi::call<void>(0x02201e5cu, this);
    getStaticParam(&mOffsetPos_s, "OffsetPos");
}

BOTW_EXPORT(0x021ed854, &ForkASTrgEmitShockWaveAtEnter::loadParams_);
BOTW_EXPORT(0x021ed7ac, &ForkASTrgEmitShockWaveAtEnter::init_);
BOTW_EXPORT(0x021ed84c, &ForkASTrgEmitShockWaveAtEnter::calc_);
BOTW_EXPORT(0x021ed850, &ForkASTrgEmitShockWaveAtEnter::leave_);
BOTW_EXPORT(0x021ed758, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022012c0u>);
BOTW_EXPORT(0x021ed988, &ForkASTrgEmitShockWaveAtEnter::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x021ed6ec,
    &constructActionWithPad<ForkASTrgEmitShockWaveAtEnter, 0x1004da60u, 0x02201184u, 0x54u>);

} // namespace uking::action
