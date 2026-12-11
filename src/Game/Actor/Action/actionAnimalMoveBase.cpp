// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalMoveBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct AnimalMoveCtrlView {
    BOTW_PAD(0x00, 0x08);
    u8 mSub08[0x4]{};
    BOTW_PAD(0x0c, 0xb0);
    be<s32> mHorseGearInputBc{};
};
BOTW_CHECK_OFFSET(AnimalMoveCtrlView, mSub08, 0x08);
BOTW_CHECK_OFFSET(AnimalMoveCtrlView, mHorseGearInputBc, 0xbc);

} // namespace

void AnimalMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
    auto* ctrl = detail::vcallAt<AnimalMoveCtrlView*>(detail::ptrOf(mActor), 0xe8, 0x424);
    if (!ctrl) {
        detail::setFailed(this);
        return;
    }
    s32 gear = static_cast<s32>(*detail::ptrOf(mMinUseGear_s));
    const s32 maxGear = static_cast<s32>(*detail::ptrOf(mMaxUseGear_s));
    if (maxGear >= gear) {
        const u32 span = static_cast<u32>(maxGear + 1) - static_cast<u32>(gear);
        auto* rng =
            detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046c948u)));
        const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
        gear = static_cast<s32>(
            static_cast<u32>(gear) +
            static_cast<u32>((static_cast<u64>(r) * static_cast<u64>(span)) >> 32));
    }
    mChosenGear = gear;
    s32 useGear = gear;
    if (*reinterpret_cast<const u8*>(detail::ptrOf(mCanUseHorseGearInput_s)) != 0) {
        const s32 inputGear = static_cast<s32>(ctrl->mHorseGearInputBc);
        if (inputGear > 0) {
            useGear = inputGear;
        }
    }
    botw::GuestLocal<be<s32>> gearType;
    botw::GuestLocal<be<s32>> gearVal;
    *gearType = static_cast<s32>(*detail::ptrOf(mUseGearType_s));
    *gearVal = useGear;
    botw::abi::call<void>(0x032e1190u, ctrl, gearType.ptr(), gearVal.ptr());
    botw::abi::call<void>(0x032fdfbcu, ctrl->mSub08, 0u);
}

void AnimalMoveBase::loadParams_() {
    getStaticParam(&mMinUseGear_s, "MinUseGear");
    getStaticParam(&mMaxUseGear_s, "MaxUseGear");
    getStaticParam(&mUseGearType_s, "UseGearType");
    getStaticParam(&mMinGearAtAutoGearDown_s, "MinGearAtAutoGearDown");
    getStaticParam(&mGoalDistanceTolerance_s, "GoalDistanceTolerance");
    getStaticParam(&mCanUseHorseGearInput_s, "CanUseHorseGearInput");
    getStaticParam(&mIsAutoGearDownEnabled_s, "IsAutoGearDownEnabled");
    getStaticParam(&mHasToDecelerateNearGoal_s, "HasToDecelerateNearGoal");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool AnimalMoveBase::init_(sead::Heap* heap) { return true; }

void AnimalMoveBase::leave_() {}

bool AnimalMoveBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104873c4u, 0x104873c8u, 0x10017b4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10017b3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10017b2cu>>(type);
}

BOTW_EXPORT(0x020c68f4, &AnimalMoveBase::loadParams_);

BOTW_EXPORT(0x020c5e98, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020c5eec, &AnimalMoveBase::init_);
BOTW_EXPORT(0x020c5ef4, &AnimalMoveBase::enter_);
BOTW_EXPORT(0x020c68f0, &AnimalMoveBase::leave_);
BOTW_EXPORT(0x020c7158, &AnimalMoveBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
