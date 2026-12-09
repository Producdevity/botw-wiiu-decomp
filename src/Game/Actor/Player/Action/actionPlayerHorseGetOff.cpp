// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHorseGetOff.h"

namespace uking::action {

void PlayerHorseGetOff::loadParams_() { getStaticParam(&mSideFallSpeed_s, "SideFallSpeed"); }

bool PlayerHorseGetOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff50u, 0x10490ff0u, 0x101d0facu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d0f9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d0f7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d0f6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d0f5cu>>(type);
}

bool PlayerHorseGetOff::isChangeable() const { return false; }

BOTW_EXPORT(0x02c9c45c, &PlayerHorseGetOff::loadParams_);

BOTW_EXPORT(0x02c9c7e4, &PlayerHorseGetOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c9c924, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c9c978, &PlayerHorseGetOff::isChangeable);

} // namespace uking::action
