// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionJumpTackle.h"

namespace uking::action {

void JumpTackle::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mMinSpeed_s, "MinSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpHeightMaxOffset_s, "JumpHeightMaxOffset");
    getStaticParam(&mIsFinishedAtPreLandFrame_s, "IsFinishedAtPreLandFrame");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool JumpTackle::init_(sead::Heap* heap) { return true; }

bool JumpTackle::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489024u, 0x10489028u, 0x10074374u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007433cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007432cu>>(type);
}

BOTW_EXPORT(0x022bf6d8, &JumpTackle::loadParams_);

BOTW_EXPORT(0x022bf118, &JumpTackle::init_);
BOTW_EXPORT(0x022bfe18, &JumpTackle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
