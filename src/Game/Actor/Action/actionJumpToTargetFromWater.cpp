// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionJumpToTargetFromWater.h"

namespace uking::action {

bool JumpToTargetFromWater::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104897f4u, 0x104897f8u, 0x10074984u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048775cu, 0x10487758u, 0x10074974u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10074964u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10074954u>>(type);
}

bool JumpToTargetFromWater::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022c05f0u, this, heap);
}
void JumpToTargetFromWater::calc_() { botw::abi::tail_call<void>(0x022c0b94u, this); }

void JumpToTargetFromWater::loadParams_() {
    botw::abi::call<void>(0x022c0f2cu, this);
    getStaticParam(&mFloatCycleTime_s, "FloatCycleTime");
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatRadius_s, "FloatRadius");
    getStaticParam(&mPreJumpAS_s, "PreJumpAS");
    getStaticParam(&mJumpAS_s, "JumpAS");
    getStaticParam(&mLandAS_s, "LandAS");
}

BOTW_EXPORT(0x022c1c14, &JumpToTargetFromWater::loadParams_);
BOTW_EXPORT(0x022c1b78, &JumpToTargetFromWater::init_);
BOTW_EXPORT(0x022c1bd0, &JumpToTargetFromWater::calc_);
BOTW_EXPORT(0x022c22d0, &JumpToTargetFromWater::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
