// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMoveToPosition.h"

#include "Game/Actor/Action/actionCommon.h"
#include <bit>

namespace uking::action {

namespace {

struct GuardianMoveCtrlView {
    BOTW_PAD(0x00, 0x15c);
    sead::Vector3f mTargetPos{};
    sead::Vector3f mTargetDir{};
    BOTW_PAD(0x174, 0x23);
    be<u8> mHasTarget{};
    u8 mMutex[0x3c]{};
    be<u32> mFlags{};
    BOTW_PAD(0x1d8, 0x18);
    sead::Vector3f mVelocity{};
    BOTW_PAD(0x1fc, 0x4c);
    be<u8> mMoveActive{};
    BOTW_PAD(0x249, 0x37);
    be<f32> mMoveSpeed{};
};
BOTW_CHECK_OFFSET(GuardianMoveCtrlView, mTargetPos, 0x15c);
BOTW_CHECK_OFFSET(GuardianMoveCtrlView, mTargetDir, 0x168);
BOTW_CHECK_OFFSET(GuardianMoveCtrlView, mHasTarget, 0x197);
BOTW_CHECK_OFFSET(GuardianMoveCtrlView, mMutex, 0x198);
BOTW_CHECK_OFFSET(GuardianMoveCtrlView, mFlags, 0x1d4);
BOTW_CHECK_OFFSET(GuardianMoveCtrlView, mVelocity, 0x1f0);
BOTW_CHECK_OFFSET(GuardianMoveCtrlView, mMoveActive, 0x248);
BOTW_CHECK_OFFSET(GuardianMoveCtrlView, mMoveSpeed, 0x280);

} // namespace

void GuardianMoveToPosition::loadParams_() {
    botw::abi::call<void>(0x0226ca64u, this); // base::loadParams_
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mDecelerate_s, "Decelerate");
    getDynamicParam(&mDynTargetPos_d, "DynTargetPos");
    getDynamicParam(&mDynStartPos_d, "DynStartPos");
}

bool GuardianMoveToPosition::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489348u, 0x10489344u, 0x10069b34u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048926cu, 0x10489270u, 0x10069b24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10069b14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10069b04u>>(type);
}

bool GuardianMoveToPosition::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0226c884u, this, heap);
}

void GuardianMoveToPosition::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0226c9f4u, this, params);
    mElapsedTime = detail::readGlobal<f32>(0x10069b44u);
    mFlags.set(Flag_Changeable);
    auto* ctrl = detail::vcallAt<GuardianMoveCtrlView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (!ctrl) {
        detail::setFailed(this);
        return;
    }
    botw::abi::call<void>(0x03467dd8u, ctrl);
    botw::abi::call<void>(0x030bb668u, ctrl->mMutex);
    ctrl->mFlags = (static_cast<u32>(ctrl->mFlags) | 0x00010000u) & 0xffdfefffu;
    ctrl->mMoveActive = 0;

    auto* nan_guard = detail::globalPtr<be<u32>>(0x10485d38u);
    auto* nan_slot = detail::globalPtr<be<f32>>(0x10486b1cu);
    if (static_cast<u32>(*nan_guard) == 0) {
        *nan_guard = 1u;
        *nan_slot = std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 nan_val = static_cast<f32>(*nan_slot);
    ctrl->mTargetPos.x = nan_val;
    ctrl->mTargetPos.y = nan_val;
    ctrl->mTargetPos.z = nan_val;
    if (static_cast<u32>(*nan_guard) == 0) {
        *nan_guard = 1u;
        *nan_slot = std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 nan_val2 = static_cast<f32>(*nan_slot);
    const f32 zero = detail::readGlobal<f32>(0x10069ae0u);
    ctrl->mTargetDir.x = nan_val2;
    ctrl->mTargetDir.y = nan_val2;
    ctrl->mTargetDir.z = nan_val2;
    ctrl->mVelocity.x = zero;
    ctrl->mVelocity.y = zero;
    ctrl->mVelocity.z = zero;
    ctrl->mMoveSpeed = zero;
    ctrl->mHasTarget = 0;
    botw::abi::call<void>(0x030bb69cu, ctrl->mMutex);
}

void GuardianMoveToPosition::leave_() {
    botw::abi::call<void>(0x0226ca34u, this);
    auto* ctrl = detail::vcallAt<GuardianMoveCtrlView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (ctrl == nullptr)
        return;
    botw::abi::call<void>(0x030bb668u, ctrl->mMutex);
    ctrl->mFlags = (static_cast<u32>(ctrl->mFlags) | 0x00010000u) & 0xffdfefffu;
    ctrl->mMoveActive = 0;

    auto* nan_guard = detail::globalPtr<be<u32>>(0x10485d38u);
    auto* nan_slot = detail::globalPtr<be<f32>>(0x10486b1cu);
    if (static_cast<u32>(*nan_guard) == 0) {
        *nan_guard = 1u;
        *nan_slot = std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 nan_val = static_cast<f32>(*nan_slot);
    ctrl->mTargetPos.x = nan_val;
    ctrl->mTargetPos.y = nan_val;
    ctrl->mTargetPos.z = nan_val;
    if (static_cast<u32>(*nan_guard) == 0) {
        *nan_guard = 1u;
        *nan_slot = std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 nan_val2 = static_cast<f32>(*nan_slot);
    const f32 zero = detail::readGlobal<f32>(0x10069ae0u);
    ctrl->mTargetDir.x = nan_val2;
    ctrl->mTargetDir.y = nan_val2;
    ctrl->mTargetDir.z = nan_val2;
    ctrl->mVelocity.x = zero;
    ctrl->mVelocity.y = zero;
    ctrl->mVelocity.z = zero;
    ctrl->mMoveSpeed = zero;
    ctrl->mHasTarget = 0;
    botw::abi::call<void>(0x030bb69cu, ctrl->mMutex);
}

BOTW_EXPORT(0x02275f4c, &GuardianMoveToPosition::init_);
BOTW_EXPORT(0x02275f50, &GuardianMoveToPosition::enter_);
BOTW_EXPORT(0x0227653c, &GuardianMoveToPosition::leave_);
BOTW_EXPORT(0x02276660, &GuardianMoveToPosition::loadParams_);

BOTW_EXPORT(0x02276dac, &GuardianMoveToPosition::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
