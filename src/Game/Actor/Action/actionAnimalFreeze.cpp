// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalFreeze.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AnimalFreeze::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487490u, 0x10487494u, 0x10017698u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487488u, 0x1048748cu, 0x10017688u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10017678u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10017668u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10017658u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10017648u>>(type);
}

bool AnimalFreeze::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02283b44u, this, heap);
}
void AnimalFreeze::loadParams_() { botw::abi::tail_call<void>(0x022840fcu, this); }

BOTW_EXPORT(0x020c4138, &AnimalFreeze::init_);
BOTW_EXPORT(0x020c4308, &AnimalFreeze::loadParams_);
BOTW_EXPORT(0x020c40e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02283af0u>);
BOTW_EXPORT(0x020c45d4, &AnimalFreeze::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020c4080, &constructActionWithPad<AnimalFreeze, 0x100176f0u, 0x02283a0cu, 0x2cu>);

} // namespace uking::action
