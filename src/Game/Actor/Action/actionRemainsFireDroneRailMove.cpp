// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsFireDroneRailMove.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

inline f32 droneRailInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    return static_cast<f32>(-std::fma(static_cast<f64>(static_cast<f32>(est * est)),
                                      static_cast<f64>(x), -static_cast<f64>(three))) *
           (static_cast<f32>(est) * half);
}

inline void normalizeDroneVec3(std::array<be<f32>, 3>& vec, f32 half, f32 three) {
    const f32 x = static_cast<f32>(vec[0]);
    const f32 y = static_cast<f32>(vec[1]);
    const f32 z = static_cast<f32>(vec[2]);
    const f32 len_sq = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (len_sq > 0.0f) {
        const f32 inv = droneRailInvSqrt(len_sq, half, three);
        vec[0] = x * inv;
        vec[1] = y * inv;
        vec[2] = z * inv;
    }
}

inline f32 dotDroneVec3(const std::array<be<f32>, 3>& lhs, const std::array<be<f32>, 3>& rhs) {
    const f32 xy = static_cast<f32>(lhs[0]) * static_cast<f32>(rhs[0]) +
                   static_cast<f32>(lhs[1]) * static_cast<f32>(rhs[1]);
    return std::fmaf(static_cast<f32>(lhs[2]), static_cast<f32>(rhs[2]), xy);
}

inline void scaleDroneVec3(std::array<be<f32>, 3>& dst, const std::array<be<f32>, 3>& axis,
                           f32 scale) {
    dst[0] = static_cast<f32>(axis[0]) * scale;
    dst[1] = static_cast<f32>(axis[1]) * scale;
    dst[2] = static_cast<f32>(axis[2]) * scale;
}

inline void sumDroneAxes(std::array<be<f32>, 3>& out,
                         const std::array<std::array<be<f32>, 3>, 3>& terms) {
    const f32 x01 = static_cast<f32>(terms[0][0]) + static_cast<f32>(terms[1][0]);
    const f32 y01 = static_cast<f32>(terms[0][1]) + static_cast<f32>(terms[1][1]);
    const f32 z01 = static_cast<f32>(terms[0][2]) + static_cast<f32>(terms[1][2]);
    out[0] = x01 + static_cast<f32>(terms[2][0]);
    out[1] = y01 + static_cast<f32>(terms[2][1]);
    out[2] = z01 + static_cast<f32>(terms[2][2]);
}

inline void copyVec3Bits(void* dst, const void* src) { std::memcpy(dst, src, 12); }

} // namespace

void RemainsFireDroneRailMove::loadParams_() {
    getStaticParam(&mNearDistance_s, "NearDistance");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mTargetSpeed_a, "TargetSpeed");
}

bool RemainsFireDroneRailMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a24cu, 0x1048a248u, 0x10092f54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10092f44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10092f34u>>(type);
}

void RemainsFireDroneRailMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mActor), 0x1fc);
    detail::writeField<f32>(this, 0x1c, fval_1);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mActor), 0x20c);
    detail::writeField<f32>(this, 0x20, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::ptrOf(mActor), 0x21c);
    mFlags.set(Flag_Changeable);
    detail::writeField<f32>(this, 0x24, fval_4);
}

void RemainsFireDroneRailMove::calc_() {
    constexpr f32 kHalf = 0.5f;
    constexpr f32 kThree = 3.0f;
    constexpr f32 kEps = std::bit_cast<f32>(0x34000000u);
    constexpr f32 kSlowSpeedThreshold = std::bit_cast<f32>(0x3e4ccccdu);

    void* actor = detail::ptrOf(mActor);
    void* body = detail::readPtr(actor, 0xf4);
    if (body == nullptr) {
        setFailed();
        return;
    }

    botw::GuestLocal<std::array<be<f32>, 3>> actor_pos;
    std::memcpy(&(*actor_pos)[0], detail::fieldPtr(actor, 0x204), 4);
    std::memcpy(&(*actor_pos)[1], detail::fieldPtr(actor, 0x214), 4);
    std::memcpy(&(*actor_pos)[2], detail::fieldPtr(actor, 0x224), 4);

    void* target_pos = detail::ptrOf(mTargetPos_d);
    const f32 dist = botw::abi::call<f32>(0x03c6fd44u, target_pos, actor_pos.ptr());
    const f32 near_dist = detail::readField<f32>(detail::ptrOf(mNearDistance_s), 0x0);
    if (dist < near_dist)
        setFinished();

    botw::GuestLocal<std::array<be<f32>, 3>> axis_y;
    (*axis_y)[0] = 0.0f;
    (*axis_y)[1] = 1.0f;
    (*axis_y)[2] = 0.0f;

    botw::GuestLocal<std::array<be<f32>, 3>> forward;
    (*forward)[0] = detail::readField<f32>(target_pos, 0x0) - static_cast<f32>((*actor_pos)[0]);
    (*forward)[1] = detail::readField<f32>(target_pos, 0x4) - static_cast<f32>((*actor_pos)[1]);
    (*forward)[2] = detail::readField<f32>(target_pos, 0x8) - static_cast<f32>((*actor_pos)[2]);
    normalizeDroneVec3(*forward, kHalf, kThree);

    botw::GuestLocal<std::array<be<f32>, 3>> right;
    botw::abi::call<void>(0x03c6fc8cu, axis_y.ptr(), forward.ptr(), right.ptr());
    normalizeDroneVec3(*right, kHalf, kThree);
    botw::abi::call<void>(0x03c6fc8cu, right.ptr(), axis_y.ptr(), forward.ptr());

    botw::GuestLocal<std::array<be<f32>, 12>> mtx;
    std::memcpy(mtx.ptr(), detail::globalPtr(0x10549864u), 48);
    std::memcpy(&(*mtx)[3], detail::fieldPtr(target_pos, 0x0), 4);
    std::memcpy(&(*mtx)[7], detail::fieldPtr(target_pos, 0x4), 4);
    std::memcpy(&(*mtx)[11], detail::fieldPtr(target_pos, 0x8), 4);

    botw::GuestLocal<std::array<be<f32>, 3>> cur_lin;
    botw::GuestLocal<std::array<be<f32>, 3>> cur_ang;
    botw::GuestLocal<std::array<be<f32>, 3>> ref_lin;
    botw::GuestLocal<std::array<be<f32>, 3>> ref_ang;
    botw::abi::call<void>(0x03488aecu, body, cur_lin.ptr());
    botw::abi::call<void>(0x03488b8cu, body, cur_ang.ptr());
    botw::abi::call<void>(0x0348b00cu, body, ref_lin.ptr(), ref_ang.ptr(), mtx.ptr());

    std::array<be<f32>, 3> lin_gain{};
    std::array<be<f32>, 3> lin_max{};
    std::array<be<f32>, 3> lin_min{};
    copyVec3Bits(lin_gain.data(), detail::globalPtr(0x104bccb0u));
    copyVec3Bits(lin_max.data(), detail::globalPtr(0x104bccc8u));
    copyVec3Bits(lin_min.data(), detail::globalPtr(0x104bccd4u));

    const f32 target_speed = detail::readField<f32>(detail::ptrOf(mTargetSpeed_a), 0x0);
    if (target_speed < kSlowSpeedThreshold && target_speed < detail::readField<f32>(this, 0x28)) {
        const f32 scale = detail::readGlobal<f32>(0x10463120u);
        copyVec3Bits(lin_gain.data(), detail::globalPtr(0x104bcce0u));
        copyVec3Bits(lin_max.data(), detail::globalPtr(0x104bccecu));
        copyVec3Bits(lin_min.data(), detail::globalPtr(0x104bccf8u));
        (*ref_lin)[2] = static_cast<f32>((*ref_lin)[2]) * scale;
        (*ref_lin)[0] = static_cast<f32>((*ref_lin)[0]) * scale;
    }

    const void* move_state = detail::vcallAt<const void*>(detail::ptrOf(mActor), 0xe8, 0x2bc);
    if (move_state != nullptr && detail::readField<s32>(move_state, 0x0) <= 0) {
        (*ref_lin)[0] = 0.0f;
        (*ref_lin)[2] = 0.0f;
    }
    detail::writeField<f32>(this, 0x28, target_speed);

    const std::array<const std::array<be<f32>, 3>*, 3> lin_axes = {right.ptr(), axis_y.ptr(),
                                                                   forward.ptr()};
    std::array<std::array<be<f32>, 3>, 3> lin_terms{};
    for (std::size_t idx = 0; idx < 3; ++idx) {
        const f32 ref_proj = dotDroneVec3(*lin_axes[idx], *ref_lin);
        const f32 cur_proj = dotDroneVec3(*lin_axes[idx], *cur_lin);
        f32 clamped = std::fmaf(cur_proj - ref_proj, static_cast<f32>(lin_gain[idx]), ref_proj);
        const f32 min_val = static_cast<f32>(lin_min[idx]);
        const f32 max_val = static_cast<f32>(lin_max[idx]);
        if (clamped < min_val)
            clamped = min_val;
        else if (clamped > max_val)
            clamped = max_val;
        scaleDroneVec3(lin_terms[idx], *lin_axes[idx], clamped);
    }

    botw::GuestLocal<std::array<be<f32>, 3>> target_lin;
    sumDroneAxes(*target_lin, lin_terms);
    botw::abi::call<void>(0x03489708u, body, target_lin.ptr(), kEps);

    std::array<be<f32>, 3> up_target{};
    up_target[0] = static_cast<f32>((*target_lin)[0]) - static_cast<f32>((*cur_lin)[0]);
    up_target[1] = detail::readGlobal<f32>(0x10463124u);
    up_target[2] = static_cast<f32>((*target_lin)[2]) - static_cast<f32>((*cur_lin)[2]);
    normalizeDroneVec3(up_target, kHalf, kThree);

    const f32 blend = detail::readGlobal<f32>(0x10463128u);
    std::array<be<f32>, 3> smoothed_up{};
    smoothed_up[0] = std::fmaf(static_cast<f32>(up_target[0]) - detail::readField<f32>(this, 0x1c),
                               blend, detail::readField<f32>(this, 0x1c));
    smoothed_up[1] = std::fmaf(static_cast<f32>(up_target[1]) - detail::readField<f32>(this, 0x20),
                               blend, detail::readField<f32>(this, 0x20));
    smoothed_up[2] = std::fmaf(static_cast<f32>(up_target[2]) - detail::readField<f32>(this, 0x24),
                               blend, detail::readField<f32>(this, 0x24));
    normalizeDroneVec3(smoothed_up, kHalf, kThree);
    std::memcpy(detail::fieldPtr(this, 0x1c), smoothed_up.data(), 12);
    copyVec3Bits(axis_y.ptr(), smoothed_up.data());

    copyVec3Bits(forward.ptr(), detail::globalPtr(0x10549df4u));
    botw::abi::call<void>(0x03c6fc8cu, axis_y.ptr(), forward.ptr(), right.ptr());
    normalizeDroneVec3(*right, kHalf, kThree);
    botw::abi::call<void>(0x03c6fc8cu, right.ptr(), axis_y.ptr(), forward.ptr());

    std::memcpy(&(*mtx)[0], &(*right)[0], 4);
    std::memcpy(&(*mtx)[1], &(*axis_y)[0], 4);
    std::memcpy(&(*mtx)[2], &(*forward)[0], 4);
    std::memcpy(&(*mtx)[4], &(*right)[1], 4);
    std::memcpy(&(*mtx)[5], &(*axis_y)[1], 4);
    std::memcpy(&(*mtx)[6], &(*forward)[1], 4);
    std::memcpy(&(*mtx)[8], &(*right)[2], 4);
    std::memcpy(&(*mtx)[9], &(*axis_y)[2], 4);
    std::memcpy(&(*mtx)[10], &(*forward)[2], 4);

    botw::abi::call<void>(0x0348b00cu, body, ref_lin.ptr(), ref_ang.ptr(), mtx.ptr());

    std::array<be<f32>, 3> ang_gain{};
    copyVec3Bits(ang_gain.data(), detail::globalPtr(0x104bccbcu));

    const std::array<const std::array<be<f32>, 3>*, 3> ang_axes = {right.ptr(), axis_y.ptr(),
                                                                   forward.ptr()};
    std::array<std::array<be<f32>, 3>, 3> ang_terms{};
    for (std::size_t idx = 0; idx < 3; ++idx) {
        const f32 ref_proj = dotDroneVec3(*ang_axes[idx], *ref_ang);
        const f32 cur_proj = dotDroneVec3(*ang_axes[idx], *cur_ang);
        const f32 blended =
            std::fmaf(cur_proj - ref_proj, static_cast<f32>(ang_gain[idx]), ref_proj);
        scaleDroneVec3(ang_terms[idx], *ang_axes[idx], blended);
    }

    botw::GuestLocal<std::array<be<f32>, 3>> target_ang;
    sumDroneAxes(*target_ang, ang_terms);
    botw::abi::call<void>(0x03489868u, body, target_ang.ptr(), kEps);
}

BOTW_EXPORT(0x02377900, &RemainsFireDroneRailMove::enter_);
BOTW_EXPORT(0x0237792c, &RemainsFireDroneRailMove::calc_);
BOTW_EXPORT(0x023778a4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023785e4, &RemainsFireDroneRailMove::loadParams_);
BOTW_EXPORT(0x02378afc, &RemainsFireDroneRailMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
