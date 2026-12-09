// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideLookWait.h"

namespace uking::action {

bool HorseRideLookWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104894e8u, 0x104894ecu, 0x1006e3f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006e3e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006e3d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006e3c0u>>(type);
}

bool HorseRideLookWait::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02296accu, this, heap);
}

BOTW_EXPORT(0x022989d0, &HorseRideLookWait::init_);
BOTW_EXPORT(0x0229897c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02296800u>);
BOTW_EXPORT(0x02298f14, &HorseRideLookWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
