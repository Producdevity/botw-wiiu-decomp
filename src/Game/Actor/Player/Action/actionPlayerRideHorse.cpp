// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerRideHorse.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PlayerRideHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffe8u, 0x10491088u, 0x101d6708u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d66f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d66e8u>>(type);
}

bool PlayerRideHorse::init_(sead::Heap* heap) { return true; }

void PlayerRideHorse::loadParams_() {
    getStaticParam(&mAccelerateInputDelayGear0_s, "AccelerateInputDelayGear0");
    getStaticParam(&mAccelerateInputDelayGear1_s, "AccelerateInputDelayGear1");
    getStaticParam(&mAccelerateInputDelayGear2_s, "AccelerateInputDelayGear2");
    getStaticParam(&mAccelerateInputDelayGear3_s, "AccelerateInputDelayGear3");
    getStaticParam(&mAccelerateInputDelayGearTop_s, "AccelerateInputDelayGearTop");
    getStaticParam(&mAccInputIgnoreFramesGear0_s, "AccInputIgnoreFramesGear0");
    getStaticParam(&mAccInputIgnoreFramesGear1_s, "AccInputIgnoreFramesGear1");
    getStaticParam(&mAccInputIgnoreFramesGear2_s, "AccInputIgnoreFramesGear2");
    getStaticParam(&mAccInputIgnoreFramesGear3_s, "AccInputIgnoreFramesGear3");
    getStaticParam(&mAccInputIgnoreFramesGearTop_s, "AccInputIgnoreFramesGearTop");
    getStaticParam(&mDecelerateInputThreshold_s, "DecelerateInputThreshold");
    getStaticParam(&mStopInputFrames_s, "StopInputFrames");
    getStaticParam(&mAccelerateInputThreshold_s, "AccelerateInputThreshold");
    getStaticParam(&mMoveBackInputThreshold_s, "MoveBackInputThreshold");
    getStaticParam(&mStickXClampAtGear0_s, "StickXClampAtGear0");
    getStaticParam(&mTurnStickXInputThreshold_s, "TurnStickXInputThreshold");
    getStaticParam(&mConstraintBreakThreshold_s, "ConstraintBreakThreshold");
    getDynamicParam(&mHasToPlayRidingOnAS_d, "HasToPlayRidingOnAS");
}

void PlayerRideHorse::leave_() {
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x414);
    if (res_1 == 0) {
        return;
    }
    u16 val_2 = detail::readField<u16>(detail::globalPtr(res_1), 0x18);
    detail::writeField<u16>(detail::globalPtr(res_1), 0x18, static_cast<u16>((val_2 & 0xfff3u)));
    auto* gval_3 = detail::readGlobalPtr(0x10487000u);
    if (gval_3 != nullptr) {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0x1c, 0xc,
                                         detail::globalPtr(0x10487e94u));
        if (res_4 == 0) {
            return;
        }
        detail::writeField<f32>(detail::globalPtr(res_1), 0x1f4, 0.0f);
        return;
    } else {
        detail::writeGlobal<u32>(0x10487000u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10487e94u, static_cast<u32>(0x101d6738u));
        u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0x1c, 0xc,
                                         detail::globalPtr(0x10487e94u));
        if (res_5 == 0) {
            return;
        }
        detail::writeField<f32>(detail::globalPtr(res_1), 0x1f4, 0.0f);
        return;
    }
}

BOTW_EXPORT(0x02cc729c, &PlayerRideHorse::leave_);
BOTW_EXPORT(0x02cc86d0, &PlayerRideHorse::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cc2a14, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cc2a68, &PlayerRideHorse::init_);
BOTW_EXPORT(0x02cc7340, &PlayerRideHorse::loadParams_);

} // namespace uking::action
