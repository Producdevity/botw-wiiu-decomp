// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossShootNormalArrowRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using ShootArrowBossTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x10158b9cu>;

struct ShootArrowParamPackBuf {
    u8 data[0x680]{};
    be<u32> count{};
};
BOTW_CHECK_SIZE(ShootArrowParamPackBuf, 0x684);

struct ShootArrowGhsPmf {
    be<s16> delta{};
    be<s16> vindex{-1};
    be<u32> fn{};
};
BOTW_CHECK_SIZE(ShootArrowGhsPmf, 0x08);

constexpr u32 kArrowPackElemSize = 0x20u;
constexpr u32 kArrowPackCapacity = 0x34u;
constexpr u32 kArrowPackCtor = 0x028cea14u;
constexpr u32 kArrowPackDtor = 0x028ceab0u;
constexpr u32 kArrowSetVec3Fn = 0x028ce9acu;
constexpr u32 kArrowSetVec3Impl = 0x028cee8cu;
constexpr f32 kHoldTimerEps = 1.1920928955078125e-7f;
constexpr f32 kAvoidMinDist = 20.0f;
constexpr f32 kAvoidMaxDist = 120.0f;
constexpr f32 kAvoidDotLimit = 1.2f;

const char* strPrepare() { return rodataStr<0x10158becu>("\346\272\226\345\202\231"); }
const char* strHold() { return rodataStr<0x10158bf4u>("\346\272\234\343\202\201"); }
const char* strAvoid() { return rodataStr<0x10158bfcu>("\345\233\236\351\201\277"); }
const char* strEnd() { return rodataStr<0x10158c04u>("\347\265\202\344\272\206"); }
const char* strShootBullet() {
    return rodataStr<0x10158c24u>("\345\274\276\347\231\272\345\260\204");
}
const char* strShootChildDevice() {
    return rodataStr<0x10158c30u>("\345\255\220\346\251\237\347\231\272\345\260\204");
}

void propagateVec3Param(void* root, const sead::Vector3f* value, const char* key_str) {
    botw::GuestLocal<sead::SafeString> key(key_str);
    botw::GuestLocal<ShootArrowGhsPmf> pmf;
    pmf->delta = 0;
    pmf->vindex = -1;
    pmf->fn = kArrowSetVec3Fn;

    void* node = root;
    do {
        const u8 flags = fieldAt<u8>(node, 0x0bu);
        if ((flags & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(node, 0x0cu, 23u);
            for (s32 i = 0; i < count; ++i) {
                void* child = virtualCall<void*>(node, 0x0cu, 29u, i);
                botw::abi::call<void>(kArrowSetVec3Impl, child, value, key.ptr(), pmf.ptr());
            }
            return;
        }
        botw::abi::call<void>(kArrowSetVec3Fn, static_cast<u8*>(node) + 0x04u, value, key.ptr());
        if ((fieldAt<u8>(node, 0x0bu) & 0x10u) == 0u)
            return;
        node = virtualCall<void*>(node, 0x0cu, 25u);
    } while (node != nullptr);
}

bool isChildDone(const ksys::act::ai::ActionBase* child) {
    return aiIsChildFinished(child) || aiIsChildFailed(child);
}

} // namespace

void SiteBossShootNormalArrowRoot::changeChildWithTargetPos_(const char* name,
                                                             const sead::Vector3f& target_pos) {
    botw::GuestLocal<ShootArrowParamPackBuf> pack;
    botw::abi::call<void>(0x0420cbd8u, pack->data, kArrowPackElemSize, kArrowPackCapacity,
                          kArrowPackCtor);
    pack->count = 0u;
    botw::GuestLocal<sead::Vector3f> pos(target_pos);
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x10158c0cu>("TargetPos"));
    botw::abi::call<void>(0x030ec7dcu, pack->data, pos.ptr(), key.ptr(), -1);
    aiChangeChildRaw(this, name, reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack->data, kArrowPackElemSize, kArrowPackCapacity,
                          kArrowPackDtor, 0u, 0u);
}

bool SiteBossShootNormalArrowRoot::tryAvoid_(void* boss, s32 boss_shot_count, s32 next_state) {
    if (static_cast<f32>(mHoldTimer) > kHoldTimerEps)
        return false;
    if (!botw::abi::call<bool>(0x024880a8u, rawPtr(mActor), boss_shot_count,
                               static_cast<s32>(*mAvoidCountMax_s),
                               static_cast<f32>(*mAvoidLifeRate_s))) {
        return false;
    }
    if (botw::abi::call<bool>(0x024884e8u, boss, kAvoidMinDist))
        return false;
    if (!botw::abi::call<bool>(0x024884e8u, boss, kAvoidMaxDist))
        return false;

    botw::GuestLocal<u8> avoid_flag(0u);
    if (!botw::abi::call<bool>(0x02488150u, avoid_flag.ptr(), rawPtr(mActor), mAvoidState,
                               static_cast<f32>(*mAvoidAngle_s), kAvoidDotLimit)) {
        return false;
    }

    mAvoidNextState = next_state;
    virtualCall<void>(this, 0x0cu, 37u, static_cast<u32>(*avoid_flag), 0u);
    return true;
}

void SiteBossShootNormalArrowRoot::updatePrepare_(void* boss, ksys::act::ai::ActionBase* child,
                                                  const sead::Vector3f& target_pos) {
    if (botw::abi::call<bool>(0x029534d8u, rawPtr(mActor), 44u, 0u, 0u, 0u))
        virtualCall<void>(this, 0x0cu, 48u, &target_pos);
    if (static_cast<u8>(*mIsKeepDistance_s) != 0u)
        botw::abi::call<void>(0x028cb060u, this);
    if (static_cast<u8>(*mIsFinishAtNoDevice_s) != 0u && !virtualCall<bool>(this, 0x0cu, 46u)) {
        aiSetFinished(this);
        return;
    }
    if (isChildDone(child)) {
        const f32 hold_time = static_cast<f32>(*mHoldTime_s) + static_cast<f32>(*mInitHoldTime_s);
        virtualCall<void>(this, 0x0cu, 35u, 1u, hold_time);
        return;
    }
    tryAvoid_(boss, static_cast<s32>(fieldAt<be<s32>>(boss, 0xed8u)), 0);
}

void SiteBossShootNormalArrowRoot::updateHold_(void* boss, const sead::Vector3f& target_pos) {
    botw::abi::call<void>(0x037924b4u, mShotTimer);
    botw::abi::call<void>(0x037924b4u, mAvoidTimer);
    if (botw::abi::call<bool>(0x0379253cu, mAvoidTimer, 0.0f))
        virtualCall<void>(this, 0x0cu, 39u);
    if (botw::abi::call<bool>(0x029534d8u, rawPtr(mActor), 44u, 0u, 0u, 0u))
        virtualCall<void>(this, 0x0cu, 48u, &target_pos);
    if (static_cast<u8>(*mIsKeepDistance_s) != 0u)
        botw::abi::call<void>(0x028cb060u, this);
    if (static_cast<u8>(*mIsFinishAtNoDevice_s) != 0u && !virtualCall<bool>(this, 0x0cu, 46u)) {
        aiSetFinished(this);
        return;
    }
    if (botw::global_at<u8, 0x104633e0u>() != 0u)
        return;
    if (virtualCall<bool>(this, 0x0cu, 33u)) {
        virtualCall<void>(this, 0x0cu, 36u);
        mAvoidSeqCount = static_cast<s32>(mAvoidSeqCount) + 1;
        return;
    }
    tryAvoid_(boss, static_cast<s32>(fieldAt<be<s32>>(boss, 0xed8u)), 1);
}

void SiteBossShootNormalArrowRoot::updateAvoid_(void* boss, ksys::act::ai::ActionBase* child,
                                                const sead::Vector3f& target_pos) {
    if (botw::abi::call<bool>(0x029534d8u, rawPtr(mActor), 44u, 0u, 0u, 0u))
        virtualCall<void>(this, 0x0cu, 48u, &target_pos);

    propagateVec3Param(child, rawPtr(mTargetPos_d), rodataStr<0x10158c18u>("PlayerPos"));
    botw::abi::call<void>(0x037924b4u, mShotTimer);
    if (!isChildDone(child))
        return;

    fieldAt<be<s32>>(boss, 0xed8u) = static_cast<s32>(fieldAt<be<s32>>(boss, 0xed8u)) + 1;
    const f32 wait = std::fma(randomF32(globalRandom()), static_cast<f32>(*mAvoidWaitCountRand_s),
                              static_cast<f32>(*mAvoidWaitCount_s));
    mHoldTimerRate = -1.0f;
    mHoldTimer = wait;
    mHoldTimerMax = wait;

    if (static_cast<s32>(mAvoidNextState) == 0) {
        changeChildWithTargetPos_(strPrepare(), target_pos);
    } else if (static_cast<s32>(mAvoidNextState) == 1) {
        virtualCall<void>(this, 0x0cu, 35u, 0u, static_cast<f32>(fieldAt<be<f32>>(mShotTimer, 0u)));
    }
}

void SiteBossShootNormalArrowRoot::updateShootBullet_(ksys::act::ai::ActionBase* child) {
    if (static_cast<u8>(*mIsKeepDistance_s) != 0u)
        botw::abi::call<void>(0x028cb060u, this);
    if (!isChildDone(child))
        return;
    if (!virtualCall<bool>(this, 0x0cu, 42u))
        return;

    if (virtualCall<bool>(this, 0x0cu, 47u)) {
        virtualCall<void>(this, 0x0cu, 41u);
        botw::abi::call<void>(0x0294c588u, rawPtr(mActor));
        aiChangeChildRaw(this, strEnd());
    } else if (static_cast<f32>(*mHoldTime_s) > 0.0f) {
        virtualCall<void>(this, 0x0cu, 35u, 1u, static_cast<f32>(*mHoldTime_s));
    } else {
        virtualCall<void>(this, 0x0cu, 36u);
        mAvoidSeqCount = static_cast<s32>(mAvoidSeqCount) + 1;
    }
}

void SiteBossShootNormalArrowRoot::calc_() {
    botw::GuestLocal<sead::Vector3f> target_pos;
    virtualCall<void>(this, 0x0cu, 44u, target_pos.ptr());

    auto* actor = rawPtr(mActor);
    botw::abi::call<void>(0x0295083cu, actor);
    botw::abi::call<void>(0x0294c4d4u, actor, target_pos.ptr(), 1u, 1u);
    botw::abi::call<void>(0x02950aa0u, actor, 0u, static_cast<f32>(*mSpineControlOffsetAngleLR_s));
    botw::abi::call<void>(0x02950ad8u, actor, 0u, static_cast<f32>(*mSpineControlOffsetAngleUD_s));

    if (static_cast<u8>(*mIsIgnoreCancelAttack_s) == 0u &&
        static_cast<u8>(*mIsCancelAttack_d) != 0u) {
        aiSetFinished(this);
        return;
    }

    botw::abi::call<void>(0x037924b4u, &mHoldTimer);
    void* boss = dynamicCast<ShootArrowBossTypeNode>(rawPtr(mActor), 0xe8u);
    if (boss == nullptr) {
        aiSetFailed(this);
        return;
    }

    auto* child = static_cast<ksys::act::ai::ActionBase*>(virtualCall<void*>(this, 0x0cu, 25u));
    if (child == nullptr)
        return;

    propagateVec3Param(child, target_pos.ptr(), rodataStr<0x10158c0cu>("TargetPos"));

    if (aiIsCurrentChildRaw(this, strShootChildDevice())) {
        if (static_cast<u8>(*mIsKeepDistance_s) != 0u)
            botw::abi::call<void>(0x028cb060u, this);
        if (isChildDone(child))
            changeChildWithTargetPos_(strPrepare(), *target_pos);
    } else if (aiIsCurrentChildRaw(this, strPrepare())) {
        updatePrepare_(boss, child, *target_pos);
    } else if (aiIsCurrentChildRaw(this, strHold())) {
        updateHold_(boss, *target_pos);
    } else if (aiIsCurrentChildRaw(this, strAvoid())) {
        updateAvoid_(boss, child, *target_pos);
    } else if (aiIsCurrentChildRaw(this, strShootBullet())) {
        updateShootBullet_(child);
    } else if (aiIsCurrentChildRaw(this, strEnd())) {
        botw::abi::call<void>(0x0294c588u, rawPtr(mActor));
        if (isChildDone(child))
            aiSetFinished(this);
    }
}

void SiteBossShootNormalArrowRoot::loadParams_() {
    getStaticParam(&mArrowNum_s, "ArrowNum");
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mAvoidCountMax_s, "AvoidCountMax");
    getStaticParam(&mSeqAvoidRate_s, "SeqAvoidRate");
    getStaticParam(&mUpDownAvoidRate_s, "UpDownAvoidRate");
    getStaticParam(&mHoldTime_s, "HoldTime");
    getStaticParam(&mInitHoldTime_s, "InitHoldTime");
    getStaticParam(&mAvoidLifeRate_s, "AvoidLifeRate");
    getStaticParam(&mAvoidAngle_s, "AvoidAngle");
    getStaticParam(&mAvoidDist_s, "AvoidDist");
    getStaticParam(&mAvoidDistRand_s, "AvoidDistRand");
    getStaticParam(&mAvoidWaitCount_s, "AvoidWaitCount");
    getStaticParam(&mAvoidWaitCountRand_s, "AvoidWaitCountRand");
    getStaticParam(&mKeepDistance_s, "KeepDistance");
    getStaticParam(&mTrigEventAtHold_s, "TrigEventAtHold");
    getStaticParam(&mSpineControlOffsetAngleLR_s, "SpineControlOffsetAngleLR");
    getStaticParam(&mSpineControlOffsetAngleUD_s, "SpineControlOffsetAngleUD");
    getStaticParam(&mIsFinishAtNoDevice_s, "IsFinishAtNoDevice");
    getStaticParam(&mIsIgnoreCancelAttack_s, "IsIgnoreCancelAttack");
    getStaticParam(&mIsKeepDistance_s, "IsKeepDistance");
    getStaticParam(&mArrowName_s, "ArrowName");
    getStaticParam(&mChaseDist_s, "ChaseDist");
    getStaticParam(&mChaseDistOffset_s, "ChaseDistOffset");
    getStaticParam(&mReflectOffset_s, "ReflectOffset");
    getDynamicParam(&mIsCancelAttack_d, "IsCancelAttack");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SiteBossShootNormalArrowRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048daa0u, 0x1048daa4u, 0x10158b3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10158b2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10158b1cu>>(type);
}

bool SiteBossShootNormalArrowRoot::isChangeable() const { return false; }

BOTW_EXPORT(0x028cb23c, &SiteBossShootNormalArrowRoot::calc_);
BOTW_EXPORT(0x028cc020, &SiteBossShootNormalArrowRoot::loadParams_);

BOTW_EXPORT(0x028cefd8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028cf014, &aiPostLeave);
BOTW_EXPORT(0x028cf020, &SiteBossShootNormalArrowRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028bf588, &SiteBossShootNormalArrowRoot::isChangeable);

} // namespace uking::ai
