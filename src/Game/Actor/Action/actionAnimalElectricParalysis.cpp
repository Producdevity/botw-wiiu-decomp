// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalElectricParalysis.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AnimalElectricParalysis::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487470u, 0x10487474u, 0x10017380u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487468u, 0x1048746cu, 0x10017370u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10017360u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10017350u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10017340u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10017330u>>(type);
}

bool AnimalElectricParalysis::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022807e4u, this, heap);
}
void AnimalElectricParalysis::loadParams_() { botw::abi::tail_call<void>(0x02280d48u, this); }

BOTW_EXPORT(0x020c3688, &AnimalElectricParalysis::init_);
BOTW_EXPORT(0x020c3858, &AnimalElectricParalysis::loadParams_);
BOTW_EXPORT(0x020c3634, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02280790u>);
BOTW_EXPORT(0x020c3b24, &AnimalElectricParalysis::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020c35d0,
            &constructActionWithPad<AnimalElectricParalysis, 0x100173d8u, 0x022806acu, 0x2cu>);

} // namespace uking::action
