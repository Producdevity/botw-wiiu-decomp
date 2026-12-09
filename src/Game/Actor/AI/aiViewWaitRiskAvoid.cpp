// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiViewWaitRiskAvoid.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void ViewWaitRiskAvoid::loadParams_() {
    botw::abi::call<void>(0x0295f99cu, this); // base::loadParams_
    getStaticParam(&mAvoidFrame_s, "AvoidFrame");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mSpaceAngle_s, "SpaceAngle");
    getStaticParam(&mSpaceDist_s, "SpaceDist");
}

bool ViewWaitRiskAvoid::init_(sead::Heap* heap) { return true; }

void ViewWaitRiskAvoid::leave_() {}

bool ViewWaitRiskAvoid::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e16cu, 0x1048e168u, 0x1016e7a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c4fcu, 0x1048c500u, 0x1016e798u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016e788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016e778u>>(type);
}

BOTW_EXPORT(0x0296108c, &ViewWaitRiskAvoid::loadParams_);

BOTW_EXPORT(0x02961024, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02961078, &ViewWaitRiskAvoid::init_);
BOTW_EXPORT(0x02961088, &ViewWaitRiskAvoid::leave_);
BOTW_EXPORT(0x029629c8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02962b00, &ViewWaitRiskAvoid::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
