// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetEnableWaterHit.h"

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

BOTW_EXPORT(0x02092284, &SetEnableWaterHit::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020920e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02092134, &SetEnableWaterHit::init_);
BOTW_EXPORT(0x02092160, &SetEnableWaterHit::leave_);
BOTW_EXPORT(0x02092164, &SetEnableWaterHit::loadParams_);

} // namespace uking::action
