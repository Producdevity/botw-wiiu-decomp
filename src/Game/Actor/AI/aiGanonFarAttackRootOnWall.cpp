#include "Game/Actor/AI/aiGanonFarAttackRootOnWall.h"

namespace uking::ai {

void GanonFarAttackRootOnWall::leave_() { botw::abi::call<void>(0x0263d0ecu, this); }

bool GanonFarAttackRootOnWall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c13cu, 0x1048c140u, 0x100fd6f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fd6e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fd6d4u>>(type);
}

void GanonFarAttackRootOnWall::loadParams_() {
    getStaticParam(&mPillarMax_s, "PillarMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mViewPos_d, "ViewPos");
}

BOTW_EXPORT(0x0263d2f4, &GanonFarAttackRootOnWall::loadParams_);
BOTW_EXPORT(0x0263bf74, (&constructAiZero<GanonFarAttackRootOnWall, kAiCtor, 0x100fd95cu>));
BOTW_EXPORT(0x0263c008, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0263d2f0, &GanonFarAttackRootOnWall::leave_);
BOTW_EXPORT(0x0263dfc4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0263e000, &aiPostLeave);
BOTW_EXPORT(0x0263e00c, &GanonFarAttackRootOnWall::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
