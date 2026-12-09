// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossBowChildDeviceRoot.h"

namespace uking::ai {

bool SiteBossBowChildDeviceRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dad8u, 0x1048dadcu, 0x1015509cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015508cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015507cu>>(type);
}

bool SiteBossBowChildDeviceRoot::init_(sead::Heap* heap) { return true; }

void SiteBossBowChildDeviceRoot::leave_() {}

void SiteBossBowChildDeviceRoot::loadParams_() {
    getStaticParam(&mXRotateSpeed_s, "XRotateSpeed");
    getStaticParam(&mSlowRate_s, "SlowRate");
    getMapUnitParam(&mCount_m, "Count");
}

BOTW_EXPORT(0x028af854, &SiteBossBowChildDeviceRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028acaec, &SiteBossBowChildDeviceRoot::init_);
BOTW_EXPORT(0x028aeb04, &SiteBossBowChildDeviceRoot::leave_);
BOTW_EXPORT(0x028aeb08, &SiteBossBowChildDeviceRoot::loadParams_);

} // namespace uking::ai
