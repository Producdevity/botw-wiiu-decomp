// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDestinationTurn.h"

namespace uking::action {

bool PlayerDestinationTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048feccu, 0x10490f70u, 0x101ccfa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ccf90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ccf80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ccf70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ccf60u>>(type);
}

bool PlayerDestinationTurn::isChangeable() const { return false; }

void PlayerDestinationTurn::loadParams_() {
    getDynamicParam(&mDestPosX_d, "DestPosX");
    getDynamicParam(&mDestPosY_d, "DestPosY");
    getDynamicParam(&mDestPosZ_d, "DestPosZ");
}

BOTW_EXPORT(0x02c81c48, &PlayerDestinationTurn::loadParams_);
BOTW_EXPORT(0x02c826c0, &PlayerDestinationTurn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c82800, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c851f4, &PlayerDestinationTurn::isChangeable);

} // namespace uking::action
