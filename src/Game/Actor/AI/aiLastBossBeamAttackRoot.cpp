// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLastBossBeamAttackRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using BossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x1011c378u>;

struct BeamActorView {
    BOTW_PAD(0x0, 0x204);
    be<f32> posX;
    BOTW_PAD(0x208, 0xc);
    be<f32> posY;
    BOTW_PAD(0x218, 0xc);
    be<f32> posZ;
    BOTW_PAD(0x228, 0x108);
    gptr<void> sub330;
};
BOTW_CHECK_OFFSET(BeamActorView, posX, 0x204);
BOTW_CHECK_OFFSET(BeamActorView, posY, 0x214);
BOTW_CHECK_OFFSET(BeamActorView, posZ, 0x224);
BOTW_CHECK_OFFSET(BeamActorView, sub330, 0x330);

struct LastBossView {
    BOTW_PAD(0x0, 0xedc);
    be<s32> stateEdc;
    BOTW_PAD(0xee0, 0x20);
    be<u32> flagsF00;
};
BOTW_CHECK_OFFSET(LastBossView, stateEdc, 0xedc);
BOTW_CHECK_OFFSET(LastBossView, flagsF00, 0xf00);

} // namespace

void LastBossBeamAttackRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<LocalStorage<0x10>> tmp{};
    botw::abi::call<void>(0x02717a38u, this, tmp.ptr());
    botw::abi::call<void>(0x02717becu, this, tmp.ptr());

    const f32 wait = static_cast<f32>(*rawPtr(mWaitTime_s));
    mWaitTimerA = wait;
    mWaitTimerC = -1.0f;
    mWaitTimerB = wait;

    mSpeedA = static_cast<f32>(*rawPtr(mInitSpeed_s));
    mSpeedB = static_cast<f32>(*rawPtr(mInitSpeed_s));

    auto* actor = reinterpret_cast<BeamActorView*>(rawPtr(mActor));
    mStartPosX = static_cast<f32>(actor->posX);
    mStartPosY = static_cast<f32>(actor->posY);
    mStartPosZ = static_cast<f32>(actor->posZ);
    mVelA = 0.0f;
    mVelB = 0.0f;

    const f32 rand_keep = static_cast<f32>(*rawPtr(mRandKeepFrame_s));
    mRandTimerC = -1.0f;
    mRandTimerB = rand_keep;
    mRandTimerA = rand_keep;

    const f32 brake_start = static_cast<f32>(*rawPtr(mBrakeStartFrame_s));
    mBrakeTimerC = -1.0f;
    mBrakeTimerB = brake_start;
    mBrakeTimerA = brake_start;

    if (rawPtr(actor->sub330) != nullptr) {
        botw::GuestLocal<sead::SafeString> bone_name(rodataStr<0x1011c454u>("Bone"));
        botw::abi::call<void>(0x0398863cu, &mBoneSubD4, rawPtr(actor->sub330), bone_name.ptr());
    } else {
        mBoneIdxB = -1;
        mBoneIdxA = -1;
    }

    mFlag7c = 1u;
    auto& flags_b = fieldAt<be<u8>>(this, 0xbu);
    if (static_cast<u8>(*reinterpret_cast<const be<u8>*>(rawPtr(mIsChangeable_s))) != 0u) {
        flags_b = static_cast<u8>(static_cast<u8>(flags_b) | 4u);
    } else {
        flags_b = static_cast<u8>(static_cast<u8>(flags_b) & ~4u);
    }

    botw::abi::call<void>(0x0294c588u, rawPtr(mActor));
    botw::abi::call<void>(0x02950880u, rawPtr(mActor));

    auto* boss = reinterpret_cast<LastBossView*>(dynamicCast<BossTypeNode>(rawPtr(mActor), 0xe8u));
    if (boss != nullptr && ((static_cast<u32>(boss->flagsF00) >> 4) & 1u) != 0u) {
        const s32 state = static_cast<s32>(boss->stateEdc);
        if (state == 2 || state == 6 || state == 10) {
            botw::abi::call<void>(0x024875dcu, boss);
            botw::abi::call<void>(0x024873c4u, boss, 0u);
            botw::abi::call<void>(0x024873e8u, boss, 0u);
            botw::abi::call<void>(0x031abb78u, rawPtr(mActor), rodataStr<0x1011c46cu>("EffectA"));
            botw::abi::call<void>(0x031abb78u, rawPtr(mActor), rodataStr<0x1011c45cu>("EffectB"));
            botw::abi::call<void>(0x0359baa8u, rawPtr(mActor), rodataStr<0x1011c46cu>("EffectA"),
                                  0u);
        }
    }
}

bool LastBossBeamAttackRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c8a8u, 0x1048c8a4u, 0x1011c318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011c2a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011c290u>>(type);
}

void LastBossBeamAttackRoot::loadParams_() {
    getStaticParam(&mAttackPowerForPlayer_s, "AttackPowerForPlayer");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mKeepDistance_s, "KeepDistance");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mAccel_s, "Accel");
    getStaticParam(&mKeepDistanceRand_s, "KeepDistanceRand");
    getStaticParam(&mRandKeepFrame_s, "RandKeepFrame");
    getStaticParam(&mBrakeStartFrame_s, "BrakeStartFrame");
    getStaticParam(&mMoveYSpeed_s, "MoveYSpeed");
    getStaticParam(&mIsMove_s, "IsMove");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsCreateGuardEffect_s, "IsCreateGuardEffect");
    getStaticParam(&mReflectOffset_s, "ReflectOffset");
}

BOTW_EXPORT(0x02717ca0, &LastBossBeamAttackRoot::enter_);
BOTW_EXPORT(0x02719eb8, &LastBossBeamAttackRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02719328, &LastBossBeamAttackRoot::loadParams_);

} // namespace uking::ai
