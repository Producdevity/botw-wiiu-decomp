// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkKeepRotateTurn.h"

namespace uking::action {

bool ForkKeepRotateTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b98u, 0x10488b9cu, 0x10055148u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10055138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10055128u>>(type);
}

bool ForkKeepRotateTurn::init_(sead::Heap* heap) { return true; }

void ForkKeepRotateTurn::leave_() {}

void ForkKeepRotateTurn::loadParams_() {
    getStaticParam(&mMinRotSpd_s, "MinRotSpd");
    getStaticParam(&mEndAngle_s, "EndAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02210a3c, &ForkKeepRotateTurn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02210130, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02210184, &ForkKeepRotateTurn::init_);
BOTW_EXPORT(0x02210af8, &ForkKeepRotateTurn::leave_);
BOTW_EXPORT(0x022105d0, &ForkKeepRotateTurn::loadParams_);

} // namespace uking::action
