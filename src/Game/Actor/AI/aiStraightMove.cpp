// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStraightMove.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void StraightMove::loadParams_() {
    getStaticParam(&mAngleLimit_s, "AngleLimit");
    getStaticParam(&mDistanceMax_s, "DistanceMax");
    getStaticParam(&mDistanceMin_s, "DistanceMin");
    getStaticParam(&mRetryAngleMax_s, "RetryAngleMax");
    getStaticParam(&mRetryAngleMin_s, "RetryAngleMin");
    getStaticParam(&mIsRetryMove_s, "IsRetryMove");
}

bool StraightMove::init_(sead::Heap* heap) { return true; }

void StraightMove::leave_() {}

bool StraightMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dce0u, 0x1048dcdcu, 0x10160208u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101601f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101601e8u>>(type);
}

BOTW_EXPORT(0x02904248, &StraightMove::loadParams_);

BOTW_EXPORT(0x02903d00, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02903d54, &StraightMove::init_);
BOTW_EXPORT(0x02904244, &StraightMove::leave_);
BOTW_EXPORT(0x029045c8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02904610, &StraightMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02903c68, (&constructAiZero<StraightMove, kAiCtor, 0x101602b4u>));

} // namespace uking::ai
