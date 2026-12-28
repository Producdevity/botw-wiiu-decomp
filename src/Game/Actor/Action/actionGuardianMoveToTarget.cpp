// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMoveToTarget.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include <bit>

namespace uking::action {

namespace {

struct GuardianTargetCtrlView {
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
BOTW_CHECK_OFFSET(GuardianTargetCtrlView, mTargetPos, 0x15c);
BOTW_CHECK_OFFSET(GuardianTargetCtrlView, mTargetDir, 0x168);
BOTW_CHECK_OFFSET(GuardianTargetCtrlView, mHasTarget, 0x197);
BOTW_CHECK_OFFSET(GuardianTargetCtrlView, mMutex, 0x198);
BOTW_CHECK_OFFSET(GuardianTargetCtrlView, mFlags, 0x1d4);
BOTW_CHECK_OFFSET(GuardianTargetCtrlView, mVelocity, 0x1f0);
BOTW_CHECK_OFFSET(GuardianTargetCtrlView, mMoveActive, 0x248);
BOTW_CHECK_OFFSET(GuardianTargetCtrlView, mMoveSpeed, 0x280);

struct PathNodeStorage {
    be<u32> next{};
    u8 pad[8]{};
};
BOTW_CHECK_SIZE(PathNodeStorage, 0x0c);

struct PathPointList {
    be<s32> mSize{};
    be<s32> mCapacity{};
    gptr<void> mBuffer{};
    gptr<PathNodeStorage> mFreeList{};
    gptr<PathNodeStorage> mHead{};
    PathNodeStorage mNodes[16]{};
};
BOTW_CHECK_OFFSET(PathPointList, mSize, 0x00);
BOTW_CHECK_OFFSET(PathPointList, mBuffer, 0x08);
BOTW_CHECK_OFFSET(PathPointList, mNodes, 0x14);
BOTW_CHECK_SIZE(PathPointList, 0xd4);

void resetGuardianTarget(GuardianTargetCtrlView* ctrl) {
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
    const f32 zero = detail::readGlobal<f32>(0x10069cb0u);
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

} // namespace

bool GuardianMoveToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489350u, 0x1048934cu, 0x10069cfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048926cu, 0x10489270u, 0x10069cecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10069cdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10069cccu>>(type);
}

bool GuardianMoveToTarget::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0226c884u, this, heap);
}

void GuardianMoveToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0226c9f4u, this);
    mTimer = 1.0f;
    mFlags.set(Flag_Changeable);
    auto* ctrl = detail::vcallAt<GuardianTargetCtrlView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (ctrl == nullptr) {
        detail::setFailed(this);
        return;
    }
    botw::abi::call<void>(0x03467dd8u, ctrl);
    resetGuardianTarget(ctrl);
}

void GuardianMoveToTarget::calc_() {
    botw::abi::call<void>(0x0226ca30u, this);
    auto* ctrl = detail::vcallAt<GuardianTargetCtrlView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (ctrl == nullptr) {
        detail::setFailed(this);
        return;
    }
    void* nav = botw::abi::call<void*>(0x0226c9f0u, this);
    if (nav == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(0x030bb668u, ctrl->mMutex);
    const u8 move_state = static_cast<u8>(ctrl->mMoveActive);
    botw::abi::call<void>(0x030bb69cu, ctrl->mMutex);

    if (move_state == 2u) {
        detail::setFinished(this);
        return;
    }
    if (move_state == 3u) {
        detail::setFailed(this);
        return;
    }

    if (!(static_cast<f32>(mTimer) > 0.0f))
        return;
    botw::abi::call<void>(0x0379241cu, &mTimer, -1.0f);
    if (static_cast<f32>(mTimer) > 0.0f)
        return;

    botw::GuestLocal<PathPointList> list;
    list->mSize = 0;
    list->mCapacity = 0;
    list->mBuffer = nullptr;
    const u32 nodes_ea = detail::guestAddrOf(list->mNodes);
    list->mFreeList = detail::globalPtr<PathNodeStorage>(nodes_ea);
    list->mHead = detail::globalPtr<PathNodeStorage>(nodes_ea);
    for (u32 i = 0; i < 15u; ++i) {
        list->mNodes[i].next = nodes_ea + (i + 1u) * 0x0cu;
    }
    list->mNodes[15].next = 0u;
    botw::abi::call<void>(0x0308ea24u, list.ptr(), 16, detail::globalPtr(nodes_ea + 16u * 0x0cu));

    const u32 count = detail::vcallAt<u32>(nav, 0x50, 0x24, list.ptr());
    mTimer = static_cast<f32>(static_cast<s32>(count));

    const s32 n = static_cast<s32>(list->mSize);
    if (n != 0) {
        const u32 begin_ea = detail::guestAddrOf(detail::ptrOf(list->mBuffer));
        const u32 end_ea = begin_ea + static_cast<u32>(n) * 4u;
        botw::GuestLocal<be<u32>> p_begin(begin_ea);
        botw::GuestLocal<be<u32>> p_end(end_ea);
        botw::abi::call<void>(0x02276ea8u, ctrl, p_begin.ptr(), p_end.ptr());
    }
}

void GuardianMoveToTarget::loadParams_() {
    botw::abi::call<void>(0x0226ca64u, this);
    getStaticParam(&mSpeed_s, "Speed");
}

void GuardianMoveToTarget::leave_() {
    botw::abi::call<void>(0x0226ca34u, this);
    auto* ctrl = detail::vcallAt<GuardianTargetCtrlView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (ctrl == nullptr)
        return;
    resetGuardianTarget(ctrl);
}

BOTW_EXPORT(0x022774d4, &GuardianMoveToTarget::enter_);
BOTW_EXPORT(0x02277638, &GuardianMoveToTarget::calc_);
BOTW_EXPORT(0x02277814, &GuardianMoveToTarget::leave_);
BOTW_EXPORT(0x02277938, &GuardianMoveToTarget::loadParams_);
BOTW_EXPORT(0x022774d0, &GuardianMoveToTarget::init_);
BOTW_EXPORT(0x02277c5c, &GuardianMoveToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
