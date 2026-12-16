// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyNormal.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct EnemyNormalActorView {
    BOTW_PAD(0x00, 0x364);
    be<u32> mFlags364{};
    BOTW_PAD(0x368, 0x24);
    gptr<void> mSub38C{};
};
BOTW_CHECK_OFFSET(EnemyNormalActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(EnemyNormalActorView, mSub38C, 0x38c);

} // namespace

void EnemyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* av = reinterpret_cast<EnemyNormalActorView*>(rawPtr(mActor));
    if (void* sub = rawPtr(av->mSub38C)) {
        const f32 arg = vcallSelf<f32, 0x14cu>(this);
        botw::abi::call<void>(0x0317f638u, sub, arg);
    }

    mActiveTerritory290 =
        (static_cast<f32>(*mTerritoryArea_m) > 0.0f) ? mTerritoryArea_m : mTerritoryArea_s;
    mFloat250 = 0.0f;
    mFloat24C = 0.0f;

    vcallSelf<void, 0x114u>(this);

    mFlags28C = 0u;
    mFloat254 = 15.0f;

    auto* av2 = reinterpret_cast<EnemyNormalActorView*>(rawPtr(mActor));
    if ((static_cast<u32>(av2->mFlags364) & 0x02000000u) != 0u) {
        mFlags28C = static_cast<u32>(mFlags28C) | 1u;
    } else {
        mFlags28C = static_cast<u32>(mFlags28C) & ~1u;
    }
    botw::abi::call<void>(0x025c239cu, this, 1u);

    const s32 t_min = *mNoActionReactTimeMin_s;
    const s32 t_max = *mNoActionReactTimeMax_s;
    const s32 lo = (t_min < t_max) ? t_min : t_max;
    const s32 hi = (t_max > t_min) ? t_max : t_min;
    mReactMinA0 = lo;
    mReactMaxA4 = hi;

    const s32 chosen = (lo == hi)
                           ? lo
                           : static_cast<s32>(randomU32(globalRandom(), static_cast<u32>(hi - lo)) +
                                              static_cast<u32>(lo));
    mTimer9C = static_cast<f32>(chosen);
    mFlagA8 = 0u;
    mFlag1D4 = 0u;
    botw::abi::call<void>(0x0378da14u, mSub1B8);
    virtualCall<void>(mSub1B8, 0x20u, 2);
}

void EnemyNormal::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSoundLostTimer_s, "SoundLostTimer");
    getStaticParam(&mNoActionReactTimeMin_s, "NoActionReactTimeMin");
    getStaticParam(&mNoActionReactTimeMax_s, "NoActionReactTimeMax");
    getStaticParam(&mTerritoryArea_s, "TerritoryArea");
    getStaticParam(&mNpcTerritoryArea_s, "NpcTerritoryArea");
    getStaticParam(&mNoPlayerTerritoryArea_s, "NoPlayerTerritoryArea");
    getStaticParam(&mSpreadDist_s, "SpreadDist");
    getStaticParam(&mEnlargeAwnRatio_s, "EnlargeAwnRatio");
    getStaticParam(&mNoticeTerrorLevel_s, "NoticeTerrorLevel");
    getStaticParam(&mSpeadDist2_s, "SpeadDist2");
    getStaticParam(&mHomePosRadius_s, "HomePosRadius");
    getStaticParam(&mSubsTerritoryArea_s, "SubsTerritoryArea");
    getStaticParam(&mLostExtinguishFireDist_s, "LostExtinguishFireDist");
    getStaticParam(&mShortRangeTerritoryArea_s, "ShortRangeTerritoryArea");
    getStaticParam(&mCloseRangeTerritoryArea_s, "CloseRangeTerritoryArea");
    getStaticParam(&mPressBreakObject_s, "PressBreakObject");
    getStaticParam(&mTerritoryHeight_s, "TerritoryHeight");
    getStaticParam(&mIsMindDoubtTarget_s, "IsMindDoubtTarget");
    getStaticParam(&mFortressTag_s, "FortressTag");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
    getAITreeVariable(&mPlayerSoundSealRefCount_a, "PlayerSoundSealRefCount");
    getAITreeVariable(&mSealNoPlayerAwnRequestCount_a, "SealNoPlayerAwnRequestCount");
}

bool EnemyNormal::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x100ed560u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ed550u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ed540u>>(type);
}

BOTW_EXPORT(0x025c2408, &EnemyNormal::enter_);
BOTW_EXPORT(0x025c6c6c, &EnemyNormal::loadParams_);

BOTW_EXPORT(0x025cb960, &EnemyNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
