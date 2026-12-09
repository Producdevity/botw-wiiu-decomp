// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionDefTurnAction.h"

namespace uking::action {

void DefTurnAction::loadParams_() {
    getStaticParam(&mWaitRotate_s, "WaitRotate");
    getStaticParam(&mRotateSpeed_s, "RotateSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool DefTurnAction::init_(sead::Heap* heap) { return true; }

void DefTurnAction::leave_() {}

bool DefTurnAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcf4u, 0x10492cd0u, 0x102a71f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a71e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a71d0u>>(type);
}

BOTW_EXPORT(0x032c0f94, &DefTurnAction::loadParams_);

BOTW_EXPORT(0x032c0934, &DefTurnAction::init_);
BOTW_EXPORT(0x032c0f90, &DefTurnAction::leave_);
BOTW_EXPORT(0x032c1440, &DefTurnAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032c14fc, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
