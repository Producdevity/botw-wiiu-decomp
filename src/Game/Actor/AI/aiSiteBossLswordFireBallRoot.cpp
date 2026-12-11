// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossLswordFireBallRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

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
BOTW_EXPORT(0x028badcc, &SiteBossLswordFireBallRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028b9e54, &SiteBossLswordFireBallRoot::loadParams_);

BOTW_EXPORT(0x028bae88, &SiteBossLswordFireBallRoot::isChangeable);

} // namespace uking::ai
