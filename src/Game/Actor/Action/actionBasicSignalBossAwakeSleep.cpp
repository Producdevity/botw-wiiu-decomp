// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBasicSignalBossAwakeSleep.h"

namespace uking::action {

bool BasicSignalBossAwakeSleep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048787cu, 0x10487880u, 0x100219c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487874u, 0x10487878u, 0x10021930u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10021920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10021910u>>(type);
}

bool BasicSignalBossAwakeSleep::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02106fc4u, this, heap);
}
void BasicSignalBossAwakeSleep::loadParams_() { botw::abi::tail_call<void>(0x021070c4u, this); }

BOTW_EXPORT(0x02104e28, &BasicSignalBossAwakeSleep::init_);
BOTW_EXPORT(0x02105764, &BasicSignalBossAwakeSleep::loadParams_);
BOTW_EXPORT(0x02104dd4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02106f70u>);
BOTW_EXPORT(0x021062d4, &BasicSignalBossAwakeSleep::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
