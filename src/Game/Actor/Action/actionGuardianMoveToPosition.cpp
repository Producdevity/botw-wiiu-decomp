// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMoveToPosition.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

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

struct GuardianWaypointNode {
    union {
        gptr<GuardianWaypointNode> next;
        sead::Vector3f pos;
    };
};
BOTW_CHECK_SIZE(GuardianWaypointNode, 0x0c);

struct GuardianWaypointsStorage {
    sead::PtrArrayImpl array{};
    gptr<GuardianWaypointNode> free_list{};
    gptr<GuardianWaypointNode> pool_head{};
    std::array<GuardianWaypointNode, 16> nodes{};
    std::array<gptr<sead::Vector3f>, 16> ptrs{};
};
BOTW_CHECK_SIZE(GuardianWaypointsStorage, 0x114);

struct GuardianNavQueryStorage {
    u8 raw[0x0c]{};
};
BOTW_CHECK_SIZE(GuardianNavQueryStorage, 0x0c);

struct GuardianPtrIterPair {
    gptr<gptr<sead::Vector3f>> begin{};
    gptr<gptr<sead::Vector3f>> end{};
};
BOTW_CHECK_SIZE(GuardianPtrIterPair, 0x08);

f32 invSqrtApprox(f32 x) {
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estimate_squared = static_cast<f32>(estimate * estimate);
    const f32 half_estimate = static_cast<f32>(estimate * detail::readGlobal<f32>(0x10069ae4u));
    return -std::fmaf(estimate_squared, x, -detail::readGlobal<f32>(0x10069ae8u)) * half_estimate;
}

s32 toSignedIntTrunc(f32 val) {
    if (std::isnan(val) || val <= -2147483648.0f)
        return static_cast<s32>(0x80000000u);
    if (val >= 2147483648.0f)
        return 0x7fffffff;
    return static_cast<s32>(val);
}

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

void GuardianMoveToPosition::calc_() {
    botw::abi::call<void>(0x0226ca30u, this);
    auto* ctrl = detail::vcallAt<GuardianMoveCtrlView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    const u32 valid = botw::abi::call<u32>(0x0226c9f0u, this);
    if (ctrl == nullptr || valid == 0u) {
        setFailed();
        return;
    }

    botw::abi::call<void>(0x030bb668u, ctrl->mMutex);
    const u8 move_active = ctrl->mMoveActive;
    botw::abi::call<void>(0x030bb69cu, ctrl->mMutex);
    if (move_active == 2u) {
        setFinished();
        return;
    }

    const sead::Vector3f* target_pos = detail::ptrOf(mDynTargetPos_d);
    const f32 tx = static_cast<f32>(target_pos->x);
    const f32 ty = static_cast<f32>(target_pos->y);
    const f32 tz = static_cast<f32>(target_pos->z);

    const void* actor = detail::ptrOf(mActor);
    const f32 ax = detail::readField<f32>(actor, 0x204);
    const f32 ay = detail::readField<f32>(actor, 0x214);
    const f32 az = detail::readField<f32>(actor, 0x224);

    const f32 dx = tx - ax;
    const f32 dy = ty - ay;
    const f32 dz = tz - az;
    const f32 sq_dist = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    const f32 zero_f = detail::readGlobal<f32>(0x10069ae0u);
    const f32 dist = sq_dist > zero_f ? sq_dist * invSqrtApprox(sq_dist) : sq_dist;
    const f32 finish_dist = detail::readGlobal<f32>(0x10463078u);
    if (dist < finish_dist) {
        setFinished();
        return;
    }

    if (!(static_cast<f32>(mElapsedTime) > zero_f))
        return;

    botw::abi::call<void>(0x0379241cu, &mElapsedTime, detail::readGlobal<f32>(0x10069b48u));
    if (static_cast<f32>(mElapsedTime) > zero_f)
        return;

    botw::GuestLocal<GuardianWaypointsStorage> waypoints;
    waypoints->array.mPtrNum = 0;
    waypoints->array.mPtrNumMax = 0;
    waypoints->array.mPtrs = nullptr;
    waypoints->free_list = &waypoints->nodes[0];
    for (u32 i = 0; i < 15u; ++i)
        waypoints->nodes[i].next = &waypoints->nodes[i + 1u];
    waypoints->nodes[15].next = nullptr;
    waypoints->pool_head = &waypoints->nodes[0];
    botw::abi::call<void>(0x0308ea24u, &waypoints->array, 16, waypoints->ptrs.data());

    const f32 ratio = dist / (finish_dist + finish_dist);
    s32 count = toSignedIntTrunc(ratio);
    if (static_cast<f32>(count) != ratio && !(ratio < zero_f))
        count = static_cast<s32>(static_cast<u32>(count) + 1u);
    if (count > 4)
        count = 4;

    if (count > 0) {
        const f32 denom = static_cast<f32>(count) + detail::readGlobal<f32>(0x10069b4cu);
        const f32 search_radius = detail::readGlobal<f32>(0x10069b58u);
        const f32 three_f = detail::readGlobal<f32>(0x10069ae8u);
        for (s32 i = 0; i < count; ++i) {
            const f32 t = (static_cast<f32>(i) + three_f) / denom;
            botw::GuestLocal<sead::Vector3f> query_pos;
            query_pos->x = std::fmaf(dx, t, ax);
            query_pos->y = std::fmaf(dy, t, ay);
            query_pos->z = std::fmaf(dz, t, az);

            botw::GuestLocal<GuardianNavQueryStorage> nav_query;
            botw::GuestLocal<sead::Vector3f> out_pos;
            botw::abi::call<void>(0x034677b0u, ctrl, nav_query.ptr(), out_pos.ptr(),
                                  query_pos.ptr(), search_radius);
            const u32 found = botw::abi::call<u32>(0x03473414u, nav_query.ptr());
            botw::abi::call<void>(0x0347339cu, nav_query.ptr(), 2u);

            if (found != 0u && static_cast<s32>(waypoints->array.mPtrNum) <
                                   static_cast<s32>(waypoints->array.mPtrNumMax)) {
                GuardianWaypointNode* node = waypoints->free_list;
                if (node != nullptr) {
                    waypoints->free_list = node->next;
                    std::memcpy(&node->pos, out_pos.ptr(), sizeof(sead::Vector3f));
                }
                if (static_cast<s32>(waypoints->array.mPtrNum) <
                    static_cast<s32>(waypoints->array.mPtrNumMax)) {
                    const s32 idx = static_cast<s32>(waypoints->array.mPtrNum);
                    waypoints->ptrs[static_cast<u32>(idx)] = node ? &node->pos : nullptr;
                    waypoints->array.mPtrNum = idx + 1;
                }
            }
        }
    }

    mElapsedTime = detail::readGlobal<f32>(0x10069b5cu);
    const s32 num_ptrs = static_cast<s32>(waypoints->array.mPtrNum);
    if (num_ptrs != 0) {
        botw::GuestLocal<GuardianPtrIterPair> iters;
        iters->begin = waypoints->ptrs.data();
        iters->end = waypoints->ptrs.data() + num_ptrs;
        botw::abi::call<void>(0x02276ea8u, ctrl, &iters->begin, &iters->end);
    }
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
BOTW_EXPORT(0x022760b4, &GuardianMoveToPosition::calc_);
BOTW_EXPORT(0x0227653c, &GuardianMoveToPosition::leave_);
BOTW_EXPORT(0x02276660, &GuardianMoveToPosition::loadParams_);

BOTW_EXPORT(0x02276dac, &GuardianMoveToPosition::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
