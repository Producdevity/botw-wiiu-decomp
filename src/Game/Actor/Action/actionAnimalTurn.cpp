// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalTurn.h"

namespace uking::action {

void AnimalTurn::loadParams_() {
    botw::abi::call<void>(0x02357398u, this); // base::loadParams_
    getStaticParam(&mAnimPlayRate_s, "AnimPlayRate");
    getStaticParam(&mFinishAngleRange_s, "FinishAngleRange");
    getStaticParam(&mRotateAngleMax_s, "RotateAngleMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool AnimalTurn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874ecu, 0x104874e8u, 0x100185d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487364u, 0x10487368u, 0x100185c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x100185b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100185a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10018594u>>(type);
}

bool AnimalTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023572e4u, this, heap);
}
void AnimalTurn::leave_() { botw::abi::tail_call<void>(0x02357394u, this); }

BOTW_EXPORT(0x020c9284, &AnimalTurn::init_);
BOTW_EXPORT(0x020c9ba0, &AnimalTurn::leave_);
BOTW_EXPORT(0x020c9ba4, &AnimalTurn::loadParams_);

BOTW_EXPORT(0x020c9230, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02357290u>);
BOTW_EXPORT(0x020ca024, &AnimalTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
