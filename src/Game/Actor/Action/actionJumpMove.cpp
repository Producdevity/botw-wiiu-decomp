// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionJumpMove.h"

namespace uking::action {

bool JumpMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104897f0u, 0x104897ecu, 0x1007419cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007418cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007417cu>>(type);
}

bool JumpMove::init_(sead::Heap* heap) { return true; }

void JumpMove::leave_() {}

void JumpMove::loadParams_() {
    getStaticParam(&mPreJumpWait_s, "PreJumpWait");
    getStaticParam(&mMaxMoveSpeed_s, "MaxMoveSpeed");
    getStaticParam(&mMinMoveSpeed_s, "MinMoveSpeed");
    getStaticParam(&mRandAngleLimit_s, "RandAngleLimit");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mASKey_s, "ASKey");
}

BOTW_EXPORT(0x022beee4, &JumpMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022befa8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022be190, &JumpMove::init_);
BOTW_EXPORT(0x022bed04, &JumpMove::leave_);
BOTW_EXPORT(0x022bed08, &JumpMove::loadParams_);

} // namespace uking::action
