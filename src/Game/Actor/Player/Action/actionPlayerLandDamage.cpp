// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLandDamage.h"

namespace uking::action {

void PlayerLandDamage::loadParams_() {
    getStaticParam(&mWaitTimeMin_s, "WaitTimeMin");
    getStaticParam(&mWaitTimeMax_s, "WaitTimeMax");
    getStaticParam(&mDeadHeight_s, "DeadHeight");
    getStaticParam(&mDamageMin_s, "DamageMin");
}

bool PlayerLandDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff9cu, 0x1049103cu, 0x101d30b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d30a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d3098u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d3088u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d3078u>>(type);
}

bool PlayerLandDamage::isChangeable() const { return true; }

void PlayerLandDamage::leave_() {}

BOTW_EXPORT(0x02ca94ac, &PlayerLandDamage::loadParams_);

BOTW_EXPORT(0x02ca9824, &PlayerLandDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca9964, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02ca99b8, &PlayerLandDamage::isChangeable);
BOTW_EXPORT(0x02ca99c0, &PlayerLandDamage::leave_);

} // namespace uking::action
