// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetEnableWaterHit.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SetEnableWaterHit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048718cu, 0x10487190u, 0x10012094u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10012084u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10012074u>>(type);
}

bool SetEnableWaterHit::init_(sead::Heap* heap) { return true; }

void SetEnableWaterHit::leave_() {}

void SetEnableWaterHit::loadParams_() { getStaticParam(&mWaterHit_s, "WaterHit"); }

void SetEnableWaterHit::calc_() {}

void SetEnableWaterHit::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        return;
    }
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mWaterHit_s), 0x0);
    botw::abi::tail_call<void>(0x03487ae4u, val_1, val_2);
}

BOTW_EXPORT(0x0209213c, &SetEnableWaterHit::enter_);
BOTW_EXPORT(0x02092284, &SetEnableWaterHit::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020920e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02092134, &SetEnableWaterHit::init_);
BOTW_EXPORT(0x02092160, &SetEnableWaterHit::leave_);
BOTW_EXPORT(0x02092164, &SetEnableWaterHit::loadParams_);

BOTW_EXPORT(0x02092074, &constructAction<SetEnableWaterHit, 0x100120b8u>);
BOTW_EXPORT(0x0209215c, &SetEnableWaterHit::calc_);

} // namespace uking::action
