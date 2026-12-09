// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASHoldLegTurn.h"

namespace uking::action {

bool ForkASHoldLegTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048887cu, 0x10488880u, 0x1004ca9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004ca8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004ca7cu>>(type);
}

bool ForkASHoldLegTurn::init_(sead::Heap* heap) { return true; }

void ForkASHoldLegTurn::loadParams_() {
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mStopRotSpeedRatio_s, "StopRotSpeedRatio");
    getStaticParam(&mTargetPosNoUpdateArea_s, "TargetPosNoUpdateArea");
    getStaticParam(&mIsFixBoneWithGround_s, "IsFixBoneWithGround");
    getStaticParam(&mRotBaseBoneName_s, "RotBaseBoneName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void ForkASHoldLegTurn::calc_() { botw::abi::tail_call<void>(0x021e9dd8u, this); }

BOTW_EXPORT(0x021e9ed4, &ForkASHoldLegTurn::calc_);
BOTW_EXPORT(0x021ea3f4, &ForkASHoldLegTurn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021e9c40, &ForkASHoldLegTurn::init_);
BOTW_EXPORT(0x021e9f08, &ForkASHoldLegTurn::loadParams_);

} // namespace uking::action
