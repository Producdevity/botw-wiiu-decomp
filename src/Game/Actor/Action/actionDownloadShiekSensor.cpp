// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDownloadShiekSensor.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool DownloadShiekSensor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f6cu, 0x10487f70u, 0x100334c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100334b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100334a4u>>(type);
}

void DownloadShiekSensor::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u32>(this, 0x10, static_cast<u32>(0u));
}

void DownloadShiekSensor::calc_() {
    u32 val_1 = detail::readField<u32>(this, 0x10);
    if (static_cast<s32>(val_1) != 1) {
        if (val_1 != 0) {
            return;
        }
        botw::abi::call<void>(0x0307dafcu, this);
        u32 val_2 = detail::readField<u32>(this, 0x10);
        detail::writeField<u32>(this, 0x10, static_cast<u32>((val_2 + 1u)));
        return;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x03078030u, nullptr);
        if (res_3 == 0) {
            u32 val_4 = detail::readField<u32>(this, 0x10);
            if (val_4 != 0) {
                return;
            }
            botw::abi::call<void>(0x0307dafcu, res_3);
            u32 val_5 = detail::readField<u32>(this, 0x10);
            detail::writeField<u32>(this, 0x10, static_cast<u32>((val_5 + 1u)));
            return;
        } else {
            detail::setFinished(this);
            u32 val_6 = detail::readField<u32>(this, 0x10);
            if (val_6 != 0) {
                return;
            }
            botw::abi::call<void>(0x0307dafcu);
            u32 val_7 = detail::readField<u32>(this, 0x10);
            detail::writeField<u32>(this, 0x10, static_cast<u32>((val_7 + 1u)));
            return;
        }
    }
}

BOTW_EXPORT(0x02165bfc, &DownloadShiekSensor::enter_);
BOTW_EXPORT(0x02165c08, &DownloadShiekSensor::calc_);
BOTW_EXPORT(0x02165ba0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02165f2c, &DownloadShiekSensor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
