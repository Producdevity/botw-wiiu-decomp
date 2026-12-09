// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalNoCheckMove.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AnimalNoCheckMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874c8u, 0x104874ccu, 0x10018130u>,
        sead::RuntimeTypeInfo::TypeNode<0x104873ccu, 0x104873d0u, 0x10018120u>,
        sead::RuntimeTypeInfo::TypeNode<0x104873c4u, 0x104873c8u, 0x10018110u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10018100u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100180f0u>>(type);
}

bool AnimalNoCheckMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020c5af8u, this, heap);
}
void AnimalNoCheckMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x020c5afcu, this, params);
}
void AnimalNoCheckMove::calc_() { botw::abi::tail_call<void>(0x020c5b00u, this); }
void AnimalNoCheckMove::leave_() { botw::abi::tail_call<void>(0x020c5b04u, this); }
void AnimalNoCheckMove::loadParams_() { botw::abi::tail_call<void>(0x020c5b08u, this); }

BOTW_EXPORT(0x020c80ac, &AnimalNoCheckMove::init_);
BOTW_EXPORT(0x020c80b0, &AnimalNoCheckMove::enter_);
BOTW_EXPORT(0x020c80b4, &AnimalNoCheckMove::calc_);
BOTW_EXPORT(0x020c80b8, &AnimalNoCheckMove::leave_);
BOTW_EXPORT(0x020c80bc, &AnimalNoCheckMove::loadParams_);
BOTW_EXPORT(0x020c8058, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020c5aa4u>);
BOTW_EXPORT(0x020c81a8, &AnimalNoCheckMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020c7ff4,
            &constructActionWithPad<AnimalNoCheckMove, 0x10018148u, 0x020c5a34u, 0x30u>);

} // namespace uking::action
