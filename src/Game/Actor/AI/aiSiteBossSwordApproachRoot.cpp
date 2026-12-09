// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossSwordApproachRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SiteBossSwordApproachRoot::loadParams_() {
    getStaticParam(&mKeepDistance_s, "KeepDistance");
    getStaticParam(&mMoveWidth_s, "MoveWidth");
    getStaticParam(&mBaseOffsetY_s, "BaseOffsetY");
    getStaticParam(&mPredictMoveFrame_s, "PredictMoveFrame");
    getStaticParam(&mIsCloseMove_s, "IsCloseMove");
    getStaticParam(&mIsPlayRunStartAS_s, "IsPlayRunStartAS");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mOldTargetPos_d, "OldTargetPos");
}

bool SiteBossSwordApproachRoot::init_(sead::Heap* heap) { return true; }

bool SiteBossSwordApproachRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d350u, 0x1048d354u, 0x1015a0e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015a0d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015a0c4u>>(type);
}

bool SiteBossSwordApproachRoot::isChangeable() const { return true; }

BOTW_EXPORT(0x028dacac, &SiteBossSwordApproachRoot::loadParams_);

BOTW_EXPORT(0x028da320, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028da54c, &SiteBossSwordApproachRoot::init_);
BOTW_EXPORT(0x028dd06c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028dd0b4, &SiteBossSwordApproachRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028dd170, &SiteBossSwordApproachRoot::isChangeable);

} // namespace uking::ai
