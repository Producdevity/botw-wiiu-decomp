#include "Game/Actor/AI/aiLeaderDistanceSelector.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void LeaderDistanceSelector::loadParams_() {
    if (getStaticParam(&mBoundaryDistance_s, "BoundaryDistance")) {
        const f32 d = *rawPtr(mBoundaryDistance_s);
        mBoundaryDistSq = d * d;
    }
    if (getStaticParam(&mOverlapDistance_s, "OverlapDistance")) {
        const f32 d = *rawPtr(mOverlapDistance_s);
        mOverlapDistSq = d * d;
    }
    getDynamicParam(&mLeaderActor_d, "LeaderActor");
}

bool LeaderDistanceSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c918u, 0x1048c91cu, 0x1011e6c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011e6b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011e6a8u>>(type);
}

BOTW_EXPORT(0x02728b04, (&constructAiZero<LeaderDistanceSelector, kAiCtor, 0x1011e764u>));
BOTW_EXPORT(0x02728ba0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027292fc, &LeaderDistanceSelector::loadParams_);
BOTW_EXPORT(0x0272983c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02729878, &aiPostLeave);
BOTW_EXPORT(0x02729884, &LeaderDistanceSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
