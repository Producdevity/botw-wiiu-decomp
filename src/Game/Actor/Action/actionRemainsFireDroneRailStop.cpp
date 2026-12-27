// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsFireDroneRailStop.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

constexpr u32 kOSGetCoreIdAddr = 0x04005070u;
constexpr u32 kCoreIndexTableAddr = 0x1054aba0u;
constexpr u32 kDroneMgrGlobalAddr = 0x1047c258u;
constexpr u32 kDroneEzVecAddr = 0x10549df4u;
constexpr u32 kDroneIdentMtxSrcAddr = 0x10549864u;
constexpr u32 kDroneBlendWeightsAAddr = 0x104bcd24u;
constexpr u32 kDroneBlendWeightsBAddr = 0x104bcd30u;
constexpr u32 kDroneMaxBoundsAddr = 0x104bcd3cu;
constexpr u32 kDroneMinBoundsAddr = 0x104bcd48u;
constexpr u32 kDroneTargetYAddr = 0x10463130u;
constexpr u32 kDroneLerpRateAddr = 0x10463134u;

inline f32 droneInvSqrt(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 xd = static_cast<f64>(x);
    const f64 est = 1.0 / std::sqrt(xd);
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * 0.5);
    const f32 corr = static_cast<f32>(-std::fma(static_cast<f64>(est_sq), xd, -3.0));
    return static_cast<f32>(static_cast<f64>(corr) * static_cast<f64>(half_est));
}

inline void droneNormalizeVec3(std::array<be<f32>, 3>& vec) {
    const f32 x = static_cast<f32>(vec[0]);
    const f32 y = static_cast<f32>(vec[1]);
    const f32 z = static_cast<f32>(vec[2]);
    const f32 sq_len = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (sq_len > 0.0f) {
        const f32 inv = droneInvSqrt(sq_len);
        vec[0] = x * inv;
        vec[1] = y * inv;
        vec[2] = z * inv;
    }
}

inline f32 droneDot3(const std::array<be<f32>, 3>& a, const std::array<be<f32>, 3>& b) {
    const f32 p0 = static_cast<f32>(static_cast<f64>(static_cast<f32>(a[0])) *
                                    static_cast<f64>(static_cast<f32>(b[0])));
    const f32 p1 = static_cast<f32>(static_cast<f64>(static_cast<f32>(a[1])) *
                                    static_cast<f64>(static_cast<f32>(b[1])));
    const f32 xy = static_cast<f32>(static_cast<f64>(p0) + static_cast<f64>(p1));
    return static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(a[2])),
                                     static_cast<f64>(static_cast<f32>(b[2])),
                                     static_cast<f64>(xy)));
}

inline f32 droneBlendAndClamp(f32 dot_u, f32 dot_w, f32 weight, f32 min_bound, f32 max_bound) {
    const f32 diff = static_cast<f32>(static_cast<f64>(dot_w) - static_cast<f64>(dot_u));
    const f32 blended = static_cast<f32>(
        std::fma(static_cast<f64>(diff), static_cast<f64>(weight), static_cast<f64>(dot_u)));
    if (blended < min_bound)
        return min_bound;
    if (blended > max_bound)
        return max_bound;
    return blended;
}

inline void droneCopyVec3RawFromGlobal(std::array<be<f32>, 3>& dst, u32 guest_addr) {
    const u32 w0 = detail::readGlobal<u32>(guest_addr);
    const u32 w1 = detail::readGlobal<u32>(guest_addr + 4u);
    const u32 w2 = detail::readGlobal<u32>(guest_addr + 8u);
    be<u32> b0(w0);
    be<u32> b1(w1);
    be<u32> b2(w2);
    std::memcpy(&dst[0], &b0, sizeof(u32));
    std::memcpy(&dst[1], &b1, sizeof(u32));
    std::memcpy(&dst[2], &b2, sizeof(u32));
}

inline void droneCopyVec3Raw(std::array<be<f32>, 3>& dst, const void* src, s32 offset) {
    const u32 w0 = detail::readField<u32>(src, offset);
    const u32 w1 = detail::readField<u32>(src, offset + 4);
    const u32 w2 = detail::readField<u32>(src, offset + 8);
    be<u32> b0(w0);
    be<u32> b1(w1);
    be<u32> b2(w2);
    std::memcpy(&dst[0], &b0, sizeof(u32));
    std::memcpy(&dst[1], &b1, sizeof(u32));
    std::memcpy(&dst[2], &b2, sizeof(u32));
}

inline u32 droneBitsOf(const be<f32>& val) {
    be<u32> bits{};
    std::memcpy(&bits, &val, sizeof(u32));
    return static_cast<u32>(bits);
}

} // namespace

void RemainsFireDroneRailStop::loadParams_() {
    getDynamicParam(&mDynStopTime_d, "DynStopTime");
    getDynamicParam(&mDynStopPos_d, "DynStopPos");
}

bool RemainsFireDroneRailStop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a254u, 0x1048a250u, 0x100930e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100930d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100930c8u>>(type);
}

void RemainsFireDroneRailStop::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mActor), 0x1fc);
    detail::writeField<f32>(this, 0x1c, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mActor), 0x20c);
    detail::writeField<f32>(this, 0x20, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::ptrOf(mActor), 0x21c);
    detail::writeField<f32>(this, 0x18, 0.0f);
    detail::writeField<f32>(this, 0x24, fval_4);
    mFlags.set(Flag_Changeable);
}

void RemainsFireDroneRailStop::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* controller = detail::readPtr(actor, 0xf4);
    if (controller == nullptr) {
        detail::setFailed(this);
        return;
    }

    void* mgr = detail::readGlobalPtr(kDroneMgrGlobalAddr);
    const u32 core_id = botw::abi::call<u32>(kOSGetCoreIdAddr);
    const u32 slot_idx = detail::readGlobal<u32>(kCoreIndexTableAddr + core_id * 4u);
    const s32 entry_off = static_cast<s32>(0xc0u + (slot_idx < 3u ? slot_idx * 4u : 0u));
    void* threshold_ptr = detail::readPtr(mgr, entry_off);
    const f32 stop_time = static_cast<f32>(*detail::ptrOf(mDynStopTime_d));
    const f32 threshold = detail::readField<f32>(threshold_ptr, 0);
    if (botw::abi::call<u32>(0x02034490u, detail::fieldPtr(this, 0x18), stop_time, threshold) !=
        0u) {
        detail::setFinished(this);
    }

    botw::GuestLocal<std::array<be<f32>, 3>> axis_y{};
    (*axis_y.ptr())[0] = 0.0f;
    (*axis_y.ptr())[1] = 1.0f;
    (*axis_y.ptr())[2] = 0.0f;

    botw::GuestLocal<std::array<be<f32>, 3>> axis_x{};
    botw::abi::call<void>(0x03c6fc8cu, axis_y.ptr(), botw::global_ptr_at<u8, kDroneEzVecAddr>(),
                          axis_x.ptr());
    droneNormalizeVec3(*axis_x.ptr());

    botw::GuestLocal<std::array<be<f32>, 3>> axis_z{};
    botw::abi::call<void>(0x03c6fc8cu, axis_x.ptr(), axis_y.ptr(), axis_z.ptr());

    botw::GuestLocal<std::array<be<u32>, 12>> mtx{};
    for (u32 i = 0; i < 12u; ++i) {
        (*mtx.ptr())[i] = detail::readGlobal<u32>(kDroneIdentMtxSrcAddr + i * 4u);
    }
    void* stop_pos = detail::ptrOf(mDynStopPos_d);
    (*mtx.ptr())[3] = detail::readField<u32>(stop_pos, 0);
    (*mtx.ptr())[7] = detail::readField<u32>(stop_pos, 4);
    (*mtx.ptr())[11] = detail::readField<u32>(stop_pos, 8);

    botw::GuestLocal<std::array<be<f32>, 3>> ref_vec{};
    botw::abi::call<void>(0x03488aecu, controller, ref_vec.ptr());
    botw::GuestLocal<std::array<be<f32>, 3>> bound_max{};
    botw::abi::call<void>(0x03488b8cu, controller, bound_max.ptr());
    botw::GuestLocal<std::array<be<f32>, 3>> cur_vec{};
    botw::GuestLocal<std::array<be<f32>, 3>> bound_min{};
    botw::abi::call<void>(0x0348b00cu, controller, cur_vec.ptr(), bound_min.ptr(), mtx.ptr());

    void* flag_obj = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x2bc);
    const bool zero_xz = (flag_obj != nullptr && detail::readField<s32>(flag_obj, 0) <= 0);
    if (zero_xz) {
        (*cur_vec.ptr())[0] = 0.0f;
        (*cur_vec.ptr())[2] = 0.0f;
    }

    const std::array<const std::array<be<f32>, 3>*, 3> basis_a{axis_x.ptr(), axis_y.ptr(),
                                                               axis_z.ptr()};
    std::array<std::array<f32, 3>, 3> parts_a{};
    for (u32 i = 0; i < 3u; ++i) {
        const f32 dot_u = droneDot3(*basis_a[i], *cur_vec.ptr());
        const f32 dot_w = droneDot3(*basis_a[i], *ref_vec.ptr());
        const f32 weight = detail::readGlobal<f32>(kDroneBlendWeightsAAddr + i * 4u);
        const f32 min_b = detail::readGlobal<f32>(kDroneMinBoundsAddr + i * 4u);
        const f32 max_b = detail::readGlobal<f32>(kDroneMaxBoundsAddr + i * 4u);
        const f32 clamped = droneBlendAndClamp(dot_u, dot_w, weight, min_b, max_b);
        parts_a[i][0] = static_cast<f32>((*basis_a[i])[0]) * clamped;
        parts_a[i][1] = static_cast<f32>((*basis_a[i])[1]) * clamped;
        parts_a[i][2] = static_cast<f32>((*basis_a[i])[2]) * clamped;
    }

    constexpr f32 kEps = std::numeric_limits<f32>::epsilon();
    botw::GuestLocal<std::array<be<f32>, 3>> sum_a{};
    for (u32 c = 0; c < 3u; ++c) {
        (*sum_a.ptr())[c] = (parts_a[0][c] + parts_a[1][c]) + parts_a[2][c];
    }
    botw::abi::call<void>(0x03489708u, controller, sum_a.ptr(), kEps);

    botw::GuestLocal<std::array<be<f32>, 3>> steer_dir{};
    (*steer_dir.ptr())[0] =
        static_cast<f32>((*sum_a.ptr())[0]) - static_cast<f32>((*ref_vec.ptr())[0]);
    (*steer_dir.ptr())[1] = detail::readGlobal<f32>(kDroneTargetYAddr);
    (*steer_dir.ptr())[2] =
        static_cast<f32>((*sum_a.ptr())[2]) - static_cast<f32>((*ref_vec.ptr())[2]);
    droneNormalizeVec3(*steer_dir.ptr());

    const f32 lerp_rate = detail::readGlobal<f32>(kDroneLerpRateAddr);
    const f32 cur_x = detail::readField<f32>(this, 0x1c);
    const f32 cur_y = detail::readField<f32>(this, 0x20);
    const f32 cur_z = detail::readField<f32>(this, 0x24);
    std::array<be<f32>, 3> smoothed{};
    smoothed[0] = std::fmaf(static_cast<f32>((*steer_dir.ptr())[0]) - cur_x, lerp_rate, cur_x);
    smoothed[1] = std::fmaf(static_cast<f32>((*steer_dir.ptr())[1]) - cur_y, lerp_rate, cur_y);
    smoothed[2] = std::fmaf(static_cast<f32>((*steer_dir.ptr())[2]) - cur_z, lerp_rate, cur_z);
    detail::writeField<f32>(this, 0x1c, static_cast<f32>(smoothed[0]));
    detail::writeField<f32>(this, 0x20, static_cast<f32>(smoothed[1]));
    detail::writeField<f32>(this, 0x24, static_cast<f32>(smoothed[2]));
    const f32 sm_sq =
        std::fmaf(static_cast<f32>(smoothed[2]), static_cast<f32>(smoothed[2]),
                  std::fmaf(static_cast<f32>(smoothed[0]), static_cast<f32>(smoothed[0]),
                            static_cast<f32>(smoothed[1]) * static_cast<f32>(smoothed[1])));
    if (sm_sq > 0.0f) {
        const f32 inv = droneInvSqrt(sm_sq);
        smoothed[0] = static_cast<f32>(smoothed[0]) * inv;
        smoothed[1] = static_cast<f32>(smoothed[1]) * inv;
        smoothed[2] = static_cast<f32>(smoothed[2]) * inv;
        detail::writeField<f32>(this, 0x1c, static_cast<f32>(smoothed[0]));
        detail::writeField<f32>(this, 0x20, static_cast<f32>(smoothed[1]));
        detail::writeField<f32>(this, 0x24, static_cast<f32>(smoothed[2]));
    }

    droneCopyVec3Raw(*axis_y.ptr(), this, 0x1c);
    droneCopyVec3RawFromGlobal(*axis_z.ptr(), kDroneEzVecAddr);
    botw::abi::call<void>(0x03c6fc8cu, axis_y.ptr(), axis_z.ptr(), axis_x.ptr());
    droneNormalizeVec3(*axis_x.ptr());
    botw::abi::call<void>(0x03c6fc8cu, axis_x.ptr(), axis_y.ptr(), axis_z.ptr());

    (*mtx.ptr())[0] = droneBitsOf((*axis_x.ptr())[0]);
    (*mtx.ptr())[1] = droneBitsOf((*axis_y.ptr())[0]);
    (*mtx.ptr())[2] = droneBitsOf((*axis_z.ptr())[0]);
    (*mtx.ptr())[4] = droneBitsOf((*axis_x.ptr())[1]);
    (*mtx.ptr())[5] = droneBitsOf((*axis_y.ptr())[1]);
    (*mtx.ptr())[6] = droneBitsOf((*axis_z.ptr())[1]);
    (*mtx.ptr())[8] = droneBitsOf((*axis_x.ptr())[2]);
    (*mtx.ptr())[9] = droneBitsOf((*axis_y.ptr())[2]);
    (*mtx.ptr())[10] = droneBitsOf((*axis_z.ptr())[2]);
    botw::abi::call<void>(0x0348b00cu, controller, cur_vec.ptr(), bound_min.ptr(), mtx.ptr());

    const std::array<const std::array<be<f32>, 3>*, 3> basis_b{axis_x.ptr(), axis_y.ptr(),
                                                               axis_z.ptr()};
    std::array<std::array<f32, 3>, 3> parts_b{};
    for (u32 i = 0; i < 3u; ++i) {
        const f32 dot_min = droneDot3(*basis_b[i], *bound_min.ptr());
        const f32 dot_max = droneDot3(*basis_b[i], *bound_max.ptr());
        const f32 weight = detail::readGlobal<f32>(kDroneBlendWeightsBAddr + i * 4u);
        const f32 blended = std::fmaf(dot_max - dot_min, weight, dot_min);
        parts_b[i][0] = static_cast<f32>((*basis_b[i])[0]) * blended;
        parts_b[i][1] = static_cast<f32>((*basis_b[i])[1]) * blended;
        parts_b[i][2] = static_cast<f32>((*basis_b[i])[2]) * blended;
    }

    botw::GuestLocal<std::array<be<f32>, 3>> sum_b{};
    for (u32 c = 0; c < 3u; ++c) {
        (*sum_b.ptr())[c] = (parts_b[0][c] + parts_b[1][c]) + parts_b[2][c];
    }
    botw::abi::call<void>(0x03489868u, controller, sum_b.ptr(), kEps);
}

BOTW_EXPORT(0x02378cac, &RemainsFireDroneRailStop::enter_);
BOTW_EXPORT(0x02378ce4, &RemainsFireDroneRailStop::calc_);
BOTW_EXPORT(0x02378c50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02379800, &RemainsFireDroneRailStop::loadParams_);
BOTW_EXPORT(0x02379f84, &RemainsFireDroneRailStop::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
