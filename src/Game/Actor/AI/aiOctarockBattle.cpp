// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiOctarockBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void enter_ShootingEnemyBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params);
void helper_ai_025966b8(void* self, u32 param_b);

void OctarockBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    enter_ShootingEnemyBattle(this, params);
    mBaseTimer = mSavedTimer;
    if (*mIsFirstAttackIntervalZero_s == 0u)
        return;
    if (botw::abi::call<u32>(0x030e9a80u, this, 0u) != 0u)
        return;
    if (botw::abi::call<u32>(0x030e9a80u, this, 4u) != 0u)
        return;
    helper_ai_025966b8(this, 0u);
}

void OctarockBattle::leave_() {
    mSavedTimer = mBaseTimer;
    botw::abi::call<void>(0x0289d7e8u, this);
}

void OctarockBattle::loadParams_() {
    botw::abi::call<void>(0x0289d7ecu, this); // uking::ai::ShootingEnemyBattle::loadParams_
    getStaticParam(&mActorDisplayRadius_s, "ActorDisplayRadius");
    getStaticParam(&mAttackDistMin_s, "AttackDistMin");
    getStaticParam(&mIsAttackOnlyOutScreen_s, "IsAttackOnlyOutScreen");
    getStaticParam(&mIsHideMode_s, "IsHideMode");
    getStaticParam(reinterpret_cast<gptr<const be<bool>>*>(&mIsFirstAttackIntervalZero_s),
                   "IsFirstAttackIntervalZero");
    getStaticParam(&mIsLostAttack_s, "IsLostAttack");
    getStaticParam(&mShootActorKey_s, "ShootActorKey");
    getStaticParam(&mVacuumPartsKey_s, "VacuumPartsKey");
}

bool OctarockBattle::init_(sead::Heap* heap) {
    constexpr u32 kShootingEnemyBattleInit = 0x0289d434u;
    if (botw::abi::call<u32>(kShootingEnemyBattleInit, this, heap) == 0u)
        return false;
    mSavedTimer = 0;
    return true;
}

BOTW_EXPORT(0x027d740c, &OctarockBattle::enter_);
BOTW_EXPORT(0x027d7928, &OctarockBattle::leave_);
BOTW_EXPORT(0x027d7934, &OctarockBattle::loadParams_);

BOTW_EXPORT(0x027d7360, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0289d3e0u>);
BOTW_EXPORT(0x027d8694, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027d73b4, &OctarockBattle::init_);

} // namespace uking::ai
