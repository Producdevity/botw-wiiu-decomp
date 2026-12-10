// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetDispHeartGauge.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SetDispHeartGauge::loadParams_() {
    getDynamicParam(&mIsDisplay_d, "IsDisplay");
    getDynamicParam(&mIsDisplayEx_d, "IsDisplayEx");
    getDynamicParam(&mIsGetDemo_d, "IsGetDemo");
}

bool SetDispHeartGauge::init_(sead::Heap* heap) { return true; }

bool SetDispHeartGauge::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a49cu, 0x1048a4a0u, 0x1009a3f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009a3e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009a3d4u>>(type);
}

bool SetDispHeartGauge::oneShot_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsDisplay_d), 0x0);
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsDisplayEx_d), 0x0);
    u8 val_3 = detail::readField<u8>(detail::ptrOf(mIsGetDemo_d), 0x0);
    botw::abi::call<void>(0x030725c0u, val_1, val_2, val_3);
    return true;
}

BOTW_EXPORT(0x023a12e4, &SetDispHeartGauge::oneShot_);
BOTW_EXPORT(0x023a132c, &SetDispHeartGauge::loadParams_);

BOTW_EXPORT(0x023a1204, &constructAction<SetDispHeartGauge, 0x1009a43cu>);
BOTW_EXPORT(0x023a1290, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a1324, &SetDispHeartGauge::init_);
BOTW_EXPORT(0x023a1b30, &SetDispHeartGauge::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
