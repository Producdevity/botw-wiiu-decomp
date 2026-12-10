// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkDynActorNoTargetSelf.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkDynActorNoTargetSelf::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a54u, 0x10488a58u, 0x10050f6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488a4cu, 0x10488a50u, 0x10050f5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10050f4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10050f3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10050f2cu>>(type);
}

bool ForkDynActorNoTargetSelf::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02202afcu, this, heap);
}
void ForkDynActorNoTargetSelf::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02202b00u, this, params);
}
void ForkDynActorNoTargetSelf::calc_() { botw::abi::tail_call<void>(0x02202b04u, this); }
void ForkDynActorNoTargetSelf::leave_() { botw::abi::tail_call<void>(0x02202b54u, this); }

void ForkDynActorNoTargetSelf::loadParams_() {
    botw::abi::call<void>(0x02202b58u, this);
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x021fe098, &ForkDynActorNoTargetSelf::loadParams_);
BOTW_EXPORT(0x021fe088, &ForkDynActorNoTargetSelf::init_);
BOTW_EXPORT(0x021fe08c, &ForkDynActorNoTargetSelf::enter_);
BOTW_EXPORT(0x021fe090, &ForkDynActorNoTargetSelf::calc_);
BOTW_EXPORT(0x021fe094, &ForkDynActorNoTargetSelf::leave_);
BOTW_EXPORT(0x021fe034, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02202aa8u>);
BOTW_EXPORT(0x021fe7d0, &ForkDynActorNoTargetSelf::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021fdfc8,
            &constructActionWithPad<ForkDynActorNoTargetSelf, 0x10050facu, 0x02202a44u, 0x8u>);

} // namespace uking::action
