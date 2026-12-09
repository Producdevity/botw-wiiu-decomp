// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBirdEscape.h"

namespace uking::action {

bool BirdEscape::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a44u, 0x10487a40u, 0x10026330u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10026320u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10026310u>>(type);
}

bool BirdEscape::init_(sead::Heap* heap) { return true; }

void BirdEscape::loadParams_() {
    getStaticParam(&mMoveSpeedMax_s, "MoveSpeedMax");
    getStaticParam(&mMoveSpeedMin_s, "MoveSpeedMin");
    getStaticParam(&mTurnSpeed_s, "TurnSpeed");
    getStaticParam(&mInterpolateFrameForMaxSpeed_s, "InterpolateFrameForMaxSpeed");
    getStaticParam(&mTargetEscapeWidthMax_s, "TargetEscapeWidthMax");
    getStaticParam(&mTargetEscapeWidthMin_s, "TargetEscapeWidthMin");
    getStaticParam(&mTargetHeightMax_s, "TargetHeightMax");
    getStaticParam(&mTargetHeightMin_s, "TargetHeightMin");
    getStaticParam(&mTargetTurnAngle_s, "TargetTurnAngle");
    getStaticParam(&mContinueEscapeDistanceXZ_s, "ContinueEscapeDistanceXZ");
    getStaticParam(&mAdditionalWidth_s, "AdditionalWidth");
    getStaticParam(&mTargetUpperAngle_s, "TargetUpperAngle");
    getStaticParam(&mStartReduceHeightRate_s, "StartReduceHeightRate");
}

BOTW_EXPORT(0x0211b96c, &BirdEscape::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0211974c, &BirdEscape::init_);
BOTW_EXPORT(0x0211b684, &BirdEscape::loadParams_);

} // namespace uking::action
