// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGelJumpBase.h"

namespace uking::action {

void GelJumpBase::loadParams_() {
    getStaticParam(&mJumpNum_s, "JumpNum");
    getStaticParam(&mMoveBoneRotRatio_s, "MoveBoneRotRatio");
    getStaticParam(&mMoveBoneRotSpeedMin_s, "MoveBoneRotSpeedMin");
    getStaticParam(&mTurnSpeed_s, "TurnSpeed");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool GelJumpBase::init_(sead::Heap* heap) { return true; }

bool GelJumpBase::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487cacu, 0x10487ca8u, 0x10061b94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10061b84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10061b74u>>(type);
}

BOTW_EXPORT(0x02250f28, &GelJumpBase::loadParams_);

BOTW_EXPORT(0x02250254, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022502a8, &GelJumpBase::init_);
BOTW_EXPORT(0x02251684, &GelJumpBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
