// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASHoldLinearMove.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkASHoldLinearMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488888u, 0x10488884u, 0x1004cc54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004cc44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004cc34u>>(type);
}

bool ForkASHoldLinearMove::init_(sead::Heap* heap) { return true; }

void ForkASHoldLinearMove::leave_() {}

void ForkASHoldLinearMove::loadParams_() {
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mRotRestRatio_s, "RotRestRatio");
    getStaticParam(&mPosRestRatio_s, "PosRestRatio");
    getStaticParam(&mMoveDir_s, "MoveDir");
    getStaticParam(&mGravityTransReduce_s, "GravityTransReduce");
}

void ForkASHoldLinearMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x021ea5a0, &ForkASHoldLinearMove::enter_);
BOTW_EXPORT(0x021ea938, &ForkASHoldLinearMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021ea544, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021ea598, &ForkASHoldLinearMove::init_);
BOTW_EXPORT(0x021ea76c, &ForkASHoldLinearMove::leave_);
BOTW_EXPORT(0x021ea770, &ForkASHoldLinearMove::loadParams_);

BOTW_EXPORT(0x021ea4b0, &constructAction<ForkASHoldLinearMove, 0x1004ccc0u>);

} // namespace uking::action
