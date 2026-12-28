#include "Game/Actor/AI/aiKorokStoneLift.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

void copyVec3Words(sead::Vector3f& dst, const std::array<be<u32>, 3>& words) {
    std::memcpy(&dst, words.data(), sizeof(words));
}

f32 invSqrtWithConsts(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estimate_squared = static_cast<f32>(estimate * estimate);
    const f32 half_estimate = static_cast<f32>(estimate) * half;
    return -std::fmaf(estimate_squared, x, -three) * half_estimate;
}

void normalizeAxis(sead::Vector3f& vec, f32 zero, f32 half, f32 three) {
    const f32 x = vec.x;
    const f32 y = vec.y;
    const f32 z = vec.z;
    const f32 sq_len = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (sq_len > zero) {
        const f32 inv = invSqrtWithConsts(sq_len, half, three);
        vec.x = x * inv;
        vec.y = y * inv;
        vec.z = z * inv;
    }
}

} // namespace

void KorokStoneLift::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028a4cb0u, this, params);

    const auto zero_words = botw::global_at<std::array<be<u32>, 3>, 0x10549dd0u>();
    copyVec3Words(mOffsetPos, zero_words);
    for (auto& axis : mAxes)
        copyVec3Words(axis, zero_words);
    for (auto& saved : mSavedVecs)
        copyVec3Words(saved, zero_words);

    mFieldF9 = 0u;
    const be<u32> field_f4_bits = botw::global_at<be<u32>, 0x10118f20u>();
    std::memcpy(&mFieldF4, &field_f4_bits, sizeof(mFieldF4));
    const be<u32> field_ec_bits = botw::global_at<be<u32>, 0x10118eb4u>();
    std::memcpy(&mFieldEc, &field_ec_bits, sizeof(mFieldEc));
    mFieldF0 = 0u;
    mFieldF8 = 0u;
    mFieldFa = 0u;

    botw::GuestLocal<LocalStorage<0x0cu>> link_ref{};
    fieldAt<u8>(link_ref.ptr(), 0x0u) = 0u;
    fieldAt<be<u32>>(link_ref.ptr(), 0x4u) = 0u;
    fieldAt<u8>(link_ref.ptr(), 0x8u) = 0u;

    botw::GuestLocal<sead::SafeString> key_a(sead::SafeString::fromGuestAddr(0x10118f28u));
    botw::GuestLocal<sead::SafeString> key_b(sead::SafeString::fromGuestAddr(0x10118f24u));
    void* entry = botw::abi::call<void*>(0x0339a630u, rawPtr(mActor), key_a.ptr(), key_b.ptr(), 0u);
    if (entry != nullptr) {
        botw::GuestLocal<sead::Vector3f> rot_vec{};
        const auto& entry_pos = fieldAt<std::array<be<u32>, 3>>(entry, 0x38u);
        std::memcpy(rot_vec.ptr(), entry_pos.data(), sizeof(entry_pos));
        copyVec3Words(mOffsetPos, entry_pos);

        botw::GuestLocal<std::array<be<u32>, 12>> mtx_buf{};
        const auto pair_c = botw::global_at<std::array<be<u32>, 2>, 0x10118eccu>();
        const auto pair_a = botw::global_at<std::array<be<u32>, 2>, 0x10118ec4u>();
        const auto pair_d = botw::global_at<std::array<be<u32>, 2>, 0x10118ed4u>();
        (*mtx_buf)[0] = pair_c[0];
        (*mtx_buf)[1] = pair_c[1];
        (*mtx_buf)[2] = pair_a[0];
        (*mtx_buf)[3] = pair_a[1];
        (*mtx_buf)[4] = pair_d[0];
        (*mtx_buf)[5] = pair_d[1];
        (*mtx_buf)[6] = pair_a[0];
        (*mtx_buf)[7] = pair_a[1];
        (*mtx_buf)[8] = pair_a[0];
        (*mtx_buf)[9] = pair_a[1];
        (*mtx_buf)[10] = pair_c[0];
        (*mtx_buf)[11] = pair_c[1];

        botw::abi::call<void>(0x031380f0u, rot_vec.ptr(), entry);
        botw::abi::call<void>(0x020225b4u, mtx_buf.ptr(), rot_vec.ptr());
        botw::abi::call<void>(0x03c6fdb4u, mtx_buf.ptr(), botw::global_ptr_at<u8, 0x10549ddcu>(),
                              &mAxes[0]);
        botw::abi::call<void>(0x03c6fdb4u, mtx_buf.ptr(), botw::global_ptr_at<u8, 0x10549de8u>(),
                              &mAxes[1]);
        botw::abi::call<void>(0x03c6fdb4u, mtx_buf.ptr(), botw::global_ptr_at<u8, 0x10549df4u>(),
                              &mAxes[2]);

        const f32 zero = static_cast<f32>(botw::global_at<be<f32>, 0x10118eb4u>());
        const f32 half = static_cast<f32>(botw::global_at<be<f32>, 0x10118ebcu>());
        const f32 three = static_cast<f32>(botw::global_at<be<f32>, 0x10118ec0u>());
        normalizeAxis(mAxes[0], zero, half, three);
        normalizeAxis(mAxes[1], zero, half, three);
        normalizeAxis(mAxes[2], zero, half, three);

        const f32 sx = static_cast<f32>(mAxes[1].x) * half;
        const f32 sy = static_cast<f32>(mAxes[1].y) * half;
        const f32 sz = static_cast<f32>(mAxes[1].z) * half;
        mOffsetPos.x = static_cast<f32>(mOffsetPos.x) + sx;
        mOffsetPos.y = static_cast<f32>(mOffsetPos.y) + sy;
        mOffsetPos.z = static_cast<f32>(mOffsetPos.z) + sz;
    }

    botw::abi::call<void>(0x031f9d70u, link_ref.ptr(), 2u);
}

bool KorokStoneLift::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c818u, 0x1048c814u, 0x10118f0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b260u, 0x1048b25cu, 0x10118efcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10118eecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10118edcu>>(type);
}

BOTW_EXPORT(0x026f03c4, &KorokStoneLift::enter_);
BOTW_EXPORT(0x026f1ce4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026f1d20, &aiPostLeave);
BOTW_EXPORT(0x026f1d30, &KorokStoneLift::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
