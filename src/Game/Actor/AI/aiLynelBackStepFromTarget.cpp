// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelBackStepFromTarget.h"

namespace uking::ai {

bool LynelBackStepFromTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cac0u, 0x1048cabcu, 0x101213e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101213d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101213c0u>>(type);
}

bool LynelBackStepFromTarget::init_(sead::Heap* heap) { return true; }

void LynelBackStepFromTarget::leave_() {}

void LynelBackStepFromTarget::loadParams_() {
    getStaticParam(&mMoveDistMin_s, "MoveDistMin");
    getStaticParam(&mMoveDist_s, "MoveDist");
    getStaticParam(&mAddCheckAngle_s, "AddCheckAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0273c750, &LynelBackStepFromTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0273bd40, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0273bd94, &LynelBackStepFromTarget::init_);
BOTW_EXPORT(0x0273c1d8, &LynelBackStepFromTarget::leave_);
BOTW_EXPORT(0x0273c1dc, &LynelBackStepFromTarget::loadParams_);

} // namespace uking::ai
