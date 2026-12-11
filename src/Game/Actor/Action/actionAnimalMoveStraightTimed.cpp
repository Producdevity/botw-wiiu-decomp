// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalMoveStraightTimed.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool AnimalMoveStraightTimed::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874a8u, 0x104874acu, 0x10017d78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10017d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10017d58u>>(type);
}

bool AnimalMoveStraightTimed::init_(sead::Heap* heap) { return true; }

void AnimalMoveStraightTimed::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 frames = static_cast<f32>(static_cast<s32>(*detail::ptrOf(mFramesUntilFinish_s)));
    mTimer = frames;
    mInitTimer = frames;
    mElapsed = -1.0f;
    auto* ctrl = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x424);
    if (!ctrl) {
        detail::setFailed(this);
        return;
    }
    const u32 minGear = static_cast<u32>(static_cast<s32>(*detail::ptrOf(mMinUseGear_s)));
    const u32 maxGear = static_cast<u32>(static_cast<s32>(*detail::ptrOf(mMaxUseGear_s)));
    const u32 span = maxGear - minGear;
    auto* rng = detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046c948u)));
    const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
    const u32 chosenGear =
        minGear + static_cast<u32>((static_cast<u64>(r) * static_cast<u64>(span)) >> 32);
    botw::GuestLocal<be<s32>> gearType;
    botw::GuestLocal<be<u32>> gearVal;
    *gearType = static_cast<s32>(*detail::ptrOf(mUseGearType_s));
    *gearVal = chosenGear;
    botw::abi::call<void>(0x032e1190u, ctrl, gearType.ptr(), gearVal.ptr());
}

void AnimalMoveStraightTimed::leave_() {
    auto* animal_unit = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (animal_unit)
        botw::abi::call<void>(0x034679dcu, animal_unit);
}

void AnimalMoveStraightTimed::loadParams_() {
    getStaticParam(&mFramesUntilFinish_s, "FramesUntilFinish");
    getStaticParam(&mMinUseGear_s, "MinUseGear");
    getStaticParam(&mMaxUseGear_s, "MaxUseGear");
    getStaticParam(&mUseGearType_s, "UseGearType");
    getStaticParam(&mMinGearAtAutoGearDown_s, "MinGearAtAutoGearDown");
    getStaticParam(&mLOSCheckTimeAhead_s, "LOSCheckTimeAhead");
    getStaticParam(&mIsFinishOnLOSCheckFail_s, "IsFinishOnLOSCheckFail");
    getStaticParam(&mUseDesiredMoveDir_s, "UseDesiredMoveDir");
    getStaticParam(&mIsAutoGearDownEnabled_s, "IsAutoGearDownEnabled");
}

BOTW_EXPORT(0x020c7c3c, &AnimalMoveStraightTimed::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020c72fc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020c7350, &AnimalMoveStraightTimed::init_);
BOTW_EXPORT(0x020c7358, &AnimalMoveStraightTimed::enter_);
BOTW_EXPORT(0x020c79b8, &AnimalMoveStraightTimed::leave_);
BOTW_EXPORT(0x020c79f4, &AnimalMoveStraightTimed::loadParams_);

} // namespace uking::action
