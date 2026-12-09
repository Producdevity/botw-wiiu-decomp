// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirOctaReactionKorog.h"

namespace uking::action {

void AirOctaReactionKorog::loadParams_() {
    getStaticParam(&mEndState_s, "EndState");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mAS_s, "AS");
}

bool AirOctaReactionKorog::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487308u, 0x10487304u, 0x10015dfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10015decu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10015ddcu>>(type);
}

BOTW_EXPORT(0x020bc24c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020bc5d0, &AirOctaReactionKorog::loadParams_);
BOTW_EXPORT(0x020bc92c, &AirOctaReactionKorog::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
