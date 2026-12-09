// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSwimMove.h"

namespace uking::action {

void PlayerSwimMove::loadParams_() {
    getStaticParam(&mMaxSpeedF_s, "MaxSpeedF");
    getStaticParam(&mMaxSpeedS_s, "MaxSpeedS");
    getStaticParam(&mMaxSpeedB_s, "MaxSpeedB");
    getStaticParam(&mMaxSpeedDash_s, "MaxSpeedDash");
    getStaticParam(&mEnergyMove_s, "EnergyMove");
    getStaticParam(&mEnergyDash_s, "EnergyDash");
    getStaticParam(&mDecSpeedRate_s, "DecSpeedRate");
}

bool PlayerSwimMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490074u, 0x10491110u, 0x101da960u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101da950u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101da940u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101da930u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101da920u>>(type);
}

bool PlayerSwimMove::isChangeable() const { return true; }

void PlayerSwimMove::leave_() {}

BOTW_EXPORT(0x02ce4a8c, &PlayerSwimMove::loadParams_);

BOTW_EXPORT(0x02ce4e64, &PlayerSwimMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce4fa4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02ce4ff8, &PlayerSwimMove::isChangeable);
BOTW_EXPORT(0x02ce5000, &PlayerSwimMove::leave_);

} // namespace uking::action
