// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDungeonRotate2Target.h"

namespace uking::action {

void DungeonRotate2Target::loadParams_() {
    botw::abi::call<void>(0x02176d44u, this); // uking::action::DungeonRotateBase::loadParams_
    getStaticParam(&mDgnRotDir_s, "DgnRotDir");
    getStaticParam(&mRotSpAccel_s, "RotSpAccel");
    getStaticParam(&mRotSpSlowDown_s, "RotSpSlowDown");
    getStaticParam(&mRotSpSlowDownTh_s, "RotSpSlowDownTh");
    getStaticParam(&mMinRotSp_s, "MinRotSp");
    getStaticParam(&mRotReverseSlowDown_s, "RotReverseSlowDown");
    getAITreeVariable(&mTargetRad_a, "TargetRad");
    getAITreeVariable(&mTargetRadMax_a, "TargetRadMax");
    getAITreeVariable(&mTargetRadMin_a, "TargetRadMin");
}

BOTW_EXPORT(0x021743fc, &DungeonRotate2Target::loadParams_);

} // namespace uking::action
