// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTakeoffFromCeilLookTarget.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool TakeoffFromCeilLookTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aba0u, 0x1048ab9cu, 0x100afcb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ab98u, 0x1048ab94u, 0x100afca0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100afc90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100afc80u>>(type);
}

bool TakeoffFromCeilLookTarget::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0241d154u, this, heap);
}
void TakeoffFromCeilLookTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0241d15cu, this, params);
}
void TakeoffFromCeilLookTarget::leave_() { botw::abi::tail_call<void>(0x0241d740u, this); }

void TakeoffFromCeilLookTarget::loadParams_() {
    botw::abi::call<void>(0x0241d744u, this);
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0241dd04, &TakeoffFromCeilLookTarget::loadParams_);
BOTW_EXPORT(0x0241daa8, &TakeoffFromCeilLookTarget::init_);
BOTW_EXPORT(0x0241daac, &TakeoffFromCeilLookTarget::enter_);
BOTW_EXPORT(0x0241dd00, &TakeoffFromCeilLookTarget::leave_);
BOTW_EXPORT(0x0241da54, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0241d100u>);
BOTW_EXPORT(0x0241e138, &TakeoffFromCeilLookTarget::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0241d9e8,
            &constructActionWithPad<TakeoffFromCeilLookTarget, 0x100afce4u, 0x0241d048u, 0x48u>);

} // namespace uking::action
