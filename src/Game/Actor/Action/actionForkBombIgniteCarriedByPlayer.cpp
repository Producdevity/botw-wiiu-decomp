// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkBombIgniteCarriedByPlayer.h"

namespace uking::action {

bool ForkBombIgniteCarriedByPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104889a8u, 0x104889acu, 0x1004f644u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004f634u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004f624u>>(type);
}

BOTW_EXPORT(0x021f7568, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021f7f3c, &ForkBombIgniteCarriedByPlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
