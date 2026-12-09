// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWaterBulletExplode.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void RemainsWaterBulletExplode::loadParams_() {
    botw::abi::call<void>(0x021ccea8u, this); // uking::action::Explode::loadParams_
    getStaticParam(&mMaxDamage_s, "MaxDamage");
    getStaticParam(&mMinDamage_s, "MinDamage");
}

bool RemainsWaterBulletExplode::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a268u, 0x1048a26cu, 0x1009354cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104880c0u, 0x104880c4u, 0x1009353cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009352cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009351cu>>(type);
}

BOTW_EXPORT(0x0237aa5c, &RemainsWaterBulletExplode::loadParams_);

BOTW_EXPORT(0x0237a998, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021cca40u>);
BOTW_EXPORT(0x0237acb4, &RemainsWaterBulletExplode::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0237a928,
            &constructActionWithPad<RemainsWaterBulletExplode, 0x10093580u, 0x021cc944u, 0x3cu>);

} // namespace uking::action
