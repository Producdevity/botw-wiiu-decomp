// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniBattle.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct BattleActorFlagsView {
    BOTW_PAD(0x00, 0x364);
    be<u32> flags{};
};
BOTW_CHECK_OFFSET(BattleActorFlagsView, flags, 0x364);

} // namespace

void GuardianMiniBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<BattleActorFlagsView*>(rawPtr(mActor));
    actor->flags = static_cast<u32>(actor->flags) | 0x02000000u;
    actor->flags = static_cast<u32>(actor->flags) & ~0x01000000u;

    mFlagA4 = 0;
    mFlagA5 = 0;

    const f32 rollingTime = static_cast<f32>(static_cast<s32>(*rawPtr(mRollingInterval_s)));
    mRollingTimerA = rollingTime;
    mRollingTimerB = rollingTime;
    mRollingTimerC = -1.0f;
    mSubTimerA = 5.0f;
    mSubTimerB = 5.0f;
    mSubTimerC = -1.0f;

    mFlag48 = botw::abi::call<u8>(0x030e9a80u, this, 1);
    if (botw::abi::call<u32>(0x030e9a80u, this, 0) != 0 && vcallSelf<u32, 0x16cu>(this) != 0) {
        botw::abi::call<void>(0x0267e450u, this);
        return;
    }

    const bool hasAny = botw::abi::call<u32>(0x030e9a80u, this, 0) != 0 ||
                        botw::abi::call<u32>(0x030e9a80u, this, 1) != 0;
    if (!hasAny)
        botw::abi::call<void>(0x02596b9cu, this);

    const bool hasAny2 = hasAny || botw::abi::call<u32>(0x030e9a80u, this, 4) != 0;
    if (!hasAny2 && botw::abi::call<u32>(0x0267e568u, this) != 0) {
        botw::abi::call<void>(0x0267e668u, this);
    } else {
        vcallSelf<void, 0x12cu>(this);
        if (hasAny2)
            return;
    }

    const f32 counterTime = static_cast<f32>(static_cast<s32>(*rawPtr(mCounterStartTime_s)));
    mCounterTimerA = counterTime;
    mCounterTimerB = counterTime;
    mCounterTimerC = -1.0f;
}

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

bool GuardianMiniBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c444u, 0x1048c448u, 0x10108298u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x10108258u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10108248u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10108238u>>(type);
}

BOTW_EXPORT(0x0267e758, &GuardianMiniBattle::enter_);
BOTW_EXPORT(0x026812d0, &GuardianMiniBattle::loadParams_);

BOTW_EXPORT(0x02682078, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02682100, &GuardianMiniBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
