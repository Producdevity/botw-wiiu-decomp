// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBalloonBase.h"

namespace uking::action {

void BalloonBase::loadParams_() {
    getStaticParam(&mUpLimitSpeed_s, "UpLimitSpeed");
    getStaticParam(&mMaxAccel_s, "MaxAccel");
    getStaticParam(&mMassScale_s, "MassScale");
    getStaticParam(&mHeightLimit_s, "HeightLimit");
    getStaticParam(&mBreakTimer_s, "BreakTimer");
    getStaticParam(&mWindAccScale_s, "WindAccScale");
    getStaticParam(&mWindSpdScale_s, "WindSpdScale");
    getStaticParam(&mStayAccScale_s, "StayAccScale");
    getStaticParam(&mReturnStrengthFactor_s, "ReturnStrengthFactor");
    getStaticParam(&mRemainsHeightLimit_s, "RemainsHeightLimit");
    getStaticParam(&mIsChaseInitHeight_s, "IsChaseInitHeight");
    getStaticParam(&mReturnToOriginalPos_s, "ReturnToOriginalPos");
    getAITreeVariable(&mBalloonHungActorBaseProcID_a, "BalloonHungActorBaseProcID");
    getAITreeVariable(&mIsFlyingBalloon_a, "IsFlyingBalloon");
}

bool BalloonBase::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048784cu, 0x10487850u, 0x10021404u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100213e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100213d4u>>(type);
}

BOTW_EXPORT(0x02102ec4, &BalloonBase::loadParams_);

BOTW_EXPORT(0x02103960, &BalloonBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
