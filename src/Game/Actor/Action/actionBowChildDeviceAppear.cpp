// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBowChildDeviceAppear.h"

namespace uking::action {

void BowChildDeviceAppear::loadParams_() {
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mEndTime_s, "EndTime");
}

bool BowChildDeviceAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ac0u, 0x10487abcu, 0x10027ba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10027b98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10027b88u>>(type);
}

BOTW_EXPORT(0x02127460, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02127798, &BowChildDeviceAppear::loadParams_);
BOTW_EXPORT(0x02127900, &BowChildDeviceAppear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
