// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSandwormCircleMoveTarget.h"

namespace uking::ai {

void SandwormCircleMoveTarget::loadParams_() {
    getStaticParam(&mDirection_s, "Direction");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mRadiusMargin_s, "RadiusMargin");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mFrontCheckLength_s, "FrontCheckLength");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SandwormCircleMoveTarget::init_(sead::Heap* heap) { return true; }

void SandwormCircleMoveTarget::leave_() {}

bool SandwormCircleMoveTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d83cu, 0x1048d838u, 0x1014cc6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014cc5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014cc4cu>>(type);
}

BOTW_EXPORT(0x02881cc0, &SandwormCircleMoveTarget::loadParams_);

BOTW_EXPORT(0x0287f6d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0287f724, &SandwormCircleMoveTarget::init_);
BOTW_EXPORT(0x02881cbc, &SandwormCircleMoveTarget::leave_);
BOTW_EXPORT(0x02882634, &SandwormCircleMoveTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
