// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSafeMoveAroundTarget.h"

namespace uking::ai {

bool SafeMoveAroundTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d814u, 0x1048d810u, 0x1014c168u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014c158u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014c148u>>(type);
}

bool SafeMoveAroundTarget::init_(sead::Heap* heap) { return true; }

void SafeMoveAroundTarget::leave_() {}

void SafeMoveAroundTarget::loadParams_() {
    getStaticParam(&mForceTurnTimeBase_s, "ForceTurnTimeBase");
    getStaticParam(&mForceTurnTimeRand_s, "ForceTurnTimeRand");
    getStaticParam(&mForceTurnStopTimeBase_s, "ForceTurnStopTimeBase");
    getStaticParam(&mForceTurnStopTimeRand_s, "ForceTurnStopTimeRand");
    getStaticParam(&mUpdateTargetPosTime_s, "UpdateTargetPosTime");
    getStaticParam(&mUpdateNumCalc_s, "UpdateNumCalc");
    getStaticParam(&mStartRange_s, "StartRange");
    getStaticParam(&mEndRange_s, "EndRange");
    getStaticParam(&mChangeRangeRate_s, "ChangeRangeRate");
    getStaticParam(&mTargetOffsetDegree_s, "TargetOffsetDegree");
    getStaticParam(&mLOSFailOffsetDegree_s, "LOSFailOffsetDegree");
    getStaticParam(&mMinOffsetLength_s, "MinOffsetLength");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0287b9f0, &SafeMoveAroundTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0287a138, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0287a18c, &SafeMoveAroundTarget::init_);
BOTW_EXPORT(0x0287b18c, &SafeMoveAroundTarget::leave_);
BOTW_EXPORT(0x0287b190, &SafeMoveAroundTarget::loadParams_);

} // namespace uking::ai
