// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemoveSensor.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool RemoveSensor::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a2c8u, 0x1048a2ccu, 0x10094840u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10094830u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10094820u>>(type);
}

bool RemoveSensor::init_(sead::Heap* heap) { return true; }

void RemoveSensor::loadParams_() { getStaticParam(&mAddSensorOnLeave_s, "AddSensorOnLeave"); }

void RemoveSensor::calc_() {}

void RemoveSensor::leave_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mAddSensorOnLeave_s), 0x0);
    if (val_1 == 0) {
        return;
    }
    botw::abi::tail_call<void>(0x0339db2cu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02383d8c, &RemoveSensor::leave_);
BOTW_EXPORT(0x02383ec4, &RemoveSensor::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02383c80, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02383cd4, &RemoveSensor::init_);
BOTW_EXPORT(0x02383da4, &RemoveSensor::loadParams_);

BOTW_EXPORT(0x02383c14, &constructAction<RemoveSensor, 0x1009488cu>);
BOTW_EXPORT(0x02383d88, &RemoveSensor::calc_);

} // namespace uking::action
