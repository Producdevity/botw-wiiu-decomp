#include "Game/Actor/AI/aiNushiWarp.h"

#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

f32 invSqrtNushiWarp(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-(est * est), x, three) * (est * half);
}

void copyVec3Bits(sead::Vector3f* dst, const void* src) {
    fieldAt<be<u32>>(dst, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(src, 0x0u));
    fieldAt<be<u32>>(dst, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(src, 0x4u));
    fieldAt<be<u32>>(dst, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(src, 0x8u));
}

} // namespace

void NushiWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const auto* player_pos_ptr = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
    botw::GuestLocal<sead::Vector3f> player_pos{};
    copyVec3Bits(player_pos.ptr(), player_pos_ptr);

    botw::GuestLocal<sead::Vector3f> best_pos{};
    copyVec3Bits(best_pos.ptr(), botw::global_ptr_at<const u8, 0x10549dd0u>());

    void* actor = rawPtr(mActor);
    void* map_obj = actor != nullptr ? rawPtr(fieldAt<gptr<void>>(actor, 0x4fcu)) : nullptr;
    auto* links_ptr =
        map_obj != nullptr ? botw::abi::call<gptr<void>*>(0x03138330u, map_obj) : nullptr;
    void* links = links_ptr != nullptr ? rawPtr(*links_ptr) : nullptr;
    if (links == nullptr) {
        aiSetFailed(this);
        return;
    }

    const f32 zero_f = botw::global_at<be<f32>, 0x10133a50u>();
    f32 max_dist_sq = zero_f;
    const s32 count = botw::abi::call<s32>(0x0314dae8u, links);
    for (s32 i = 0; i < count; ++i) {
        const auto* pos = botw::abi::call<const sead::Vector3f*>(0x0314dba0u, links, i);
        const f32 dx = static_cast<f32>(pos->x) - static_cast<f32>(player_pos->x);
        const f32 dz = static_cast<f32>(pos->z) - static_cast<f32>(player_pos->z);
        const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
        if (dist_sq > max_dist_sq) {
            copyVec3Bits(best_pos.ptr(), pos);
            max_dist_sq = dist_sq;
        }
    }

    if (static_cast<f32>(best_pos->x) == zero_f && static_cast<f32>(best_pos->y) == zero_f &&
        static_cast<f32>(best_pos->z) == zero_f) {
        void* actor_map_obj = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x4fcu));
        copyVec3Bits(best_pos.ptr(), static_cast<const u8*>(actor_map_obj) + 0x38);
    }

    botw::GuestLocal<sead::Vector3f> diff{};
    diff->x = static_cast<f32>(player_pos->x) - static_cast<f32>(best_pos->x);
    diff->y = static_cast<f32>(player_pos->y) - static_cast<f32>(best_pos->y);
    diff->z = static_cast<f32>(player_pos->z) - static_cast<f32>(best_pos->z);

    const f32 dx = static_cast<f32>(diff->x);
    const f32 dy = static_cast<f32>(diff->y);
    const f32 dz = static_cast<f32>(diff->z);
    const f32 sq_len = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (sq_len > zero_f) {
        const f32 half_f = botw::global_at<be<f32>, 0x10133a84u>();
        const f32 three_f = botw::global_at<be<f32>, 0x10133a88u>();
        const f32 inv_len = invSqrtNushiWarp(sq_len, half_f, three_f);
        diff->x = dx * inv_len;
        diff->y = dy * inv_len;
        diff->z = dz * inv_len;
    }

    const u32 rng = botw::abi::call<u32>(0x030c499cu, globalRandom());
    const s32 sign = static_cast<s32>(rng & 2u) - 1;
    const f32 angle =
        static_cast<f32>(botw::global_at<be<f32>, 0x10133a98u>()) * static_cast<f32>(sign);

    botw::GuestLocal<sead::Vector3f> rot{};
    rot->x = zero_f;
    rot->y = angle;
    rot->z = zero_f;

    botw::GuestLocal<LocalStorage<0x30u>> mtx{};
    botw::abi::call<void>(0x020225b4u, mtx.ptr(), rot.ptr());

    botw::GuestLocal<sead::Vector3f> out_dir{};
    copyVec3Bits(out_dir.ptr(), diff.ptr());
    botw::abi::call<void>(0x03c6fe08u, mtx.ptr(), out_dir.ptr(), out_dir.ptr());

    botw::GuestLocal<LocalStorage<0x684u>> pack{};
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x027d7020u);
    fieldAt<be<u32>>(pack.ptr(), 0x680u) = 0u;

    botw::GuestLocal<sead::SafeString> key_pos(sead::SafeString::fromGuestAddr(0x10133a9cu));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), best_pos.ptr(), key_pos.ptr(), 0xffffffffu);

    botw::GuestLocal<sead::SafeString> key_dir(sead::SafeString::fromGuestAddr(0x10133ab4u));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), out_dir.ptr(), key_dir.ptr(), 0xffffffffu);

    botw::abi::call<void>(kAiChangeChildByName, this, rodataStr<0x10133aa8u>(""), pack.ptr());
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x027d70bcu, 0u, 0u);
}

bool NushiWarp::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf14u, 0x1048cf10u, 0x10133a74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10133a64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10133a54u>>(type);
}

BOTW_EXPORT(0x027d6a64, (&constructAiZero<NushiWarp, kAiCtor, 0x10133accu>));
BOTW_EXPORT(0x027d6ac8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027d6b24, &NushiWarp::enter_);
BOTW_EXPORT(0x027d7178, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027d71b4, &aiPostLeave);
BOTW_EXPORT(0x027d71c0, &NushiWarp::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
