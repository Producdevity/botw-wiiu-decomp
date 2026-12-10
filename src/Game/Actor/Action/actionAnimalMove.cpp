// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalMove.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AnimalMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104873ccu, 0x104873d0u, 0x100179dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x104873c4u, 0x104873c8u, 0x100179ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100179bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100179acu>>(type);
}

bool AnimalMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020c5eecu, this, heap);
}
void AnimalMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x020c5ef4u, this, params);
}
void AnimalMove::calc_() { botw::abi::tail_call<void>(0x020c614cu, this); }
void AnimalMove::leave_() { botw::abi::tail_call<void>(0x020c68f0u, this); }

void AnimalMove::loadParams_() {
    botw::abi::call<void>(0x020c68f4u, this);
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mFinRadius_s, "FinRadius");
}

BOTW_EXPORT(0x020c5b08, &AnimalMove::loadParams_);
BOTW_EXPORT(0x020c5af8, &AnimalMove::init_);
BOTW_EXPORT(0x020c5afc, &AnimalMove::enter_);
BOTW_EXPORT(0x020c5b00, &AnimalMove::calc_);
BOTW_EXPORT(0x020c5b04, &AnimalMove::leave_);
BOTW_EXPORT(0x020c5aa4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020c5e98u>);
BOTW_EXPORT(0x020c5cf0, &AnimalMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020c5a34, &constructActionWithPad<AnimalMove, 0x10017a0cu, 0x020c5decu, 0x28u>);

} // namespace uking::action
