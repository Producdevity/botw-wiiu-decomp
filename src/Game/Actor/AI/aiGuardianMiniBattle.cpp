// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniBattle.h"

namespace uking::ai {

void GuardianMiniBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mRootNodeName_s, "RootNodeName");
    getStaticParam(&mArm1NodeName_s, "Arm1NodeName");
    getStaticParam(&mArm2NodeName_s, "Arm2NodeName");
    getStaticParam(&mArm3NodeName_s, "Arm3NodeName");
    getStaticParam(&mASSlotRight_s, "ASSlotRight");
    getStaticParam(&mASSlotLeft_s, "ASSlotLeft");
    getStaticParam(&mASSlotBack_s, "ASSlotBack");
    getStaticParam(&mRollingInterval_s, "RollingInterval");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mIsIgnoreArmCondition_s, "IsIgnoreArmCondition");
    getStaticParam(&mTurnMoveTime_s, "TurnMoveTime");
    getStaticParam(&mTurnMovePer_s, "TurnMovePer");
    getStaticParam(&mTurnMoveStartDist_s, "TurnMoveStartDist");
    getStaticParam(&mCounterStartDamageCount_s, "CounterStartDamageCount");
    getStaticParam(&mCounterStartTime_s, "CounterStartTime");
    getStaticParam(&mCheckOnNoNavMesh_s, "CheckOnNoNavMesh");
    getAITreeVariable(&mDamagedCount_a, "DamagedCount");
}

BOTW_EXPORT(0x026812d0, &GuardianMiniBattle::loadParams_);

} // namespace uking::ai
