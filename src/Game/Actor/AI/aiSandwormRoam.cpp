// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSandwormRoam.h"

namespace uking::ai {

bool SandwormRoam::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d87cu, 0x1048d878u, 0x1014deb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014dea4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014de94u>>(type);
}

bool SandwormRoam::init_(sead::Heap* heap) { return true; }

void SandwormRoam::leave_() {}

void SandwormRoam::loadParams_() {
    getStaticParam(&mJumpTimerBase_s, "JumpTimerBase");
    getStaticParam(&mJumpTimerRand_s, "JumpTimerRand");
    getStaticParam(&mJumpDistanceXZ_s, "JumpDistanceXZ");
}

BOTW_EXPORT(0x0288896c, &SandwormRoam::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02888100, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02888154, &SandwormRoam::init_);
BOTW_EXPORT(0x028886e0, &SandwormRoam::leave_);
BOTW_EXPORT(0x028886e4, &SandwormRoam::loadParams_);

} // namespace uking::ai
