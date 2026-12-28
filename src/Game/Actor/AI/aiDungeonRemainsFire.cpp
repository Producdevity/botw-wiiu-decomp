#include "Game/Actor/AI/aiDungeonRemainsFire.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

inline f32 dungeonRemainsInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    return static_cast<f32>(-std::fma(static_cast<f64>(static_cast<f32>(est * est)),
                                      static_cast<f64>(x), -static_cast<f64>(three))) *
           (static_cast<f32>(est) * half);
}

inline void changeChildWithMatrix(DungeonRemainsFire* self, u32 child_name_addr,
                                  const std::array<be<f32>, 3>& target_pos,
                                  const std::array<be<f32>, 12>& mtx) {
    botw::GuestLocal<std::array<u8, 0x684>> child_params;
    botw::abi::call<void>(0x0420cbd8u, child_params.ptr(), 0x20u, 0x34u, 0x025857e8u);
    detail::writeField<u32>(child_params.ptr(), 0x680, 0u);

    auto append_vec3 = [&](const std::array<be<f32>, 3>& vec_src, u32 key_addr) {
        botw::GuestLocal<std::array<be<u32>, 3>> vec;
        std::memcpy(vec.ptr(), vec_src.data(), 12);
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
        botw::abi::call<void>(0x030ec7dcu, child_params.ptr(), vec.ptr(), key.ptr(), 0xffffffffu);
    };

    append_vec3(target_pos, 0x100e54b0u);

    std::array<be<f32>, 3> axis_y{};
    std::memcpy(&axis_y[0], &mtx[1], 4);
    std::memcpy(&axis_y[1], &mtx[5], 4);
    std::memcpy(&axis_y[2], &mtx[9], 4);
    append_vec3(axis_y, 0x100e5490u);

    std::array<be<f32>, 3> axis_z{};
    std::memcpy(&axis_z[0], &mtx[2], 4);
    std::memcpy(&axis_z[1], &mtx[6], 4);
    std::memcpy(&axis_z[2], &mtx[10], 4);
    append_vec3(axis_z, 0x100e5498u);

    botw::abi::call<void>(0x037b8284u, self, detail::globalPtr(child_name_addr),
                          child_params.ptr());
    botw::abi::call<void>(0x0420cd64u, child_params.ptr(), 0x20u, 0x34u, 0x02585884u, 0u, 0u);
}

inline void setChildVec3Param(DungeonRemainsFire* self, const std::array<be<u32>, 3>& value,
                              u32 key_addr) {
    ksys::act::ai::ActionBase* child = self->vcallGetCurrentChild();
    botw::GuestLocal<std::array<be<u32>, 3>> value_local;
    std::memcpy(value_local.ptr(), value.data(), 12);
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter_pmf;
    setter_pmf->delta = 0;
    setter_pmf->index = -1;
    setter_pmf->fn_or_vptr_off = 0x02585780u;
    child->setDynamicParamImpl<0x02585940u>(value_local.ptr(), key.ptr(), setter_pmf.ptr());
}

} // namespace

void DungeonRemainsFire::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* mgr_sub = detail::readPtr(detail::readGlobalPtr(0x1046e110u), 0x1c);
    void* rail = botw::abi::call<void*>(0x03135a80u, mgr_sub, &mRailName);
    if (rail == nullptr) {
        setFailed();
        return;
    }

    for (s32 i = 0; i < 3; ++i) {
        void* actor = detail::ptrOf(mActor);
        const f32 x = detail::readField<f32>(actor, 0x204);
        const f32 y = detail::readField<f32>(actor, 0x214);
        const f32 z = detail::readField<f32>(actor, 0x224);
        botw::abi::call<void>(0x03c7006cu, mMatrices[static_cast<std::size_t>(i)].data(), x, y, z);
    }

    const s32 count = botw::abi::call<s32>(0x0314dae8u, rail);
    if (count < 3) {
        setFailed();
        return;
    }

    const s32 iter_count = count > 0 ? count : 1;
    const u32 rot_x_bits = detail::readGlobal<u32>(0x100e5410u);
    const u32 rot_y_bits = detail::readGlobal<u32>(0x100e544cu);

    for (s32 idx = 0; idx < iter_count; ++idx) {
        if (botw::abi::call<u32>(0x0314db28u, rail, idx) == 0u)
            continue;

        const void* pt_pos = botw::abi::call<const void*>(0x0314dba0u, rail, idx);
        botw::GuestLocal<std::array<be<u32>, 3>> pos;
        std::memcpy(pos.ptr(), pt_pos, 12);

        const void* pt_rot = botw::abi::call<const void*>(0x0314db80u, rail, idx);
        botw::GuestLocal<std::array<be<f32>, 9>> mtx1;
        botw::abi::call<void>(0x020344ecu, mtx1.ptr(), pt_rot);

        botw::GuestLocal<std::array<be<u32>, 3>> extra_rot;
        (*extra_rot)[0] = rot_x_bits;
        (*extra_rot)[1] = rot_y_bits;
        (*extra_rot)[2] = rot_x_bits;

        botw::GuestLocal<std::array<be<f32>, 9>> mtx2;
        botw::abi::call<void>(0x020344ecu, mtx2.ptr(), extra_rot.ptr());

        const f32 m00 = static_cast<f32>((*mtx1)[0]);
        const f32 m01 = static_cast<f32>((*mtx1)[1]);
        const f32 m02 = static_cast<f32>((*mtx1)[2]);
        const f32 m10 = static_cast<f32>((*mtx1)[3]);
        const f32 m11 = static_cast<f32>((*mtx1)[4]);
        const f32 m12 = static_cast<f32>((*mtx1)[5]);
        const f32 m20 = static_cast<f32>((*mtx1)[6]);
        const f32 m21 = static_cast<f32>((*mtx1)[7]);
        const f32 m22 = static_cast<f32>((*mtx1)[8]);

        const f32 a00 = static_cast<f32>((*mtx2)[0]);
        const f32 a01 = static_cast<f32>((*mtx2)[1]);
        const f32 a02 = static_cast<f32>((*mtx2)[2]);
        const f32 a10 = static_cast<f32>((*mtx2)[3]);
        const f32 a11 = static_cast<f32>((*mtx2)[4]);
        const f32 a12 = static_cast<f32>((*mtx2)[5]);
        const f32 a20 = static_cast<f32>((*mtx2)[6]);
        const f32 a21 = static_cast<f32>((*mtx2)[7]);
        const f32 a22 = static_cast<f32>((*mtx2)[8]);

        (*mtx1)[0] = std::fmaf(m02, a20, std::fmaf(m01, a10, m00 * a00));
        (*mtx1)[1] = std::fmaf(m02, a21, std::fmaf(m01, a11, m00 * a01));
        (*mtx1)[2] = std::fmaf(m02, a22, std::fmaf(m00, a02, m01 * a12));
        (*mtx1)[3] = std::fmaf(m12, a20, std::fmaf(m11, a10, m10 * a00));
        (*mtx1)[4] = std::fmaf(m12, a21, std::fmaf(m11, a11, m10 * a01));
        (*mtx1)[5] = std::fmaf(m12, a22, std::fmaf(m10, a02, m11 * a12));
        (*mtx1)[6] = std::fmaf(m22, a20, std::fmaf(m21, a10, m20 * a00));
        (*mtx1)[7] = std::fmaf(m22, a21, std::fmaf(m21, a11, m20 * a01));
        (*mtx1)[8] = std::fmaf(m22, a22, std::fmaf(m20, a02, m21 * a12));

        if (idx < 3) {
            auto& dst = mMatrices[static_cast<std::size_t>(idx)];
            dst[0] = (*mtx1)[0];
            dst[1] = (*mtx1)[1];
            dst[2] = (*mtx1)[2];
            std::memcpy(&dst[3], &(*pos)[0], 4);
            dst[4] = (*mtx1)[3];
            dst[5] = (*mtx1)[4];
            dst[6] = (*mtx1)[5];
            std::memcpy(&dst[7], &(*pos)[1], 4);
            dst[8] = (*mtx1)[6];
            dst[9] = (*mtx1)[7];
            dst[10] = (*mtx1)[8];
            std::memcpy(&dst[11], &(*pos)[2], 4);

            if (idx == 0) {
                botw::abi::call<void>(0x037989d8u, detail::ptrOf(mActor), pos.ptr(), mtx1.ptr(),
                                      0u);
                botw::abi::call<void>(0x037ad814u, detail::ptrOf(mActor));
            }
        }
    }

    botw::GuestLocal<std::array<u8, 0x684>> child_params;
    botw::abi::call<void>(0x0420cbd8u, child_params.ptr(), 0x20u, 0x34u, 0x025857e8u);
    detail::writeField<u32>(child_params.ptr(), 0x680, 0u);

    auto append_vec3_param = [&](u32 idx0, u32 idx1, u32 idx2, u32 key_addr) {
        botw::GuestLocal<std::array<be<u32>, 3>> vec;
        std::memcpy(&(*vec)[0], &mMatrices[0][idx0], 4);
        std::memcpy(&(*vec)[1], &mMatrices[0][idx1], 4);
        std::memcpy(&(*vec)[2], &mMatrices[0][idx2], 4);
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
        botw::abi::call<void>(0x030ec7dcu, child_params.ptr(), vec.ptr(), key.ptr(), 0xffffffffu);
    };

    append_vec3_param(3u, 7u, 11u, 0x100e5468u);
    append_vec3_param(1u, 5u, 9u, 0x100e5450u);
    append_vec3_param(2u, 6u, 10u, 0x100e5458u);

    botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x100e5460u), child_params.ptr());
    botw::abi::call<void>(0x0420cd64u, child_params.ptr(), 0x20u, 0x34u, 0x02585884u, 0u, 0u);
}

void DungeonRemainsFire::calc_() {
    constexpr f32 kHalf = 0.5f;
    constexpr f32 kThree = 3.0f;
    constexpr f32 kCosClamp = std::bit_cast<f32>(0x3f7fffefu);
    constexpr f32 kNegCosClamp = std::bit_cast<f32>(0xbf7fffefu);
    constexpr f32 kHalfPi = std::bit_cast<f32>(0x3fc90fdbu);
    constexpr f32 kHighRatio = std::bit_cast<f32>(0x3f7d70a4u);
    constexpr f32 kLowRatio = std::bit_cast<f32>(0x3ba3d70au);
    constexpr f32 kNegHighRatio = std::bit_cast<f32>(0xbf7d70a4u);

    if (callVirtual<u32>(0x24u) != 0u)
        return;

    void* mgr = detail::readPtr(detail::readGlobalPtr(0x1047c3d8u), 0xf0);
    f32 tilt_angle = 0.0f;
    if (mgr != nullptr) {
        botw::GuestLocal<std::array<be<f32>, 3>> default_vec;
        (*default_vec)[0] = 0.0f;
        (*default_vec)[1] = 1.0f;
        (*default_vec)[2] = 0.0f;

        const u32 key = botw::abi::call<u32>(0x034d3e94u, mgr, 0u);
        botw::GuestLocal<be<u32>> key_local(key);
        botw::GuestLocal<std::array<be<f32>, 3>> out_vec;
        botw::abi::call<void>(0x034d3cb4u, out_vec.ptr(), mgr, key_local.ptr(), default_vec.ptr());

        const f32 ox = static_cast<f32>((*out_vec)[0]);
        const f32 oy = static_cast<f32>((*out_vec)[1]);
        const f32 oz = static_cast<f32>((*out_vec)[2]);
        const f32 len_sq = std::fmaf(oz, oz, std::fmaf(ox, ox, oy * oy));
        if (len_sq > 0.0f) {
            const f32 inv = dungeonRemainsInvSqrt(len_sq, kHalf, kThree);
            (*out_vec)[0] = ox * inv;
            (*out_vec)[1] = oy * inv;
            (*out_vec)[2] = oz * inv;
        }

        const f32 dot_xy = static_cast<f32>((*default_vec)[0]) * static_cast<f32>((*out_vec)[0]) +
                           static_cast<f32>((*default_vec)[1]) * static_cast<f32>((*out_vec)[1]);
        f32 dot =
            std::fmaf(static_cast<f32>((*default_vec)[2]), static_cast<f32>((*out_vec)[2]), dot_xy);
        if (dot < kNegCosClamp)
            dot = kNegCosClamp;
        else if (dot > kCosClamp)
            dot = kCosClamp;

        tilt_angle = botw::abi::call<f32>(0x04211114u, dot);

        std::array<be<f32>, 2> ref_xy{};
        std::memcpy(&ref_xy[0], &(*default_vec)[0], 4);
        std::memcpy(&ref_xy[1], &(*default_vec)[1], 4);
        const f32 rx = static_cast<f32>(ref_xy[0]);
        const f32 ry = static_cast<f32>(ref_xy[1]);
        const f32 ref_len_sq = std::fmaf(rx, rx, ry * ry);
        if (ref_len_sq > 0.0f) {
            const f32 inv = dungeonRemainsInvSqrt(ref_len_sq, kHalf, kThree);
            ref_xy[0] = rx * inv;
            ref_xy[1] = ry * inv;
        }

        std::array<be<f32>, 2> out_xy{};
        std::memcpy(&out_xy[0], &(*out_vec)[0], 4);
        std::memcpy(&out_xy[1], &(*out_vec)[1], 4);
        const f32 bx = static_cast<f32>(out_xy[0]);
        const f32 by = static_cast<f32>(out_xy[1]);
        const f32 out_len_sq = std::fmaf(bx, bx, by * by);
        if (out_len_sq > 0.0f) {
            const f32 inv = dungeonRemainsInvSqrt(out_len_sq, kHalf, kThree);
            out_xy[0] = bx * inv;
            out_xy[1] = by * inv;
        }

        const f32 cross = std::fmaf(static_cast<f32>(ref_xy[0]), static_cast<f32>(out_xy[1]),
                                    -(static_cast<f32>(ref_xy[1]) * static_cast<f32>(out_xy[0])));
        tilt_angle *= (cross >= 0.0f) ? 1.0f : -1.0f;
    }

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u) {
        std::array<be<f32>, 12> actor_mtx{};
        std::memcpy(actor_mtx.data(), detail::fieldPtr(detail::ptrOf(mActor), 0x1f8), 48);
        std::array<be<f32>, 3> target_pos{};
        std::memcpy(&target_pos[0], &actor_mtx[3], 4);
        std::memcpy(&target_pos[1], &actor_mtx[7], 4);
        std::memcpy(&target_pos[2], &actor_mtx[11], 4);
        changeChildWithMatrix(this, 0x100e54a0u, target_pos, actor_mtx);
        return;
    }

    const f32 ratio = tilt_angle / kHalfPi;
    const f32 abs_ratio = std::fabs(ratio);
    if (!(abs_ratio < kHighRatio && abs_ratio > kLowRatio)) {
        botw::GuestLocal<sead::SafeString> stop_name(sead::SafeString::fromGuestAddr(0x100e54a0u));
        if (botw::abi::call<u32>(0x037b82e8u, this, stop_name.ptr()) != 1u) {
            std::size_t mtx_idx = 0;
            if (!(ratio > kNegHighRatio))
                mtx_idx = 1;
            else if (!(ratio < kHighRatio))
                mtx_idx = 2;
            const auto& src_mtx = mMatrices[mtx_idx];
            std::array<be<f32>, 3> target_pos{};
            std::memcpy(&target_pos[0], &src_mtx[3], 4);
            std::memcpy(&target_pos[1], &src_mtx[7], 4);
            std::memcpy(&target_pos[2], &src_mtx[11], 4);
            changeChildWithMatrix(this, 0x100e54a0u, target_pos, src_mtx);
        }
        return;
    }

    botw::GuestLocal<std::array<be<f32>, 12>> interp_mtx;
    std::array<be<f32>, 3> interp_pos{};
    const std::size_t dst_idx = (ratio > 0.0f) ? 2 : 1;
    const auto& start_mtx = mMatrices[0];
    const auto& end_mtx = mMatrices[dst_idx];
    botw::abi::call<void>(0x02054accu, interp_mtx.ptr(), start_mtx.data(), end_mtx.data(),
                          abs_ratio);
    interp_pos[0] = std::fmaf(static_cast<f32>(end_mtx[3]) - static_cast<f32>(start_mtx[3]),
                              abs_ratio, static_cast<f32>(start_mtx[3]));
    interp_pos[1] = std::fmaf(static_cast<f32>(end_mtx[7]) - static_cast<f32>(start_mtx[7]),
                              abs_ratio, static_cast<f32>(start_mtx[7]));
    interp_pos[2] = std::fmaf(static_cast<f32>(end_mtx[11]) - static_cast<f32>(start_mtx[11]),
                              abs_ratio, static_cast<f32>(start_mtx[11]));

    botw::GuestLocal<sead::SafeString> move_name(sead::SafeString::fromGuestAddr(0x100e54a8u));
    if (botw::abi::call<u32>(0x037b82e8u, this, move_name.ptr()) != 1u) {
        changeChildWithMatrix(this, 0x100e54a8u, interp_pos, *interp_mtx);
        return;
    }

    std::array<be<u32>, 3> pos_bits{};
    std::memcpy(pos_bits.data(), interp_pos.data(), 12);
    setChildVec3Param(this, pos_bits, 0x100e54b0u);

    std::array<be<u32>, 3> axis_y_bits{};
    std::memcpy(&axis_y_bits[0], &(*interp_mtx)[1], 4);
    std::memcpy(&axis_y_bits[1], &(*interp_mtx)[5], 4);
    std::memcpy(&axis_y_bits[2], &(*interp_mtx)[9], 4);
    setChildVec3Param(this, axis_y_bits, 0x100e5490u);

    std::array<be<u32>, 3> axis_z_bits{};
    std::memcpy(&axis_z_bits[0], &(*interp_mtx)[2], 4);
    std::memcpy(&axis_z_bits[1], &(*interp_mtx)[6], 4);
    std::memcpy(&axis_z_bits[2], &(*interp_mtx)[10], 4);
    setChildVec3Param(this, axis_z_bits, 0x100e5498u);
}

bool DungeonRemainsFire::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb4cu, 0x1048bb48u, 0x100e543cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e542cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e541cu>>(type);
}

BOTW_EXPORT(0x02584548, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025845a4, &DungeonRemainsFire::enter_);
BOTW_EXPORT(0x02584a1c, &DungeonRemainsFire::calc_);
BOTW_EXPORT(0x02585a8c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02585ac8, &aiPostLeave);
BOTW_EXPORT(0x02585ad4, &DungeonRemainsFire::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
