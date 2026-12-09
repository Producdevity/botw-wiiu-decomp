// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDestinationTurnRefActor.h"

namespace uking::action {

void PlayerDestinationTurnRefActor::loadParams_() { getDynamicParam(&mUniqName_d, "UniqName"); }

void PlayerDestinationTurnRefActor::leave_() {}

bool PlayerDestinationTurnRefActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fed0u, 0x10490f74u, 0x101cd180u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cd170u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cd150u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cd140u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cd130u>>(type);
}

bool PlayerDestinationTurnRefActor::isChangeable() const { return false; }

BOTW_EXPORT(0x02c82ff8, &PlayerDestinationTurnRefActor::loadParams_);

BOTW_EXPORT(0x02c82ff4, &PlayerDestinationTurnRefActor::leave_);
BOTW_EXPORT(0x02c83740, &PlayerDestinationTurnRefActor::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c838e4, &PlayerDestinationTurnRefActor::isChangeable);

} // namespace uking::action
