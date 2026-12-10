// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShiekSensorPlusDownloadDemo.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ShiekSensorPlusDownloadDemo::loadParams_() {
    getDynamicParam(&mIsPlayerClose_d, "IsPlayerClose");
}

bool ShiekSensorPlusDownloadDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a5c4u, 0x1048a5c8u, 0x1009d2f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009d2e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009d2d0u>>(type);
}

void ShiekSensorPlusDownloadDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u32>(this, 0x14, static_cast<u32>(0u));
}

void ShiekSensorPlusDownloadDemo::calc_() {
    u32 val_1 = detail::readField<u32>(this, 0x14);
    if (static_cast<s32>(val_1) != 1) {
        if (val_1 != 0) {
            return;
        }
        u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsPlayerClose_d), 0x0);
        botw::abi::call<void>(0x0307dc58u, val_2);
        u32 val_3 = detail::readField<u32>(this, 0x14);
        detail::writeField<u32>(this, 0x14, static_cast<u32>((val_3 + 1u)));
        return;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x03078030u, nullptr);
        if (res_4 == 0) {
            u32 val_5 = detail::readField<u32>(this, 0x14);
            if (val_5 != 0) {
                return;
            }
            u8 val_6 = detail::readField<u8>(detail::ptrOf(mIsPlayerClose_d), 0x0);
            botw::abi::call<void>(0x0307dc58u, val_6);
            u32 val_7 = detail::readField<u32>(this, 0x14);
            detail::writeField<u32>(this, 0x14, static_cast<u32>((val_7 + 1u)));
            return;
        } else {
            detail::setFinished(this);
            u32 val_8 = detail::readField<u32>(this, 0x14);
            if (val_8 != 0) {
                return;
            }
            u8 val_9 = detail::readField<u8>(detail::ptrOf(mIsPlayerClose_d), 0x0);
            botw::abi::call<void>(0x0307dc58u, val_9);
            u32 val_10 = detail::readField<u32>(this, 0x14);
            detail::writeField<u32>(this, 0x14, static_cast<u32>((val_10 + 1u)));
            return;
        }
    }
}

BOTW_EXPORT(0x023acc54, &ShiekSensorPlusDownloadDemo::enter_);
BOTW_EXPORT(0x023acc60, &ShiekSensorPlusDownloadDemo::calc_);
BOTW_EXPORT(0x023acbf8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023accd4, &ShiekSensorPlusDownloadDemo::loadParams_);
BOTW_EXPORT(0x023ad2c4, &ShiekSensorPlusDownloadDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
