// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniRollingAttackMove.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

#if BOTW_GUEST_LAYOUT
void initSafeString(void* base, u32 offset) {
    fieldAt<gptr<const void>>(base, offset) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(base, offset + 4u) = gptr<const void>::from_raw(0x10263910u);
}

void initVec3(void* base, u32 offset, f32 x, f32 y, f32 z) {
    fieldAt<be<f32>>(base, offset) = x;
    fieldAt<be<f32>>(base, offset + 4u) = y;
    fieldAt<be<f32>>(base, offset + 8u) = z;
}

void initCallback24(void* base, u32 offset, u32 vtable) {
    for (u32 off = 0u; off <= 0x0cu; off += 4u)
        fieldAt<be<u32>>(base, offset + off) = 0u;
    fieldAt<be<u32>>(base, offset + 0x10u) = vtable;
}
#endif

} // namespace

GuardianMiniRollingAttackMove*
GuardianMiniRollingAttackMove::construct(GuardianMiniRollingAttackMove* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<GuardianMiniRollingAttackMove*>(kOperatorNew, 0x21cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025d7af0u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1010ba20u);

    initSafeString(self, 0xa4u);
    initSafeString(self, 0xacu);
    initSafeString(self, 0xb4u);
    for (u32 off = 0xbcu; off <= 0x108u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    for (u32 off = 0x10cu; off <= 0x148u; off += 12u)
        initVec3(self, off, 0.0f, 0.0f, -1.0f);

    fieldAt<u8>(self, 0x154u) = 0u;
    fieldAt<u8>(self, 0x155u) = 0u;
    fieldAt<u8>(self, 0x156u) = 0u;
    initVec3(self, 0x158u, 0.0f, 0.0f, 0.0f);
    initVec3(self, 0x164u, 0.0f, 0.0f, 0.0f);
    initVec3(self, 0x170u, 0.0f, 0.0f, 0.0f);
    fieldAt<be<u32>>(self, 0x17cu) = 0u;

    fieldAt<be<u32>>(self, 0x1a0u) = 0x1010b3a0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x180u);
    fieldAt<be<u32>>(self, 0x18cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x190u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x194u) = 0u;
    fieldAt<be<u32>>(self, 0x198u) = 0u;
    fieldAt<u8>(self, 0x19cu) = 0u;
    fieldAt<be<u32>>(self, 0x1a0u) = 0x101ace58u;
    fieldAt<sead::Vector3f>(self, 0x1a4u) = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<be<f32>>(self, 0x1b0u) = 0.0f;
    fieldAt<u8>(self, 0x1b4u) = 0u;
    fieldAt<be<u32>>(self, 0x1b8u) = 0u;

    botw::abi::call<void>(0x04211384u, reinterpret_cast<u8*>(self) + 0x1bcu, 0x10u);
    for (u32 off = 0x1bcu; off <= 0x1c8u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    fieldAt<u8>(self, 0x1ccu) = 0u;
    fieldAt<u8>(self, 0x1cdu) = 0u;

    initCallback24(self, 0x1d0u, 0x101b21bcu);
    fieldAt<u8>(self, 0x1e4u) = 0u;

    initCallback24(self, 0x1e8u, 0x1010b9d0u);
    fieldAt<gptr<void>>(self, 0x1fcu) = self;

    initCallback24(self, 0x200u, 0x1010b9f8u);
    fieldAt<gptr<void>>(self, 0x214u) = self;

    fieldAt<u8>(self, 0x218u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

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

BOTW_EXPORT(0x026931ac, &GuardianMiniRollingAttackMove::construct);
BOTW_EXPORT(0x02697bb0, &GuardianMiniRollingAttackMove::leave_);
BOTW_EXPORT(0x02697d08, &GuardianMiniRollingAttackMove::loadParams_);

BOTW_EXPORT(0x02699abc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02699c00, &GuardianMiniRollingAttackMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
