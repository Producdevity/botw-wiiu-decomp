// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAirOctaFlyUp.h"

namespace uking::ai {

bool AirOctaFlyUp::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b1ccu, 0x1048b1d0u, 0x100c8020u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c8010u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c8000u>>(type);
}

bool AirOctaFlyUp::init_(sead::Heap* heap) { return true; }

void AirOctaFlyUp::loadParams_() {
    getStaticParam(&mFlyUpDuration_s, "FlyUpDuration");
    getDynamicParam(&mTargetDistance_d, "TargetDistance");
    getAITreeVariable(&mAirOctaDataMgr_a, "AirOctaDataMgr");
}

BOTW_EXPORT(0x024c56ec, &AirOctaFlyUp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024c4ad8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024c4b2c, &AirOctaFlyUp::init_);
BOTW_EXPORT(0x024c5198, &AirOctaFlyUp::loadParams_);

} // namespace uking::ai
