// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDogNormal.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void DogNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0256921cu, this, params);
    const f32 rate = *mFriendTickRate_s;
    mFriendTickTimer = rate;
    mFriendTickDuration = rate;
}

void DogNormal::loadParams_() {
    botw::abi::call<void>(0x02569f00u, this); // uking::ai::DomesticNormal::loadParams_
    getStaticParam(&mNumFriendlyFoodForLeadTreasure_s, "NumFriendlyFoodForLeadTreasure");
    getStaticParam(&mMaxFollowDist_s, "MaxFollowDist");
    getStaticParam(&mMaxFollowFriendDecayRate_s, "MaxFollowFriendDecayRate");
    getStaticParam(&mFoodFriendRate_s, "FoodFriendRate");
    getStaticParam(&mFoodFriendDist_s, "FoodFriendDist");
    getStaticParam(&mNearFriendRate_s, "NearFriendRate");
    getStaticParam(&mNearFriendDist_s, "NearFriendDist");
    getStaticParam(&mFarFriendDecayRate_s, "FarFriendDecayRate");
    getStaticParam(&mFarFriendDist_s, "FarFriendDist");
    getStaticParam(&mFarFriendFriendlyDist_s, "FarFriendFriendlyDist");
    getStaticParam(&mAttackFriendDecayRate_s, "AttackFriendDecayRate");
    getStaticParam(&mFriendTickRate_s, "FriendTickRate");
    getStaticParam(&mNoMoveFriendDecayRate_s, "NoMoveFriendDecayRate");
    getStaticParam(&mNoMoveThreshold_s, "NoMoveThreshold");
    getStaticParam(&mFramesKeepMaxFriendly_s, "FramesKeepMaxFriendly");
    getStaticParam(&mFramesStayAfterLead_s, "FramesStayAfterLead");
    getStaticParam(&mAngleTurnToPlayer_s, "AngleTurnToPlayer");
}

void DogNormal::leave_() { botw::abi::call<void>(0x02569efcu, this); }

BOTW_EXPORT(0x02567128, &DogNormal::enter_);
BOTW_EXPORT(0x025682c8, &DogNormal::loadParams_);

BOTW_EXPORT(0x02566f74, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025691c4u>);
BOTW_EXPORT(0x025682c4, &DogNormal::leave_);
BOTW_EXPORT(0x02568edc, &aiHandlePendingChildChange);

} // namespace uking::ai
