// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossGiantStageRotRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "botw/globals.h"

namespace uking::ai {

namespace {

struct PriestBossMetaAIUnitView {
    be<u32> mVtable;
    BOTW_PAD(0x4, 0x280);
    be<s32> mStageRotState;
    BOTW_PAD(0x288, 0x60);
    be<f32> mStageRotProgress;
};
BOTW_CHECK_OFFSET(PriestBossMetaAIUnitView, mStageRotState, 0x284);
BOTW_CHECK_OFFSET(PriestBossMetaAIUnitView, mStageRotProgress, 0x2e8);

bool checkMetaAIUnitType(const PriestBossMetaAIUnitView* unit,
                         const sead::RuntimeTypeInfo::Interface* typeInfo) {
#if BOTW_GUEST_LAYOUT
    const u32 fn = *botw::guest_to_host<be<u32>>(static_cast<u32>(unit->mVtable) + 0xcu);
    return botw::abi::call<bool>(fn, unit, typeInfo);
#else
    (void)unit;
    (void)typeInfo;
    return false;
#endif
}

const char* guestCString(u32 addr, const char* fallback) {
#if BOTW_GUEST_LAYOUT
    (void)fallback;
    return botw::guest_to_host<const char>(addr);
#else
    (void)addr;
    return fallback;
#endif
}

sead::Vector3f& defaultFacePos() { return botw::global_at<sead::Vector3f, 0x1050ba8cu>(); }

void* globalRandom() { return static_cast<void*>(botw::global_at<gptr<void>, 0x1046c948u>()); }

f32 quietCopyF32(f32 v) { return static_cast<f32>(static_cast<f64>(v)); }

} // namespace

void PriestBossGiantStageRotRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027fea30u, this, params);
    const u32 rnd = botw::abi::call<u32>(0x030c499cu, globalRandom());
    mStageRotTimer = 0;
    mReverseDir = (rnd & 1u) == 0u;
    mStageRotPhase = (*mBallsReleaseIntervalFrames_s > 0.0f) ? 0 : 8;
    *mIsActive_a = true;
    const sead::Vector3f& srcPos = defaultFacePos();
    mFacePos_a->x = quietCopyF32(srcPos.x);
    mFacePos_a->y = quietCopyF32(srcPos.y);
    mFacePos_a->z = quietCopyF32(srcPos.z);
    *mKeepDistFromGround_a = 3.5f;

    if (botw::abi::call<s32>(0x030e9a80u, this, 0) != 0) {
        botw::abi::call<void>(
            0x037b8284u, this,
            guestCString(0x1013f1bcu,
                         "\345\234\260\345\275\242\343\202\222\346\210\273\343\201\231"),
            static_cast<ksys::act::ai::InlineParamPack*>(nullptr));
    } else {
        botw::abi::call<void>(
            0x037b8284u, this,
            guestCString(0x1013f1ccu, "\343\203\255\343\203\274\343\203\253\345\211\215"), params);
    }

    auto* unit = static_cast<PriestBossMetaAIUnitView*>(
        static_cast<void*>(*static_cast<gptr<void>*>(static_cast<void*>(mPriestBossMetaAIUnit_a))));
    const auto* typeInfo =
        sead::RuntimeTypeInfo::TypeNode<0x10486fbcu, 0x1048712cu, 0x1013f140u>::get();
    if (unit != nullptr && checkMetaAIUnitType(unit, typeInfo)) {
        unit->mStageRotProgress = 0.0f;
        unit->mStageRotState = 0;
    }
}

void PriestBossGiantStageRotRoot::loadParams_() {
    botw::abi::call<void>(0x027fea3cu, this); // base::loadParams_
    getStaticParam(&mCentralAngle_s, "CentralAngle");
    getStaticParam(&mPercentRadiusHeight_s, "PercentRadiusHeight");
    getStaticParam(&mIronBallHeightOffset_s, "IronBallHeightOffset");
    getStaticParam(&mArcPercent_s, "ArcPercent");
    getStaticParam(&mZOffset_s, "ZOffset");
    getStaticParam(&mZOffsetIndex_s, "ZOffsetIndex");
    getStaticParam(&mHoldBallsCounterLength_s, "HoldBallsCounterLength");
    getStaticParam(&mBallsReleaseIntervalFrames_s, "BallsReleaseIntervalFrames");
    getAITreeVariable(&mKeepDistFromGround_a, "KeepDistFromGround");
    getAITreeVariable(&mIsActive_a, "IsActive");
    getAITreeVariable(&mFacePos_a, "FacePos");
    getAITreeVariable(&mDestinationPos_a, "DestinationPos");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossGiantStageRotRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d388u, 0x1048d38cu, 0x1013f150u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013f0d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013f0c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013f0b8u>>(type);
}

BOTW_EXPORT(0x02823444, &PriestBossGiantStageRotRoot::enter_);
BOTW_EXPORT(0x028238fc, &PriestBossGiantStageRotRoot::loadParams_);

BOTW_EXPORT(0x02823d6c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02823f74, &PriestBossGiantStageRotRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
