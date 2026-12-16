// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniRollingAttackMove.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GuardianMiniRollingAttackMove::leave_() {
    struct RollingActorView {
        BOTW_PAD(0x0, 0x394);
        gptr<void> mAsList{};
    };
    BOTW_CHECK_OFFSET(RollingActorView, mAsList, 0x394);

    struct RollingSafeStringView {
        gptr<const char> mTop{};
        be<u32> mVtable{};
    };
    BOTW_CHECK_SIZE(RollingSafeStringView, 0x8);

    botw::abi::call<void>(0x0383f67cu, mSub1BC);
    botw::abi::call<void>(0x02693d1cu, this);
    botw::abi::call<void>(0x02697b10u, this);
    botw::abi::call<void>(0x0294f828u, rawPtr(mActor), mSub1D0);

    auto* as_list = rawPtr(reinterpret_cast<RollingActorView*>(rawPtr(mActor))->mAsList);
    auto* cur_ptr = botw::abi::call<const gptr<const char>*>(0x0370e458u, as_list, 0u, 1u);

    botw::GuestLocal<RollingSafeStringView> cur;
    botw::GuestLocal<RollingSafeStringView> target;
    cur->mTop = *cur_ptr;
    cur->mVtable = 0x10263910u;
    target->mTop = rodataStr<0x1010b708u>("");
    target->mVtable = 0x10263910u;

    virtualCall<void>(cur.ptr(), 0x4u, 2u);
    virtualCall<void>(cur.ptr(), 0x4u, 2u);
    virtualCall<void>(target.ptr(), 0x4u, 2u);

    const char* s1 = rawPtr(cur->mTop);
    const char* s2 = rawPtr(target->mTop);
    bool matched = false;
    if (s1 == s2) {
        matched = true;
    } else {
        const char nul = *rodataStr<0x10263a00u>("");
        for (u32 n = 0; n <= 0x80000u; ++n) {
            const char c1 = s1[n];
            const char c2 = s2[n];
            if (c1 != c2)
                break;
            if (c1 == nul) {
                matched = true;
                break;
            }
        }
    }

    if (matched) {
        botw::GuestLocal<RollingSafeStringView> as_name;
        as_name->mTop = rodataStr<0x1010b71cu>("");
        as_name->mVtable = 0x10263910u;
        auto* as_list2 = rawPtr(reinterpret_cast<RollingActorView*>(rawPtr(mActor))->mAsList);
        botw::abi::call<void>(0x0370dcfcu, as_list2, as_name.ptr(), 0u, 0u, 1u, 1u);
    }

    botw::abi::call<void>(0x025daec8u, this);
}

void GuardianMiniRollingAttackMove::loadParams_() {
    botw::abi::call<void>(0x025daeccu, this); // uking::ai::EnemyRangeKeepMove::loadParams_
    getStaticParam(&mRootNodeName_s, "RootNodeName");
    getStaticParam(&mAttackNodeName_s, "AttackNodeName");
    getStaticParam(&mAttackASName_s, "AttackASName");
    getStaticParam(&mRollingNumMin_s, "RollingNumMin");
    getStaticParam(&mRollingNumMax_s, "RollingNumMax");
    getStaticParam(&mRollingWaitTime_s, "RollingWaitTime");
    getStaticParam(&mRollingIntervalTime_s, "RollingIntervalTime");
    getStaticParam(&mStopRollingNum_s, "StopRollingNum");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mBackWalkRotSpeedRatio_s, "BackWalkRotSpeedRatio");
    getStaticParam(&mRushRotSpeedRatio_s, "RushRotSpeedRatio");
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mBackWalkMinTime_s, "BackWalkMinTime");
    getStaticParam(&mBackWalkRollingStartTime_s, "BackWalkRollingStartTime");
    getStaticParam(&mBackWalkDist_s, "BackWalkDist");
    getStaticParam(&mRushAttackImpulse_s, "RushAttackImpulse");
    getStaticParam(&mRollingStopTime_s, "RollingStopTime");
    getStaticParam(&mIsValidChanceTime_s, "IsValidChanceTime");
    getStaticParam(&mCrashDamage_s, "CrashDamage");
    getStaticParam(&mBreakPillarTime_s, "BreakPillarTime");
}

bool GuardianMiniRollingAttackMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c4e4u, 0x1048c4e0u, 0x1010b418u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b3d8u, 0x1048b3dcu, 0x1010b318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010b308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010b2f8u>>(type);
}

BOTW_EXPORT(0x02697bb0, &GuardianMiniRollingAttackMove::leave_);
BOTW_EXPORT(0x02697d08, &GuardianMiniRollingAttackMove::loadParams_);

BOTW_EXPORT(0x02699abc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02699c00, &GuardianMiniRollingAttackMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
