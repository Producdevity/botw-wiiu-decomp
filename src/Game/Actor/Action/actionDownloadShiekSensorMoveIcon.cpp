// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDownloadShiekSensorMoveIcon.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool DownloadShiekSensorMoveIcon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f74u, 0x10487f78u, 0x10033608u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100335f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100335e8u>>(type);
}

void DownloadShiekSensorMoveIcon::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u32>(this, 0x10, static_cast<u32>(0u));
}

void DownloadShiekSensorMoveIcon::calc_() {
    u32 val_1 = detail::readField<u32>(this, 0x10);
    if (static_cast<s32>(val_1) != 1) {
        if (val_1 != 0) {
            return;
        }
        botw::abi::call<void>(0x0307dd2cu, this);
        u32 val_2 = detail::readField<u32>(this, 0x10);
        detail::writeField<u32>(this, 0x10, static_cast<u32>((val_2 + 1u)));
        return;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x03078030u, 1u);
        if (res_3 == 0) {
            u32 val_4 = detail::readField<u32>(this, 0x10);
            if (val_4 != 0) {
                return;
            }
            botw::abi::call<void>(0x0307dd2cu, res_3);
            u32 val_5 = detail::readField<u32>(this, 0x10);
            detail::writeField<u32>(this, 0x10, static_cast<u32>((val_5 + 1u)));
            return;
        } else {
            detail::setFinished(this);
            u32 val_6 = detail::readField<u32>(this, 0x10);
            if (val_6 != 0) {
                return;
            }
            botw::abi::call<void>(0x0307dd2cu);
            u32 val_7 = detail::readField<u32>(this, 0x10);
            detail::writeField<u32>(this, 0x10, static_cast<u32>((val_7 + 1u)));
            return;
        }
    }
}

BOTW_EXPORT(0x021660b0, &DownloadShiekSensorMoveIcon::enter_);
BOTW_EXPORT(0x021660bc, &DownloadShiekSensorMoveIcon::calc_);
BOTW_EXPORT(0x02166054, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021663e0, &DownloadShiekSensorMoveIcon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
