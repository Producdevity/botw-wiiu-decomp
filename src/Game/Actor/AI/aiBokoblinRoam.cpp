// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBokoblinRoam.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool BokoblinRoam::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b688u, 0x1048b684u, 0x100d5d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d5d58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d5d48u>>(type);
}

void BokoblinRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlag84 = 0u;
    mFlag85 = 0u;

    const u32 free_min = static_cast<u32>(static_cast<s32>(*mFreeIntervalMin_s));
    const u32 free_max = static_cast<u32>(static_cast<s32>(*mFreeIntervalMax_s));
    const f32 free_t = static_cast<f32>(
        static_cast<s32>(randomU32(globalRandom(), free_max - free_min) + free_min));
    mFreeTimer0 = free_t;
    mFreeTimer1 = free_t;
    mFreeTimer2 = -1.0f;

    const u32 move_min = static_cast<u32>(static_cast<s32>(*mMoveIntervalMin_s));
    const u32 move_max = static_cast<u32>(static_cast<s32>(*mMoveIntervalMax_s));
    const f32 move_t = static_cast<f32>(
        static_cast<s32>(randomU32(globalRandom(), move_max - move_min) + move_min));
    mMoveTimer0 = move_t;
    mMoveTimer1 = move_t;
    mMoveTimer2 = -1.0f;

    const s32 sp_time = static_cast<s32>(*mSpAttackServiceTime_s);
    mSpAttackMin = sp_time;
    mSpAttackMax = sp_time;
    mSpAttackTimer = static_cast<f32>(sp_time);
    botw::abi::call<void>(0x0251dad8u, this);
}

void BokoblinRoam::loadParams_() {
    getStaticParam(&mFreeIntervalMin_s, "FreeIntervalMin");
    getStaticParam(&mFreeIntervalMax_s, "FreeIntervalMax");
    getStaticParam(&mFreePer_s, "FreePer");
    getStaticParam(&mMoveIntervalMin_s, "MoveIntervalMin");
    getStaticParam(&mMoveIntervalMax_s, "MoveIntervalMax");
    getStaticParam(&mNoMoveTime_s, "NoMoveTime");
    getStaticParam(&mSpAttackServiceTime_s, "SpAttackServiceTime");
    getStaticParam(&mNoSpAttackMoveTime_s, "NoSpAttackMoveTime");
    getStaticParam(&mTerritory_s, "Territory");
    getStaticParam(&mTargetDistMin_s, "TargetDistMin");
    getStaticParam(&mTargetDistMax_s, "TargetDistMax");
    getStaticParam(&mSpAttackServiceDist_s, "SpAttackServiceDist");
    getStaticParam(&mSpAttackServiceAngle_s, "SpAttackServiceAngle");
    getDynamicParam(&mCentralPos_d, "CentralPos");
    getStaticParam(&mTurnCheckDist_s, "TurnCheckDist");
    getStaticParam(&mTurnCheckHeight_s, "TurnCheckHeight");
}

BOTW_EXPORT(0x0251dae8, &BokoblinRoam::enter_);
BOTW_EXPORT(0x02520604, &BokoblinRoam::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025206c0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0251fd30, &BokoblinRoam::loadParams_);

} // namespace uking::ai
