// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNoHitGroundCrawl.h"

namespace uking::action {

void ForkNoHitGroundCrawl::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mEndRadius_s, "EndRadius");
}

bool ForkNoHitGroundCrawl::init_(sead::Heap* heap) { return true; }

void ForkNoHitGroundCrawl::leave_() {}

bool ForkNoHitGroundCrawl::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c84u, 0x10488c80u, 0x10056930u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10056920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10056910u>>(type);
}

BOTW_EXPORT(0x02215e3c, &ForkNoHitGroundCrawl::loadParams_);

BOTW_EXPORT(0x0221599c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022159f0, &ForkNoHitGroundCrawl::init_);
BOTW_EXPORT(0x02215e38, &ForkNoHitGroundCrawl::leave_);
BOTW_EXPORT(0x02216290, &ForkNoHitGroundCrawl::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
