// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerPullSword.h"

namespace uking::action {

void PlayerPullSword::loadParams_() {
    getStaticParam(&mLifeDecInterval1_s, "LifeDecInterval1");
    getStaticParam(&mLifeDecInterval2_s, "LifeDecInterval2");
    getStaticParam(&mLifeDecInterval3_s, "LifeDecInterval3");
    getStaticParam(&mLifeDecInterval4_s, "LifeDecInterval4");
    getStaticParam(&mLifeDecInterval5_s, "LifeDecInterval5");
    getStaticParam(&mInterruptInterval_s, "InterruptInterval");
    getStaticParam(&mSuccessLife_s, "SuccessLife");
}

bool PlayerPullSword::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffd0u, 0x10491070u, 0x101d59d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d59c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d5984u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d5974u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d5964u>>(type);
}

bool PlayerPullSword::isChangeable() const { return false; }

BOTW_EXPORT(0x02cbf100, &PlayerPullSword::loadParams_);

BOTW_EXPORT(0x02cbfcb0, &PlayerPullSword::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cbfdf0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cbfe44, &PlayerPullSword::isChangeable);

} // namespace uking::action
