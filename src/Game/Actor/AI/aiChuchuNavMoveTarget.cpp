#include "Game/Actor/AI/aiChuchuNavMoveTarget.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace act_detail = uking::action::detail;

namespace {

constexpr f32 kChuchuAngleLimit = 0.3490658402442932f;
constexpr f32 kChuchuJumpLookahead = 5.0f;
constexpr u32 kChuchuUpVecAddr = 0x10549de8u;
constexpr u32 kChuchuPackCtorCb = 0x02544800u;
constexpr u32 kChuchuPackDtorCb = 0x0254489cu;

inline f32 chuchuInvSqrt(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, 3.0f) * (est * 0.5f);
}

inline f32 chuchuNormalizeVec3(std::array<be<f32>, 3>& vec) {
    const f32 x = static_cast<f32>(vec[0]);
    const f32 y = static_cast<f32>(vec[1]);
    const f32 z = static_cast<f32>(vec[2]);
    const f32 sq_len = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (sq_len > 0.0f) {
        const f32 inv = chuchuInvSqrt(sq_len);
        vec[0] = x * inv;
        vec[1] = y * inv;
        vec[2] = z * inv;
        return sq_len * inv;
    }
    return sq_len;
}

inline void chuchuCopyVec3Raw(std::array<be<f32>, 3>& dst, const void* src, s32 off0, s32 off1,
                              s32 off2) {
    const u32 w0 = act_detail::readField<u32>(src, off0);
    const u32 w1 = act_detail::readField<u32>(src, off1);
    const u32 w2 = act_detail::readField<u32>(src, off2);
    be<u32> b0(w0);
    be<u32> b1(w1);
    be<u32> b2(w2);
    std::memcpy(&dst[0], &b0, sizeof(u32));
    std::memcpy(&dst[1], &b1, sizeof(u32));
    std::memcpy(&dst[2], &b2, sizeof(u32));
}

inline void chuchuCopyVec3FromGlobal(std::array<be<f32>, 3>& dst, u32 guest_addr) {
    const u32 w0 = act_detail::readGlobal<u32>(guest_addr);
    const u32 w1 = act_detail::readGlobal<u32>(guest_addr + 4u);
    const u32 w2 = act_detail::readGlobal<u32>(guest_addr + 8u);
    be<u32> b0(w0);
    be<u32> b1(w1);
    be<u32> b2(w2);
    std::memcpy(&dst[0], &b0, sizeof(u32));
    std::memcpy(&dst[1], &b1, sizeof(u32));
    std::memcpy(&dst[2], &b2, sizeof(u32));
}

inline void chuchuResetStuckDetector(void* self) {
    constexpr f32 kMaxF32 = std::numeric_limits<f32>::max();
    constexpr f32 kMinF32 = -std::numeric_limits<f32>::max();
    const u32 reset_bits = act_detail::readField<u32>(self, 0x2f8);
    act_detail::writeField<u32>(self, 0x2e8, reset_bits);
    act_detail::writeField<u32>(self, 0x2ec, 0u);
    act_detail::writeField<f32>(self, 0x2f0, 0.0f);
    act_detail::writeField<u8>(self, 0x2fc, 0u);
    act_detail::writeField<f32>(self, 0x300, kMaxF32);
    act_detail::writeField<f32>(self, 0x304, kMaxF32);
    act_detail::writeField<f32>(self, 0x308, kMaxF32);
    act_detail::writeField<f32>(self, 0x30c, kMinF32);
    act_detail::writeField<f32>(self, 0x310, kMinF32);
    act_detail::writeField<f32>(self, 0x314, kMinF32);
}

inline void chuchuActorUp(void* actor, std::array<be<f32>, 3>& out_up) {
    botw::GuestLocal<std::array<be<f32>, 3>> gravity{};
    botw::abi::call<void>(0x02b6659cu, gravity.ptr(), actor);
    out_up[0] = -static_cast<f32>((*gravity.ptr())[0]);
    out_up[1] = -static_cast<f32>((*gravity.ptr())[1]);
    out_up[2] = -static_cast<f32>((*gravity.ptr())[2]);
    const f32 up_len = chuchuNormalizeVec3(out_up);
    if (!(up_len >= std::numeric_limits<f32>::epsilon())) {
        chuchuCopyVec3FromGlobal(out_up, kChuchuUpVecAddr);
    }
}

inline f32 chuchuDot3(const std::array<be<f32>, 3>& a, const std::array<be<f32>, 3>& b) {
    const f32 xy = static_cast<f32>(a[0]) * static_cast<f32>(b[0]) +
                   static_cast<f32>(a[1]) * static_cast<f32>(b[1]);
    return std::fmaf(static_cast<f32>(a[2]), static_cast<f32>(b[2]), xy);
}

inline void chuchuJumpWithTarget(void* self, const void* target_pos_ptr) {
    botw::GuestLocal<std::array<u8, 0x684u>> pack{};
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 0x20u, 0x34u, kChuchuPackCtorCb);
    act_detail::writeField<u32>(pack.ptr(), 0x680, 0u);
    botw::GuestLocal<sead::SafeString> key_target(rodataStr<0x100dae7cu>("TargetPos"));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), target_pos_ptr, key_target.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100dae88u>("\xe3\x82\xb8\xe3\x83\xa3\xe3\x83\xb3\xe3\x83\x97"), pack.ptr());
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 0x20u, 0x34u, kChuchuPackDtorCb, 0u);
}

} // namespace

bool ChuchuNavMoveTarget::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02780d50u, this, heap);
}

void ChuchuNavMoveTarget::leave_() { botw::abi::call<void>(0x02783620u, this); }

void ChuchuNavMoveTarget::calc_() {
    botw::abi::call<void>(0x02782b4cu, this);

    botw::GuestLocal<sead::SafeString> straight_name(
        rodataStr<0x100dae6cu>("\xe7\x9b\xb4\xe9\x80\xb2"));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, straight_name.ptr()) != 0u) {
        void* actor = act_detail::ptrOf(mActor);
        botw::GuestLocal<std::array<be<f32>, 3>> pos{};
        chuchuCopyVec3Raw(*pos.ptr(), actor, 0x204, 0x214, 0x224);

        botw::GuestLocal<std::array<be<f32>, 3>> target{};
        act_detail::vcallAt<void>(this, 0x0c, 0x11c, target.ptr());

        const f32 dx = static_cast<f32>((*target.ptr())[0]) - static_cast<f32>((*pos.ptr())[0]);
        const f32 dz = static_cast<f32>((*target.ptr())[2]) - static_cast<f32>((*pos.ptr())[2]);
        botw::GuestLocal<std::array<be<f32>, 3>> dir{};
        (*dir.ptr())[0] = dx;
        (*dir.ptr())[1] = 0.0f;
        (*dir.ptr())[2] = dz;
        const f32 dir_sq = std::fmaf(dx, dx, dz * dz);
        if (dir_sq > 0.0f) {
            const f32 inv = chuchuInvSqrt(dir_sq);
            (*dir.ptr())[0] = dx * inv;
            (*dir.ptr())[2] = dz * inv;
        }

        void* actor_front_src = act_detail::ptrOf(mActor);
        botw::GuestLocal<std::array<be<f32>, 3>> front{};
        chuchuCopyVec3Raw(*front.ptr(), actor_front_src, 0x200, 0x210, 0x220);

        botw::GuestLocal<std::array<be<f32>, 3>> up{};
        chuchuActorUp(actor_front_src, *up.ptr());

        botw::abi::call<void>(0x037cfcc4u, front.ptr(), front.ptr(), up.ptr());
        chuchuNormalizeVec3(*front.ptr());

        const f32 dot = chuchuDot3(*dir.ptr(), *front.ptr());
        const f32 cos_limit = botw::abi::call<f32>(0x04210d48u, kChuchuAngleLimit);
        if (!(dot < cos_limit)) {
            botw::abi::call<void>(0x02b460c8u, act_detail::fieldPtr(this, 0x270), pos.ptr());
        } else {
            chuchuResetStuckDetector(this);
        }

        void* child = act_detail::vcallAt<void*>(this, 0x0c, 0xd4);
        if (act_detail::vcallAt<u32>(child, 0x0c, 0x34) == 0u)
            return;
        if (act_detail::readField<f32>(this, 0x2e8) > 0.0f)
            return;
        chuchuJumpWithTarget(this, target.ptr());
        return;
    }

    botw::GuestLocal<sead::SafeString> move_name(
        rodataStr<0x100dae74u>("\xe7\xa7\xbb\xe5\x8b\x95"));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, move_name.ptr()) == 0u) {
        chuchuResetStuckDetector(this);
        return;
    }

    void* actor = act_detail::ptrOf(mActor);
    botw::GuestLocal<std::array<be<f32>, 3>> pos{};
    chuchuCopyVec3Raw(*pos.ptr(), actor, 0x204, 0x214, 0x224);

    botw::GuestLocal<std::array<be<f32>, 3>> target{};
    act_detail::vcallAt<void>(this, 0x0c, 0x11c, target.ptr());

    void* nav = act_detail::vcallAt<void*>(act_detail::ptrOf(mActor), 0xe8, 0x16c);
    botw::GuestLocal<std::array<be<f32>, 3>> move_dir{};
    f32 move_len = 0.0f;
    if (nav != nullptr) {
        void* mutex = act_detail::fieldPtr(nav, 0x198);
        botw::abi::call<void>(0x030bb668u, mutex);
        chuchuCopyVec3Raw(*move_dir.ptr(), nav, 0x1f0, 0x1f4, 0x1f8);
        botw::abi::call<void>(0x030bb69cu, mutex);

        (*move_dir.ptr())[1] = 0.0f;
        const f32 mx = static_cast<f32>((*move_dir.ptr())[0]);
        const f32 mz = static_cast<f32>((*move_dir.ptr())[2]);
        if (mx == 0.0f && mz == 0.0f) {
            botw::abi::call<void>(0x030bb668u, mutex);
            chuchuCopyVec3Raw(*move_dir.ptr(), nav, 0x1fc, 0x200, 0x204);
            botw::abi::call<void>(0x030bb69cu, mutex);
        }
        move_len = chuchuNormalizeVec3(*move_dir.ptr());
    } else {
        const f32 dx = static_cast<f32>((*target.ptr())[0]) - static_cast<f32>((*pos.ptr())[0]);
        const f32 dz = static_cast<f32>((*target.ptr())[2]) - static_cast<f32>((*pos.ptr())[2]);
        (*move_dir.ptr())[0] = dx;
        (*move_dir.ptr())[1] = 0.0f;
        (*move_dir.ptr())[2] = dz;
        const f32 sq_len = std::fmaf(dx, dx, dz * dz);
        move_len = sq_len;
        if (sq_len > 0.0f) {
            const f32 inv = chuchuInvSqrt(sq_len);
            (*move_dir.ptr())[0] = dx * inv;
            (*move_dir.ptr())[2] = dz * inv;
            move_len = sq_len * inv;
        }
    }

    void* actor_front_src = act_detail::ptrOf(mActor);
    botw::GuestLocal<std::array<be<f32>, 3>> front{};
    chuchuCopyVec3Raw(*front.ptr(), actor_front_src, 0x200, 0x210, 0x220);

    botw::GuestLocal<std::array<be<f32>, 3>> up{};
    chuchuActorUp(actor_front_src, *up.ptr());

    botw::abi::call<void>(0x037cfcc4u, front.ptr(), front.ptr(), up.ptr());
    chuchuNormalizeVec3(*front.ptr());

    const f32 dot = chuchuDot3(*move_dir.ptr(), *front.ptr());
    const f32 cos_limit = botw::abi::call<f32>(0x04210d48u, kChuchuAngleLimit);
    if (!(dot < cos_limit)) {
        botw::abi::call<void>(0x02b460c8u, act_detail::fieldPtr(this, 0x270), pos.ptr());
    } else {
        chuchuResetStuckDetector(this);
    }

    void* child = act_detail::vcallAt<void*>(this, 0x0c, 0xd4);
    if (act_detail::vcallAt<u32>(child, 0x0c, 0x34) == 0u)
        return;
    if (act_detail::readField<f32>(this, 0x2e8) > 0.0f)
        return;

    botw::GuestLocal<std::array<be<f32>, 3>> jump_target{};
    chuchuCopyVec3Raw(*jump_target.ptr(), target.ptr(), 0, 4, 8);
    void* nav_check = act_detail::vcallAt<void*>(act_detail::ptrOf(mActor), 0xe8, 0x16c);
    if (nav_check != nullptr) {
        const f32 step = move_len * kChuchuJumpLookahead;
        const f32 scaled_x = static_cast<f32>((*move_dir.ptr())[0]) * step;
        const f32 scaled_y = static_cast<f32>((*move_dir.ptr())[1]) * step;
        const f32 scaled_z = static_cast<f32>((*move_dir.ptr())[2]) * step;
        (*jump_target.ptr())[0] = scaled_x + static_cast<f32>((*pos.ptr())[0]);
        (*jump_target.ptr())[1] = scaled_y + static_cast<f32>((*pos.ptr())[1]);
        (*jump_target.ptr())[2] = scaled_z + static_cast<f32>((*pos.ptr())[2]);
    }
    chuchuJumpWithTarget(this, jump_target.ptr());
}

bool ChuchuNavMoveTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b834u, 0x1048b830u, 0x100dae28u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b82cu, 0x1048b828u, 0x100dae18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dae08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dadf8u>>(type);
}

BOTW_EXPORT(0x02543adc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027808c0u>);
BOTW_EXPORT(0x02543b30, &ChuchuNavMoveTarget::init_);
BOTW_EXPORT(0x02543c64, &ChuchuNavMoveTarget::calc_);
BOTW_EXPORT(0x02544728, &ChuchuNavMoveTarget::leave_);
BOTW_EXPORT(0x02544958, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02544994, &aiPostLeave);
BOTW_EXPORT(0x025449a8, &ChuchuNavMoveTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
