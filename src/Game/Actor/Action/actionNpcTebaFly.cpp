// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNpcTebaFly.h"

namespace uking::action {

bool NpcTebaFly::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ea8u, 0x10489ea4u, 0x10087488u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10087438u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10087428u>>(type);
}

void NpcTebaFly::leave_() {}

void NpcTebaFly::loadParams_() {
    getStaticParam(&mTurnEnableFrame_s, "TurnEnableFrame");
    getStaticParam(&mStartTurnDist_s, "StartTurnDist");
    getStaticParam(&mTurnSpeed_s, "TurnSpeed");
    getStaticParam(&mInterpolateTurnFrameForMaxSpeed_s, "InterpolateTurnFrameForMaxSpeed");
    getStaticParam(&mInterpolateMoveFrameForMaxSpeed_s, "InterpolateMoveFrameForMaxSpeed");
    getStaticParam(&mTurnEndRad_s, "TurnEndRad");
    getStaticParam(&mMoveSpeedMin_s, "MoveSpeedMin");
    getStaticParam(&mMoveSpeedMax_s, "MoveSpeedMax");
    getStaticParam(&mTurnReduceSpeedRatio_s, "TurnReduceSpeedRatio");
    getStaticParam(&mEvacuateRemainsDist_s, "EvacuateRemainsDist");
    getStaticParam(&mTargetPosRatio_s, "TargetPosRatio");
    getStaticParam(&mPlayerApproachCannonDist_s, "PlayerApproachCannonDist");
}

BOTW_EXPORT(0x02333b80, &NpcTebaFly::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023324d8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023338d4, &NpcTebaFly::leave_);
BOTW_EXPORT(0x023338d8, &NpcTebaFly::loadParams_);

} // namespace uking::action
