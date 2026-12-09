// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSimpleKnockBackShock.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SimpleKnockBackShock::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489824u, 0x10489828u, 0x1009f884u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009f874u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009f864u>>(type);
}

bool SimpleKnockBackShock::init_(sead::Heap* heap) { return true; }

void SimpleKnockBackShock::leave_() {}

void SimpleKnockBackShock::loadParams_() {
    getStaticParam(&mHitImpactForce_s, "HitImpactForce");
    getStaticParam(&mVelReduce_s, "VelReduce");
    getStaticParam(&mVelReduceOnGround_s, "VelReduceOnGround");
}

BOTW_EXPORT(0x023ba1b4, &SimpleKnockBackShock::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b9aec, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023b9b40, &SimpleKnockBackShock::init_);
BOTW_EXPORT(0x023ba028, &SimpleKnockBackShock::leave_);
BOTW_EXPORT(0x023ba02c, &SimpleKnockBackShock::loadParams_);

BOTW_EXPORT(0x023b9a60, &constructAction<SimpleKnockBackShock, 0x1009f8fcu>);

} // namespace uking::action
