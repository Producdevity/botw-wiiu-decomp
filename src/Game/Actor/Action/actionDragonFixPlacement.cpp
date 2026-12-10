// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonFixPlacement.h"

#include "Game/Actor/Action/actionCommon.h"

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

void DragonFixPlacement::leave_() {
    botw::abi::call<void>(0x0233c900u, this);
    auto* gval_1 = detail::readGlobalPtr(0x104867c4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867c0u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u16 val_3 = detail::readField<u16>(detail::ptrOf(mActor), 0x16cc);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1654, 1.0f);
        detail::writeField<u16>(detail::ptrOf(mActor), 0x16cc,
                                static_cast<u16>((val_3 & 0xffffffbfu)));
        return;
    } else {
        detail::writeGlobal<u32>(0x104867c4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104867c0u, static_cast<u32>(0x10033e58u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867c0u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u16 val_5 = detail::readField<u16>(detail::ptrOf(mActor), 0x16cc);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1654, 1.0f);
        detail::writeField<u16>(detail::ptrOf(mActor), 0x16cc,
                                static_cast<u16>((val_5 & 0xffffffbfu)));
        return;
    }
}

BOTW_EXPORT(0x02169b60, &DragonFixPlacement::leave_);
BOTW_EXPORT(0x0216a084, &DragonFixPlacement::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02169254, &DragonFixPlacement::init_);
BOTW_EXPORT(0x02169c00, &DragonFixPlacement::loadParams_);

} // namespace uking::action
