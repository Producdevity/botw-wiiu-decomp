// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyWarnNoticeSelect.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

#include <cmath>

namespace uking::ai {

namespace {

struct WarnActorView {
    BOTW_PAD(0x0, 0x364);
    be<u32> mFlags364;
};
BOTW_CHECK_OFFSET(WarnActorView, mFlags364, 0x364);

} // namespace

EnemyWarnNoticeSelect* EnemyWarnNoticeSelect::construct(EnemyWarnNoticeSelect* self,
                                                        const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<EnemyWarnNoticeSelect*>(kOperatorNew, 0xd0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x100f4850u);

    auto* base = reinterpret_cast<u8*>(self);
    for (u32 off = 0x20u; off <= 0x50u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    const u32 f_val = static_cast<u32>(botw::global_at<be<u32>, 0x100f4710u>());
    for (u32 off : {0x54u, 0x60u}) {
        fieldAt<be<u32>>(self, off) = f_val;
        fieldAt<be<u32>>(self, off + 4u) = 0u;
        fieldAt<be<u32>>(self, off + 8u) = 0u;
    }

    botw::abi::call<void>(0x0378dca0u, base + 0x6cu);
    fieldAt<be<u32>>(self, 0x78u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x7cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x80u) = 0u;
    fieldAt<be<u32>>(self, 0x84u) = 0u;
    fieldAt<u8>(self, 0x88u) = 0u;
    fieldAt<be<u32>>(self, 0x8cu) = 0x101acf10u;

    botw::abi::call<void>(0x0378dca0u, base + 0x90u);
    botw::abi::call<void>(0x0378dca0u, base + 0x9cu);
    fieldAt<be<u32>>(self, 0xa8u) = 0x7fffffffu;
    fieldAt<be<u32>>(self, 0xacu) = 0u;
    fieldAt<sead::Vector3f>(self, 0xb0u) = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<u8>(self, 0xbcu) = 0u;
    fieldAt<be<u32>>(self, 0xc0u) = 0u;

    fieldAt<be<u32>>(self, 0xc4u) = f_val;
    fieldAt<be<u32>>(self, 0xc8u) = 0u;
    fieldAt<u8>(self, 0xccu) = 0u;
    fieldAt<u8>(self, 0xcdu) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void EnemyWarnNoticeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlagCD = 1u;
    mValC8 = 0u;
    mFlagCC = 0u;

    const f32 rnd_max = static_cast<f32>(static_cast<s32>(*rawPtr(mWarnNoticeTimeRnd_s)));
    const f32 r = randomF32(globalRandom());
    const f32 base_t = static_cast<f32>(static_cast<s32>(*rawPtr(mWarnNoticeTime_s)));
    botw::abi::call<void>(0x02600b40u, this, std::fma(r, rnd_max, base_t));

    const s32 lc0 = *rawPtr(mLostCounter_s);
    const u32 rand10 = randomU32(globalRandom(), 10u);
    const s32 lc1 = static_cast<s32>(*rawPtr(mLostCounter_s)) + static_cast<s32>(rand10);
    mLostCounterCur = (lc0 < lc1) ? lc0 : lc1;
    mLostCounterMax = (lc1 > lc0) ? lc1 : lc0;
    mVal64 = 3;
    mVal68 = 3;

    auto* actor = reinterpret_cast<WarnActorView*>(rawPtr(mActor));
    if (*reinterpret_cast<const u8*>(rawPtr(mIsTrgChangeUnderWaterState_a)) != 0u ||
        (static_cast<u32>(actor->mFlags364) & 0x02000000u) != 0u) {
        botw::abi::call<void>(0x02600bccu, this, 0u);
        return;
    }

    if (*reinterpret_cast<const u8*>(rawPtr(mForceNotice_d)) != 0u ||
        botw::abi::call<s32>(0x02600e44u, this) == 2) {
        botw::abi::call<void>(0x02600bccu, this, 1u);
        return;
    }

    if (botw::abi::call<u32>(0x03396390u, rawPtr(mTargetActor_d)) != 0u)
        virtualCall<void>(actor, 0xe8u, 92u, 2u, 0.0f);

    actor->mFlags364 = static_cast<u32>(actor->mFlags364) | 0x01000000u;
    botw::abi::call<void>(0x02600fe8u, this);
}

void EnemyWarnNoticeSelect::loadParams_() {
    getStaticParam(&mWarnNoticeTime_s, "WarnNoticeTime");
    getStaticParam(&mWarnNoticeTimeRnd_s, "WarnNoticeTimeRnd");
    getStaticParam(&mWarnBlinkTime_s, "WarnBlinkTime");
    getStaticParam(&mLostCounter_s, "LostCounter");
    getStaticParam(&mIsSight_s, "IsSight");
    getStaticParam(&mIsWorry_s, "IsWorry");
    getDynamicParam(&mForceNotice_d, "ForceNotice");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getStaticParam(&mPenaltyStair2Num_s, "PenaltyStair2Num");
    getStaticParam(&mMaxCountUp_s, "MaxCountUp");
    getStaticParam(&mPenalty_s, "Penalty");
    getStaticParam(&mNoPenaltyNum_s, "NoPenaltyNum");
    getAITreeVariable(&mIsTrgChangeUnderWaterState_a, "IsTrgChangeUnderWaterState");
}

bool EnemyWarnNoticeSelect::init_(sead::Heap* heap) { return true; }

bool EnemyWarnNoticeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bec4u, 0x1048bec8u, 0x100f46a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f4690u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f4680u>>(type);
}

bool EnemyWarnNoticeSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyWarnNoticeSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool EnemyWarnNoticeSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x02600810, &EnemyWarnNoticeSelect::construct);
BOTW_EXPORT(0x02601254, &EnemyWarnNoticeSelect::enter_);
BOTW_EXPORT(0x02602164, &EnemyWarnNoticeSelect::loadParams_);

BOTW_EXPORT(0x02600b38, &EnemyWarnNoticeSelect::init_);
BOTW_EXPORT(0x02602fb4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02603078, &EnemyWarnNoticeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026031fc, &EnemyWarnNoticeSelect::isChangeable);

BOTW_EXPORT(0x02603134, &EnemyWarnNoticeSelect::isFinished);
BOTW_EXPORT(0x02603198, &EnemyWarnNoticeSelect::isFailed);

} // namespace uking::ai
