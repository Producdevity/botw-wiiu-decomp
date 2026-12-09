// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHoldUpDRC.h"

namespace uking::action {

void PlayerHoldUpDRC::loadParams_() {
    getDynamicParam(&mIsContinued_d, "IsContinued");
    getDynamicParam(&mASName_d, "ASName");
}

void PlayerHoldUpDRC::leave_() {}

bool PlayerHoldUpDRC::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff4cu, 0x10490fecu, 0x101d0de0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d0dd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d0dc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d0db0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d0da0u>>(type);
}

bool PlayerHoldUpDRC::isChangeable() const { return false; }

BOTW_EXPORT(0x02c9a898, &PlayerHoldUpDRC::loadParams_);

BOTW_EXPORT(0x02c9a894, &PlayerHoldUpDRC::leave_);
BOTW_EXPORT(0x02c9b16c, &PlayerHoldUpDRC::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c9b2ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c9b300, &PlayerHoldUpDRC::isChangeable);

} // namespace uking::action
