// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyBaseFindPlayer.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void EnemyBaseFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mLastPos.x = -100000.0f;
    mLastPos.y = 0.0f;
    mLastPos.z = 0.0f;
    botw::abi::call<void>(0x02591c0cu, this);

    if (botw::abi::call<u32>(0x0294ee18u, rawPtr(mActor)) != 0u)
        botw::abi::call<void>(0x02591abcu, this);

    mLastDist = -1.0f;
    const s32 t0 = *rawPtr(mRetTiredFromTime_s);
    mTiredTimer = t0;
    mTiredTimerMax = t0;
    const s32 t1 = *rawPtr(mRetTiredFromTime_s);
    mRetTiredTimer = t1;
    mRetTiredTimerMax = t1;
    mStateFlags = (static_cast<u32>(mStateFlags) & ~4u) | 8u;

    if (botw::abi::call<u32>(0x0294e318u, rawPtr(mActor)) == 0u) {
        botw::abi::call<void>(0x02591cf0u, this);
        return;
    }

    if (virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u) != nullptr) {
        if (virtualCall<u32>(this, 0x0Cu, 37u) != 0u) {
            botw::abi::call<void>(0x02591c40u, this);
            return;
        }
        if (virtualCall<u32>(this, 0x0Cu, 34u) != 0u) {
            virtualCall<void>(this, 0x0Cu, 39u);
            return;
        }
        if (botw::abi::call<u32>(0x0294ee18u, rawPtr(mActor)) == 1u) {
            botw::abi::call<void>(0x02591cf0u, this);
            return;
        }
        if (botw::abi::call<u32>(0x02591e4cu, this) != 0u) {
            botw::abi::call<void>(0x02592850u, this);
            return;
        }
        mStateFlags = static_cast<u32>(mStateFlags) | 1u;
        botw::abi::call<void>(0x02591cf0u, this);
        return;
    }

    if (virtualCall<u32>(this, 0x0Cu, 34u) != 0u) {
        virtualCall<void>(this, 0x0Cu, 39u);
        return;
    }
    botw::abi::call<void>(0x02591cf0u, this);
}

void EnemyBaseFindPlayer::loadParams_() {
    getStaticParam(&mSurpriseAttackPer_s, "SurpriseAttackPer");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mSurpriseAttackTime_s, "SurpriseAttackTime");
    getStaticParam(&mSurpriseAttackTimeRand_s, "SurpriseAttackTimeRand");
    getStaticParam(&mRerouteTimeMin_s, "RerouteTimeMin");
    getStaticParam(&mRerouteTimeMax_s, "RerouteTimeMax");
    getStaticParam(&mRestreintTime_s, "RestreintTime");
    getStaticParam(&mRetTiredFromTime_s, "RetTiredFromTime");
    getStaticParam(&mSurpriseAttackRange_s, "SurpriseAttackRange");
    getStaticParam(&mAttackRange_s, "AttackRange");
    getStaticParam(&mAttackVMin_s, "AttackVMin");
    getStaticParam(&mAttackVMax_s, "AttackVMax");
    getStaticParam(&mSwiftAttackVMin_s, "SwiftAttackVMin");
    getStaticParam(&mSwiftAttackVMax_s, "SwiftAttackVMax");
    getStaticParam(&mRestreintTiredDist_s, "RestreintTiredDist");
    getStaticParam(&mForceFirstAttackDist_s, "ForceFirstAttackDist");
    getStaticParam(&mRetForceFirstAttackDist_s, "RetForceFirstAttackDist");
    getStaticParam(&mPathTooLongDist_s, "PathTooLongDist");
    getStaticParam(&mNoSearchFromTiredDist_s, "NoSearchFromTiredDist");
    getAITreeVariable(&mIsTryingReturnRestreint_a, "IsTryingReturnRestreint");
}

bool EnemyBaseFindPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x100e7d40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e7d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e7d20u>>(type);
}

BOTW_EXPORT(0x02592a30, &EnemyBaseFindPlayer::enter_);
BOTW_EXPORT(0x02594ef8, &EnemyBaseFindPlayer::loadParams_);

BOTW_EXPORT(0x02596254, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0259629c, &EnemyBaseFindPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02596358, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
