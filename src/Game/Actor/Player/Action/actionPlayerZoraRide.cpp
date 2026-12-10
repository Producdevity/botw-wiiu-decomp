// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerZoraRide.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerZoraRide::loadParams_() {
    getStaticParam(&mLowerAngleWaitTime_s, "LowerAngleWaitTime");
    getStaticParam(&mAimAngleAddApplyAngle_s, "AimAngleAddApplyAngle");
    getStaticParam(&mAimAngleAdd_s, "AimAngleAdd");
    getStaticParam(&mAimAngleAddApplySpeed_s, "AimAngleAddApplySpeed");
}

bool PlayerZoraRide::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900dcu, 0x10491180u, 0x101dddf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ddde8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dddd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dddc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dddb8u>>(type);
}

bool PlayerZoraRide::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cfea1c, &PlayerZoraRide::isChangeable);
BOTW_EXPORT(0x02cfe3b4, &PlayerZoraRide::loadParams_);

BOTW_EXPORT(0x02cfe888, &PlayerZoraRide::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cfe9c8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
