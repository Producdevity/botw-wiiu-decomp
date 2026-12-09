// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLeadToTarget.h"

namespace uking::ai {

bool LeadToTarget::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c928u, 0x1048c92cu, 0x1011e8fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011e8ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011e8dcu>>(type);
}

void LeadToTarget::loadParams_() {
    if (getStaticParam(&mSuccessRadius_s, "SuccessRadius")) {
        const f32 r = *mSuccessRadius_s;
        mSuccessRadiusSq = r * r;
    }
    if (getStaticParam(&mWaitDistance_s, "WaitDistance")) {
        const f32 d = *mWaitDistance_s;
        mWaitDistanceSq = d * d;
    }
    if (getStaticParam(&mResumeLeadDistance_s, "ResumeLeadDistance")) {
        const f32 d = *mResumeLeadDistance_s;
        mResumeLeadDistanceSq = d * d;
    }
    if (getStaticParam(&mOkPathFailRange_s, "OkPathFailRange")) {
        const f32 r = *mOkPathFailRange_s;
        mOkPathFailRangeSq = r * r;
    }
    getStaticParam(&mDontWaitIfLeaderIsAhead_s, "DontWaitIfLeaderIsAhead");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mLeaderActor_d, "LeaderActor");
    getStaticParam(&mWaitFramesAfterArrive_s, "WaitFramesAfterArrive");
}

BOTW_EXPORT(0x0272b1b0, &LeadToTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0272a87c, &LeadToTarget::loadParams_);

} // namespace uking::ai
