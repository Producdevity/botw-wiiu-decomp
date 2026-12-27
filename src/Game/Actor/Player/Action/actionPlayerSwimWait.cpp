// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSwimWait.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Player/Action/playerActorView.h"

namespace uking::action {

namespace {

f32 swimInvSqrt(f32 x, u32 three_addr, f32 half) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 xd = static_cast<f64>(x);
    const f64 est = 1.0 / std::sqrt(xd);
    const f64 three = static_cast<f64>(detail::readGlobal<f32>(three_addr));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * static_cast<f64>(half));
    const f32 corr = static_cast<f32>(-std::fma(static_cast<f64>(est_sq), xd, -three));
    return static_cast<f32>(static_cast<f64>(corr) * static_cast<f64>(half_est));
}

u32 swimAtan2Int(f32 x, f32 z, f32 zero) {
    if (z == zero && x == zero)
        return 0u;
    if (!(z < zero)) {
        if (!(x < zero)) {
            if (!(z < x))
                return static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, x / z));
            return 0x40000000u - static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, z / x));
        }
        if (!(z < -x))
            return static_cast<u32>(-botw::abi::call<s32>(0x030ab9a0u, -(x / z)));
        return 0xc0000000u + static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, -(z / x)));
    }
    if (!(x < zero)) {
        if (!(-z < x))
            return 0x80000000u - static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, -(x / z)));
        return 0x40000000u + static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, -(z / x)));
    }
    if (!(z > x))
        return 0x80000000u + static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, x / z));
    return 0xc0000000u - static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, z / x));
}

f32 swimFrameDt() {
    void* global_timer = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
    const u32 frame_idx = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    void* dt_slot = detail::fieldPtr(
        global_timer, 0xc0 + (frame_idx < 3u ? static_cast<s32>(frame_idx * 4u) : 0));
    return detail::readField<f32>(detail::readPtr(dt_slot, 0), 0);
}

u32 swimFloatToU32Wrap(f32 val, f32 bias) {
    if (val < bias)
        return static_cast<u32>(detail::floatToS32(val));
    return static_cast<u32>(detail::floatToS32(val - bias)) + 0x80000000u;
}

} // namespace

bool PlayerSwimWait::isFinished() const {
    auto* player = reinterpret_cast<const PlayerActorView*>(detail::ptrOf(mActor));
    return static_cast<f32>(player->mSwimDepth) > 0.05000000074505806f;
}

void PlayerSwimWait::calc_() {
    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (phys == nullptr)
        return;

    botw::abi::call<void>(0x02d52ea0u, detail::ptrOf(mActor));

    const f32 zero = detail::readGlobal<f32>(0x101dad5cu);
    const f32 one = detail::readGlobal<f32>(0x101dad78u);
    const f32 min_step = detail::readGlobal<f32>(0x101dad7cu);
    const f32 dec_rate = detail::readField<f32>(detail::ptrOf(mDecSpeedRate_s), 0);
    botw::GuestLocal<be<f32>> target_zero(zero);
    botw::abi::call<void>(0x0379440cu, detail::fieldPtr(detail::ptrOf(mActor), 0x1ae4),
                          target_zero.ptr(), dec_rate, one, min_step);

    if (detail::readField<u8>(phys, 0x158) == 1u) {
        void* actor = detail::ptrOf(mActor);
        if (detail::readField<f32>(actor, 0x1ac4) > detail::readGlobal<f32>(0x101dad58u)) {
            const u32 min_speed_bits = detail::readGlobal<u32>(0x101dad80u);
            if (detail::readField<f32>(actor, 0x1ae4) < std::bit_cast<f32>(min_speed_bits)) {
                detail::writeField<u32>(actor, 0x1ae4, min_speed_bits);
                detail::writeField<u32>(actor, 0x1ae8, min_speed_bits);
                actor = detail::ptrOf(mActor);
            }

            botw::GuestLocal<std::array<u8, 8>> ang_buf{};
            botw::abi::call<void>(0x02d5a5d8u, actor, ang_buf.ptr());

            actor = detail::ptrOf(mActor);
            f32 vx = detail::readField<f32>(actor, 0x15c4);
            f32 vy = detail::readField<f32>(actor, 0x15d0);
            f32 vz = detail::readField<f32>(actor, 0x15dc);
            const f32 half = detail::readGlobal<f32>(0x101dad60u);
            const f32 len_sq_a = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
            if (len_sq_a > zero) {
                const f32 inv = swimInvSqrt(len_sq_a, 0x101dad64u, half);
                vx *= inv;
                vz *= inv;
            }

            const u32 yaw_a = swimAtan2Int(vx, vz, zero);
            botw::GuestLocal<be<u32>> cur_yaw(yaw_a);
            void* yaw_ctrl_a = detail::fieldPtr(detail::ptrOf(mActor), 0x16a0);
            const f32 dt_a1 = swimFrameDt();
            const f32 rate_a = one - botw::abi::call<f32>(
                                         0x0421067cu, detail::readGlobal<f32>(0x101dad84u), dt_a1);
            const f32 bias = detail::readGlobal<f32>(0x101dad8cu);
            const f32 dt_a2 = swimFrameDt();
            const u32 max_step_a =
                swimFloatToU32Wrap(detail::readGlobal<f32>(0x101dad88u) * dt_a2, bias);
            const f32 dt_a3 = swimFrameDt();
            const u32 min_step_a =
                swimFloatToU32Wrap(detail::readGlobal<f32>(0x101dad90u) * dt_a3, bias);
            botw::abi::call<void>(0x037cd708u, cur_yaw.ptr(), detail::readField<u32>(yaw_ctrl_a, 0),
                                  max_step_a, min_step_a, rate_a);
            botw::abi::call<void>(0x02650b90u, detail::fieldPtr(detail::ptrOf(mActor), 0x15bc), 0u,
                                  static_cast<u32>(*cur_yaw), 0u);

            actor = detail::ptrOf(mActor);
            vx = detail::readField<f32>(actor, 0x15c4);
            vy = detail::readField<f32>(actor, 0x15d0);
            vz = detail::readField<f32>(actor, 0x15dc);
            const f32 len_sq_b = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
            if (len_sq_b > zero) {
                const f32 inv = swimInvSqrt(len_sq_b, 0x101dad64u, half);
                vx *= inv;
                vz *= inv;
            }

            const u32 yaw_b = swimAtan2Int(vx, vz, zero);
            void* yaw_ctrl_b = detail::fieldPtr(detail::ptrOf(mActor), 0x1694);
            const f32 dt_b1 = swimFrameDt();
            const f32 rate_b = one - botw::abi::call<f32>(0x0421067cu, half, dt_b1);
            const f32 dt_b2 = swimFrameDt();
            const u32 max_step_b =
                swimFloatToU32Wrap(detail::readGlobal<f32>(0x101dad94u) * dt_b2, bias);
            const f32 dt_b3 = swimFrameDt();
            const u32 min_step_b =
                swimFloatToU32Wrap(detail::readGlobal<f32>(0x101dad98u) * dt_b3, bias);
            botw::abi::call<void>(0x037cd708u, yaw_ctrl_b, yaw_b, max_step_b, min_step_b, rate_b);
        }
    }

    void* actor = detail::ptrOf(mActor);
    std::array<std::array<f32, 4>, 3> base_mtx{};
    for (size_t r = 0; r < 3; ++r) {
        const s32 row_off = 0x1598 + static_cast<s32>(r) * 0x0c;
        base_mtx[r][0] = detail::readField<f32>(actor, row_off + 0x00);
        base_mtx[r][1] = detail::readField<f32>(actor, row_off + 0x04);
        base_mtx[r][2] = detail::readField<f32>(actor, row_off + 0x08);
        base_mtx[r][3] = detail::readGlobal<f32>(0x10549dd0u + static_cast<u32>(r * 4));
    }

    std::array<std::array<f32, 3>, 3> rot_mtx{};
    for (size_t r = 0; r < 3; ++r) {
        const s32 row_off = 0x15bc + static_cast<s32>(r) * 0x0c;
        rot_mtx[r][0] = detail::readField<f32>(actor, row_off + 0x00);
        rot_mtx[r][1] = detail::readField<f32>(actor, row_off + 0x04);
        rot_mtx[r][2] = detail::readField<f32>(actor, row_off + 0x08);
    }

    botw::GuestLocal<std::array<be<f32>, 12>> out_mtx{};
    for (size_t r = 0; r < 3; ++r) {
        for (size_t c = 0; c < 4; ++c) {
            const f32 p0 = rot_mtx[r][0] * base_mtx[0][c];
            const f32 p1 = std::fmaf(rot_mtx[r][1], base_mtx[1][c], p0);
            const f32 p2 = std::fmaf(rot_mtx[r][2], base_mtx[2][c], p1);
            detail::writeField<f32>(out_mtx.ptr(), static_cast<s32>((r * 4 + c) * 4), p2);
        }
    }

    botw::abi::call<void>(0x03c6fe5cu, out_mtx.ptr(), detail::fieldPtr(actor, 0x1568));
    botw::abi::call<void>(0x02d90a54u, detail::ptrOf(mActor), 0u,
                          detail::readField<f32>(detail::ptrOf(mEnergyWait_s), 0));
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

void PlayerSwimWait::loadParams_() {
    getStaticParam(&mEnergyWait_s, "EnergyWait");
    getStaticParam(&mDecSpeedRate_s, "DecSpeedRate");
}

bool PlayerSwimWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049007cu, 0x10491118u, 0x101dad48u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dad38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dad28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dad18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dad08u>>(type);
}

bool PlayerSwimWait::isChangeable() const { return true; }

void PlayerSwimWait::leave_() {}

BOTW_EXPORT(0x02ce59b0, &PlayerSwimWait::isFinished);
BOTW_EXPORT(0x02ce5ce0, &PlayerSwimWait::calc_);
BOTW_EXPORT(0x02ce6798, &PlayerSwimWait::loadParams_);

BOTW_EXPORT(0x02ce6ac4, &PlayerSwimWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce6c04, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02ce6c58, &PlayerSwimWait::isChangeable);
BOTW_EXPORT(0x02ce6c60, &PlayerSwimWait::leave_);

BOTW_EXPORT(0x02ce5940, &constructActionWithPad<PlayerSwimWait, 0x101dadc0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
