// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonFixPlacement.h"

namespace uking::action {

bool DragonFixPlacement::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f94u, 0x10487f98u, 0x10033e08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487f8cu, 0x10487f90u, 0x10033df8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10033de8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10033dd8u>>(type);
}

bool DragonFixPlacement::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0233c838u, this, heap);
}

void DragonFixPlacement::loadParams_() {
    botw::abi::call<void>(0x0233c904u, this); // base::loadParams_
    getStaticParam(&mBlendStartFrame_s, "BlendStartFrame");
    getStaticParam(&mHeadFixedModeTime_s, "HeadFixedModeTime");
    getStaticParam(&mRailAdjustModeTime_s, "RailAdjustModeTime");
    getStaticParam(&mCameraVibStartFrame_s, "CameraVibStartFrame");
    getStaticParam(&mCameraVibLoop_s, "CameraVibLoop");
    getStaticParam(&mBlendStartRate_s, "BlendStartRate");
    getStaticParam(&mBlendTime_s, "BlendTime");
    getStaticParam(&mCameraVibPower_s, "CameraVibPower");
    getStaticParam(&mCameraVibRange_s, "CameraVibRange");
    getStaticParam(&mRotate_s, "Rotate");
    getStaticParam(&mPosition_s, "Position");
}

BOTW_EXPORT(0x0216a084, &DragonFixPlacement::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02169254, &DragonFixPlacement::init_);
BOTW_EXPORT(0x02169c00, &DragonFixPlacement::loadParams_);

} // namespace uking::action
