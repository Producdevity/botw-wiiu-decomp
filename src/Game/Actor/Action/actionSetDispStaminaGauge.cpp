// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetDispStaminaGauge.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SetDispStaminaGauge::loadParams_() {
    getDynamicParam(&mIsDisplay_d, "IsDisplay");
    getDynamicParam(&mIsDisplayEx_d, "IsDisplayEx");
}

bool SetDispStaminaGauge::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4a4u, 0x1048a4a8u, 0x1009a55cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009a54cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009a53cu>>(type);
}

bool SetDispStaminaGauge::oneShot_() {
    if (detail::ptrOf(mIsDisplay_d) == nullptr) {
        botw::abi::call<void>(0x02e84e80u, nullptr);
        if (detail::ptrOf(mIsDisplayEx_d) == nullptr) {
            botw::abi::call<void>(0x02e858ccu, nullptr);
            return true;
        }
        u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsDisplayEx_d), 0x0);
        botw::abi::call<void>(0x02e858ccu, val_1);
        return true;
    } else {
        u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsDisplay_d), 0x0);
        botw::abi::call<void>(0x02e84e80u, val_2);
        if (detail::ptrOf(mIsDisplayEx_d) == nullptr) {
            botw::abi::call<void>(0x02e858ccu, nullptr);
            return true;
        }
        u8 val_3 = detail::readField<u8>(detail::ptrOf(mIsDisplayEx_d), 0x0);
        botw::abi::call<void>(0x02e858ccu, val_3);
        return true;
    }
}

BOTW_EXPORT(0x023a1cb0, &SetDispStaminaGauge::oneShot_);
BOTW_EXPORT(0x023a1bec, &constructAction<SetDispStaminaGauge, 0x1009a58cu>);
BOTW_EXPORT(0x023a1c5c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a1d14, &SetDispStaminaGauge::loadParams_);
BOTW_EXPORT(0x023a2230, &SetDispStaminaGauge::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
