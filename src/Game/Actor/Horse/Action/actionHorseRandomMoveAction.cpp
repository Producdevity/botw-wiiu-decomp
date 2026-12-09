// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseRandomMoveAction.h"

namespace uking::action {

bool HorseRandomMoveAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fddcu, 0x10492cf0u, 0x102a85c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104874b0u, 0x104874bcu, 0x102a85b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a85a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a8590u>>(type);
}

void HorseRandomMoveAction::loadParams_() {
    botw::abi::call<void>(0x032cbc04u, this); // uking::action::AnimalMoveGuidedBase::loadParams_
    getStaticParam(&mRadiusLimit_s, "RadiusLimit");
    getStaticParam(&mForwardDirDistCoefficient_s, "ForwardDirDistCoefficient");
    getStaticParam(&mDirRandomValue_s, "DirRandomValue");
    getStaticParam(&mDirRangeDegree_s, "DirRangeDegree");
    getStaticParam(&mRejectDistRatioByNavMeshQuery_s, "RejectDistRatioByNavMeshQuery");
    getStaticParam(&mIsCancelRequestedPathFirst_s, "IsCancelRequestedPathFirst");
}

BOTW_EXPORT(0x032cc44c, &HorseRandomMoveAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032cc548, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032cc25c, &HorseRandomMoveAction::loadParams_);

} // namespace uking::action
