// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiRemainsWaterChaseBulletRoot.h"

namespace uking::ai {

bool RemainsWaterChaseBulletRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d77cu, 0x1048d778u, 0x101495ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101495dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101495ccu>>(type);
}

bool RemainsWaterChaseBulletRoot::init_(sead::Heap* heap) {
    (void)heap;
    botw::abi::call<void>(0x037ad824u, static_cast<void*>(mActor), 64u);
    fieldAt<be<bool>>(this, 0x24) = false;
    return true;
}

void RemainsWaterChaseBulletRoot::leave_() { botw::abi::tail_call<void>(0x02868b0cu, this); }

void RemainsWaterChaseBulletRoot::loadParams_() {
    getStaticParam(&mAtkMinDamage_s, "AtkMinDamage");
    getStaticParam(&mCheckPower_s, "CheckPower");
    getStaticParam(&mHighDamageAddSpd_s, "HighDamageAddSpd");
    getStaticParam(&mLowDamageAddSpd_s, "LowDamageAddSpd");
    getStaticParam(&mShootAddSpd_s, "ShootAddSpd");
    getStaticParam(&mResetASName_s, "ResetASName");
}

BOTW_EXPORT(0x0286a5c8, &RemainsWaterChaseBulletRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02868650, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028686a4, &RemainsWaterChaseBulletRoot::init_);
BOTW_EXPORT(0x02869f08, &RemainsWaterChaseBulletRoot::leave_);
BOTW_EXPORT(0x02869f0c, &RemainsWaterChaseBulletRoot::loadParams_);
} // namespace uking::ai
