// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSpearChangeWaterLevel.h"

namespace uking::action {

bool SiteBossSpearChangeWaterLevel::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7acu, 0x1048a7a8u, 0x100a427cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a426cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a425cu>>(type);
}

bool SiteBossSpearChangeWaterLevel::init_(sead::Heap* heap) { return true; }

void SiteBossSpearChangeWaterLevel::loadParams_() {
    getStaticParam(&mIsSignalOn_s, "IsSignalOn");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x023d9acc, &SiteBossSpearChangeWaterLevel::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023d90c0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023d9114, &SiteBossSpearChangeWaterLevel::init_);
BOTW_EXPORT(0x023d9790, &SiteBossSpearChangeWaterLevel::loadParams_);

} // namespace uking::action
