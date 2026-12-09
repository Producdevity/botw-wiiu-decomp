// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSideStepWait.h"

namespace uking::action {

bool SideStepWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a668u, 0x1048a664u, 0x1009ef08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009eef8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009eee8u>>(type);
}

void SideStepWait::loadParams_() {
    getStaticParam(&mFirstStepDist_s, "FirstStepDist");
    getStaticParam(&mSecondStepDist_s, "SecondStepDist");
    getStaticParam(&mThirdStepDist_s, "ThirdStepDist");
    getStaticParam(&mFourthStepDist_s, "FourthStepDist");
    getStaticParam(&mGravity_s, "Gravity");
    getStaticParam(&mFirstStepHeight_s, "FirstStepHeight");
    getStaticParam(&mSecondStepHeight_s, "SecondStepHeight");
    getStaticParam(&mThirdStepHeight_s, "ThirdStepHeight");
    getStaticParam(&mFourthStepHeight_s, "FourthStepHeight");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mStopRotSpeedRatio_s, "StopRotSpeedRatio");
}

BOTW_EXPORT(0x023b87e0, &SideStepWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b7d74, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023b855c, &SideStepWait::loadParams_);

} // namespace uking::action
