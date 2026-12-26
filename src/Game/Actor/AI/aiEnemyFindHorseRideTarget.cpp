// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyFindHorseRideTarget.h"
#include <algorithm>
#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

bool EnemyFindHorseRideTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bcc4u, 0x1048bcc0u, 0x100eaaa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100eaa90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100eaa80u>>(type);
}

bool EnemyFindHorseRideTarget::init_(sead::Heap* heap) { return true; }

void EnemyFindHorseRideTarget::leave_() {}

void EnemyFindHorseRideTarget::loadParams_() {
    getStaticParam(&mSurpriseAttackPer_s, "SurpriseAttackPer");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mChaseTime_s, "ChaseTime");
    getStaticParam(&mSurpriseAttackRange_s, "SurpriseAttackRange");
    getStaticParam(&mAttackRange_s, "AttackRange");
    getStaticParam(&mAttackVMin_s, "AttackVMin");
    getStaticParam(&mAttackVMax_s, "AttackVMax");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mLostRange_s, "LostRange");
    getStaticParam(&mAttackTargetSpeed_s, "AttackTargetSpeed");
    getStaticParam(&mReChaseDist_s, "ReChaseDist");
}

void EnemyFindHorseRideTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr s32 kTimeRange = 5;
    constexpr u32 kChangeToFind = 0x025aa194u;
    (void)params;
    const s32 time = *mLostTimer_s;
    const s32 other_time = time + kTimeRange;
    const s32 min_time = std::min(time, other_time);
    const s32 max_time = std::max(time, other_time);
    mLostTimeMin = min_time;
    mLostTimeMax = max_time;
    const u32 extra =
        min_time != max_time
            ? uking::actor::globalRandom()->getU32(static_cast<u32>(max_time - min_time))
            : 0;
    mLostTimer = static_cast<f32>(static_cast<s32>(extra) + min_time);
    mChaseTimer = static_cast<f32>(
        static_cast<s32>(uking::actor::globalRandom()->getU32(kTimeRange)) + *mChaseTime_s);
    botw::abi::call<void>(kChangeToFind, this);
}

BOTW_EXPORT(0x025ab64c, &EnemyFindHorseRideTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025aa138, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025aa18c, &EnemyFindHorseRideTarget::init_);
BOTW_EXPORT(0x025ab0cc, &EnemyFindHorseRideTarget::leave_);
BOTW_EXPORT(0x025ab0d0, &EnemyFindHorseRideTarget::loadParams_);
BOTW_EXPORT(0x025aa244, &EnemyFindHorseRideTarget::enter_);

} // namespace uking::ai
