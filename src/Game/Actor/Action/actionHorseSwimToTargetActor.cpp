// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseSwimToTargetActor.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HorseSwimToTargetActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104895a8u, 0x104895acu, 0x1006fa64u>,
        sead::RuntimeTypeInfo::TypeNode<0x104895a0u, 0x104895a4u, 0x1006fa54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006fa44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006fa34u>>(type);
}

bool HorseSwimToTargetActor::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032d17f4u, this, heap);
}
void HorseSwimToTargetActor::calc_() { botw::abi::tail_call<void>(0x032d1abcu, this); }
void HorseSwimToTargetActor::leave_() { botw::abi::tail_call<void>(0x032d2480u, this); }

void HorseSwimToTargetActor::loadParams_() {
    botw::abi::call<void>(0x032d2510u, this);
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x0229e0d0, &HorseSwimToTargetActor::loadParams_);
BOTW_EXPORT(0x0229df08, &HorseSwimToTargetActor::init_);
BOTW_EXPORT(0x0229e0c8, &HorseSwimToTargetActor::calc_);
BOTW_EXPORT(0x0229e0cc, &HorseSwimToTargetActor::leave_);
BOTW_EXPORT(0x0229deb4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x032d17a0u>);
BOTW_EXPORT(0x0229e504, &HorseSwimToTargetActor::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0229de48,
            &constructActionWithPad<HorseSwimToTargetActor, 0x1006fa98u, 0x032d173cu, 0x0u>);

} // namespace uking::action
