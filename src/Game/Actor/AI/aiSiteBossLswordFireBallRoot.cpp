// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossLswordFireBallRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101565a4u>;
using BossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x101565e4u>;

struct ActorLinkLocal {
    be<u8> acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(ActorLinkLocal, 0x0c);

struct ActorLinkData {
    gptr<void> mgr;
    be<s32> handleId;
    be<u8> handleFlag;
    u8 pad9[3];
};
BOTW_CHECK_SIZE(ActorLinkData, 0x0c);

struct BossFireBallView {
    BOTW_PAD(0x0, 0xbf0);
    be<u32> subBf0;
    BOTW_PAD(0xbf4, 0x310);
    be<u32> subF04;
};
BOTW_CHECK_OFFSET(BossFireBallView, subBf0, 0xbf0);
BOTW_CHECK_OFFSET(BossFireBallView, subF04, 0xf04);

f32 quietCopyF32(be<f32> src) { return static_cast<f32>(static_cast<f64>(static_cast<f32>(src))); }

} // namespace

bool SiteBossLswordFireBallRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db14u, 0x1048db10u, 0x10156594u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10156584u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10156574u>>(type);
}

void SiteBossLswordFireBallRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    aiChangeChildRaw(this, rodataStr<0x10156600u>("\346\272\226\345\202\231"));
    mSavedTargetPos.x = quietCopyF32(mTargetPos_d->x);
    mSavedTargetPos.y = quietCopyF32(mTargetPos_d->y);
    mSavedTargetPos.z = quietCopyF32(mTargetPos_d->z);
    mFlag50 = 0u;

    const s32 prev = static_cast<s32>(mMovePattern);
    const s32 roll = static_cast<s32>(randomU32(globalRandom(), 100u));
    s32 w1 = 43;
    s32 w2 = 13;
    if (prev == 0) {
        w1 = 43;
        w2 = 43;
    } else if (prev == 1) {
        w1 = 13;
        w2 = 43;
    }
    s32 next = 0;
    if (roll < w1) {
        next = 1;
    } else if (roll < w1 + w2) {
        next = 2;
    }
    mMovePattern = next;
    mTimer58 = 0.0f;
    mTimer5C = 0.0f;
}

void SiteBossLswordFireBallRoot::leave_() {
    if (static_cast<u8>(mFlag50) != 0u && botw::abi::call<u32>(0x030ea31cu, this) == 0u)
        return;

    auto* boss =
        reinterpret_cast<BossFireBallView*>(dynamicCast<BossTypeNode>(rawPtr(mActor), 0xe8u));
    if (boss == nullptr)
        return;

    for (u32 i = 0; i < 20u; ++i)
        botw::abi::call<void>(0x02a1f424u, &boss->subF04, i);

    const u8 nul = botw::global_at<u8, 0x10263a00u>();
    if (static_cast<u8>(mThrowActorName_d.cstr()[0]) == nul)
        return;

    void* check_link = botw::abi::call<void*>(0x031271f0u, &boss->subBf0, &mThrowActorName_d);
    if (botw::abi::call<u32>(0x0378da88u, check_link) == 0u)
        return;

    botw::GuestLocal<ActorLinkLocal> ref{};
    ref->acquired = 0u;
    ref->actor = 0u;
    ref->flag = 0u;

    auto* link = botw::abi::call<ActorLinkData*>(0x031271f0u, &boss->subBf0, &mThrowActorName_d);
    if (static_cast<s32>(link->handleId) != -1) {
        void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
        void* target =
            botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr), static_cast<s32>(link->handleId),
                                   static_cast<u32>(link->handleFlag));
        if (target != nullptr) {
            target = dynamicCast<ActorTypeNode>(target, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    } else {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    }

    if (botw::abi::call<u32>(0x030e0facu, ref.ptr()) != 0u)
        botw::abi::call<void>(0x030e0bd0u, ref.ptr(), 0u);
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

void SiteBossLswordFireBallRoot::loadParams_() {
    getStaticParam(&mPredictPosRate_s, "PredictPosRate");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mKeepDistance_s, "KeepDistance");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mYOffset_s, "YOffset");
    getStaticParam(&mIsThrowChildDevice_s, "IsThrowChildDevice");
    getStaticParam(&mIsNeedCreateChildDevice_s, "IsNeedCreateChildDevice");
    getStaticParam(&mBindPosOffset_s, "BindPosOffset");
    getDynamicParam(&mThrowActorName_d, "ThrowActorName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool SiteBossLswordFireBallRoot::isChangeable() const { return true; }

BOTW_EXPORT(0x028b8ddc, &SiteBossLswordFireBallRoot::enter_);
BOTW_EXPORT(0x028b9c5c, &SiteBossLswordFireBallRoot::leave_);
BOTW_EXPORT(0x028badcc, &SiteBossLswordFireBallRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028b9e54, &SiteBossLswordFireBallRoot::loadParams_);

BOTW_EXPORT(0x028bae88, &SiteBossLswordFireBallRoot::isChangeable);

} // namespace uking::ai
