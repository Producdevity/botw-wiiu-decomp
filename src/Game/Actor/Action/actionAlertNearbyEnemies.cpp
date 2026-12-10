// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAlertNearbyEnemies.h"

namespace uking::action {

void AlertNearbyEnemies::loadParams_() {
    botw::abi::call<void>(0x02357398u, this); // base::loadParams_
    getStaticParam(&mAlertRange_s, "AlertRange");
    getStaticParam(&mAlertTime_s, "AlertTime");
    getStaticParam(&mNoiseLevel_s, "NoiseLevel");
    getStaticParam(&mUseNoise_s, "UseNoise");
}

bool AlertNearbyEnemies::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048736cu, 0x10487370u, 0x1001677cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487364u, 0x10487368u, 0x1001672cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x1001671cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001670cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100166fcu>>(type);
}

bool AlertNearbyEnemies::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023572e4u, this, heap);
}

BOTW_EXPORT(0x020bef94, &AlertNearbyEnemies::init_);
BOTW_EXPORT(0x020bf33c, &AlertNearbyEnemies::loadParams_);

BOTW_EXPORT(0x020bf4ec, &AlertNearbyEnemies::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
