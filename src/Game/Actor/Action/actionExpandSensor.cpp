// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionExpandSensor.h"

namespace uking::action {

void ExpandSensor::loadParams_() {
    getStaticParam(&mAtkAttrType_s, "AtkAttrType");
    getStaticParam(&mAtkType_s, "AtkType");
    getStaticParam(&mOffLength_s, "OffLength");
    getStaticParam(&mOnLength_s, "OnLength");
}

bool ExpandSensor::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104885f0u, 0x104885f4u, 0x1004528cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004527cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004526cu>>(type);
}

void ExpandSensor::leave_() { botw::abi::tail_call<void>(0x021cc1a8u, this); }

BOTW_EXPORT(0x021cc6bc, &ExpandSensor::leave_);
BOTW_EXPORT(0x021cc6c0, &ExpandSensor::loadParams_);

BOTW_EXPORT(0x021cc888, &ExpandSensor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
