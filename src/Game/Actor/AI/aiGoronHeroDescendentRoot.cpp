// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGoronHeroDescendentRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool GoronHeroDescendentRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c300u, 0x1048c2fcu, 0x10104a70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10104928u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10104918u>>(type);
}

void GoronHeroDescendentRoot::leave_() {
    struct TargetView {
        BOTW_PAD(0x00, 0x24);
        gptr<void> mField24{};
    };
    BOTW_CHECK_OFFSET(TargetView, mField24, 0x24);
    auto* target = botw::abi::call<TargetView*>(0x037966a8u, rawPtr(mActor));
    if (!target)
        return;
    auto* param = botw::abi::call<be<f32>*>(0x03456f8cu, rawPtr(target->mField24));
    *param = 50.0f;
}

void GoronHeroDescendentRoot::loadParams_() {
    getStaticParam(&mGuardEndDelayTime_s, "GuardEndDelayTime");
    getStaticParam(&mWhistleReactTimeGo_s, "WhistleReactTimeGo");
    getStaticParam(&mWhistleReactTimeStop_s, "WhistleReactTimeStop");
    getStaticParam(&mAppearWaitTime_s, "AppearWaitTime");
    getStaticParam(&mPlayerNearDist_s, "PlayerNearDist");
    getStaticParam(&mPlayerLeaveDist_s, "PlayerLeaveDist");
    getStaticParam(&mPlayerSeparateDist_s, "PlayerSeparateDist");
    getStaticParam(&mFollowModeFlagName_s, "FollowModeFlagName");
    getStaticParam(&mPlayerFollowOffset_s, "PlayerFollowOffset");
}

BOTW_EXPORT(0x0266f7a4, &GoronHeroDescendentRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0266da60, &GoronHeroDescendentRoot::leave_);
BOTW_EXPORT(0x0266daa0, &GoronHeroDescendentRoot::loadParams_);

} // namespace uking::ai
