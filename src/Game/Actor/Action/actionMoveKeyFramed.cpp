// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveKeyFramed.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void MoveKeyFramed::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mAxisY_d, "AxisY");
    getDynamicParam(&mAxisZ_d, "AxisZ");
}

bool MoveKeyFramed::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b10u, 0x10489b0cu, 0x1007d710u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007d700u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007d6f0u>>(type);
}

BOTW_EXPORT(0x022fd118, &constructAction<MoveKeyFramed, 0x1007d754u>);
BOTW_EXPORT(0x022fd1a4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022fd43c, &MoveKeyFramed::loadParams_);
BOTW_EXPORT(0x022fda68, &MoveKeyFramed::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
