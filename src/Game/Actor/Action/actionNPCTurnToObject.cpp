// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTurnToObject.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

#if BOTW_GUEST_LAYOUT
namespace {

constexpr u32 kTurnTableAddr = 0x100879b4u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kFixedSafeString64VtblAddr = 0x1008793cu;

constexpr u32 kNpcActorFlagsOffset = 0xb34u;
constexpr u32 kNpcFlagBit20 = 0x00100000u;
constexpr u32 kNpcFlagBit21 = 0x00200000u;
constexpr u32 kNpcFlagBit14 = 0x00004000u;

struct TurnActorLink {
    u8 flag0{};
    u8 pad1[3]{};
    gptr<void> actor{};
    u8 flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(TurnActorLink, 0x0c);

struct TurnFixedSafeString64 {
    gptr<char> str{};
    gptr<const void> vtable{};
    be<s32> capacity{};
    char buf[64]{};
};
BOTW_CHECK_SIZE(TurnFixedSafeString64, 0x4c);

f32 turnInvSqrt(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 half_const = detail::readGlobal<f32>(0x10087bc8u);
    const f32 three_const = detail::readGlobal<f32>(0x10087bccu);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * static_cast<f64>(half_const));
    const f32 corr = static_cast<f32>(
        -std::fma(static_cast<f64>(est_sq), static_cast<f64>(x), -static_cast<f64>(three_const)));
    return corr * half_est;
}

s32 calcStringLength(const void* safe_str, u8 null_ch) {
    detail::vcallAt<void>(safe_str, 0x04, 0x1c);
    const char* cur = detail::readPtr<const char>(safe_str, 0x00);
    if (static_cast<u8>(cur[0]) == null_ch)
        return 0;
    s32 len = 0;
    while (true) {
        ++len;
        if (len > sead::SafeString::kMaxLength)
            return 0;
        ++cur;
        if (static_cast<u8>(cur[0]) == null_ch)
            return len;
    }
}

bool equalsSafeStringAddr(const void* safe_str, u32 rhs_addr, u8 null_ch) {
    botw::GuestLocal<sead::SafeString> target(sead::SafeString::fromGuestAddr(rhs_addr));
    detail::vcallAt<void>(safe_str, 0x04, 0x1c);
    detail::vcallAt<void>(safe_str, 0x04, 0x1c);
    const char* const lhs = detail::readPtr<const char>(safe_str, 0x00);
    target->callAssureTermination();
    const char* const rhs = target->cstr();
    if (lhs == rhs)
        return true;
    const char* const cmp_lhs = detail::readPtr<const char>(safe_str, 0x00);
    const char* const cmp_rhs = target->cstr();
    for (s32 i = 0; i <= sead::SafeString::kMaxLength; ++i) {
        const u8 lc = static_cast<u8>(cmp_lhs[i]);
        const u8 rc = static_cast<u8>(cmp_rhs[i]);
        if (lc != rc)
            return false;
        if (lc == null_ch)
            return true;
    }
    return false;
}

s32 findSafeStringIndex(const void* haystack, u32 needle_addr, u8 null_ch) {
    botw::GuestLocal<sead::SafeString> needle(sead::SafeString::fromGuestAddr(needle_addr));
    const s32 haystack_len = calcStringLength(haystack, null_ch);
    const s32 needle_len = calcStringLength(needle.ptr(), null_ch);
    const s32 max_start = haystack_len - needle_len;
    const char* const base = detail::readPtr<const char>(haystack, 0x00);
    for (s32 i = 0; i <= max_start; ++i) {
        botw::GuestLocal<sead::SafeString> sub(sead::SafeString(base + i));
        sub->callAssureTermination();
        sub->callAssureTermination();
        const char* const lhs = sub->cstr();
        needle->callAssureTermination();
        const char* const rhs = needle->cstr();
        if (lhs == rhs)
            return i;
        bool matched = true;
        for (s32 j = 0; j < needle_len; ++j) {
            const u8 lc = static_cast<u8>(lhs[j]);
            const u8 rc = static_cast<u8>(rhs[j]);
            if (lc != rc) {
                matched = false;
                break;
            }
            if (lc == null_ch)
                break;
        }
        if (matched)
            return i;
    }
    return -1;
}

void normalizeXZAt(void* vec_ptr, f32 zero_val) {
    const f32 x = detail::readField<f32>(vec_ptr, 0x00);
    const f32 z = detail::readField<f32>(vec_ptr, 0x08);
    const f32 sq = std::fmaf(x, x, z * z);
    detail::writeField<u32>(vec_ptr, 0x04, std::bit_cast<u32>(zero_val));
    if (sq > zero_val) {
        const f32 inv = turnInvSqrt(sq);
        detail::writeField<f32>(vec_ptr, 0x00, x * inv);
        detail::writeField<f32>(vec_ptr, 0x08, z * inv);
    }
}

} // namespace
#endif

void NPCTurnToObject::enter_() {
#if BOTW_GUEST_LAYOUT
    if (detail::readGlobal<u32>(0x104868f4u) == 0u) {
        detail::writeGlobal<u32>(0x104868f4u, 1u);
        detail::writeGlobal<u32>(0x104868f8u, 0x100879a4u);
    }

    void* npc_actor = detail::ptrOf(mActor);
    if (npc_actor != nullptr &&
        detail::vcallAt<u32>(npc_actor, 0xe8, 0x0c, detail::globalPtr(0x104868f8u)) == 0u) {
        npc_actor = nullptr;
    }

    void* const actor_base = detail::ptrOf(mActor);
    void* const npc_param = detail::readPtr(actor_base, 0x404);
    void* const act_ctx = botw::abi::call<void*>(0x037966a8u, actor_base);
    if (npc_actor == nullptr || npc_param == nullptr || act_ctx == nullptr) {
        detail::setFailed(this);
        return;
    }

    const u8 null_ch = detail::readGlobal<u8>(kNullCharAddr);
    const u32 npc_flags = detail::readField<u32>(npc_actor, kNpcActorFlagsOffset);
    s32 alt_state = 0;

    if ((npc_flags & kNpcFlagBit20) != 0u && (npc_flags & kNpcFlagBit21) != 0u) {
        detail::writeField<s32>(this, 0x20, 2);
        if (equalsSafeStringAddr(detail::fieldPtr(npc_actor, 0x04), 0x10087becu, null_ch))
            detail::writeField<s32>(this, 0x20, 1);
    } else if ((npc_flags & kNpcFlagBit14) != 0u) {
        void* const as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
        const char* const state_str = botw::abi::call<const char*>(0x03712fd0u, as_ctrl, 0x3bu, 1u);
        detail::writeField<s32>(this, 0x20, static_cast<u8>(state_str[0]) == null_ch ? 6 : 2);
    } else {
        const s32 obj_id = static_cast<s32>(*detail::ptrOf(mObjectId_d));
        detail::writeField<s32>(this, 0x20, obj_id);
        if (obj_id == 0) {
            botw::GuestLocal<TurnFixedSafeString64> action_name;
            action_name->str = action_name->buf;
            action_name->vtable = detail::globalPtr<const void>(kBufferedSafeStringVtblAddr);
            action_name->capacity = 64;
            botw::abi::call<void>(0x030b0fbcu, action_name.ptr());
            *detail::ptrOf(action_name->str) = static_cast<char>(null_ch);
            action_name->vtable = detail::globalPtr<const void>(kFixedSafeString64VtblAddr);

            void* const npc_name_str = detail::fieldPtr(npc_actor, 0x714);
            if (static_cast<u8>(detail::readPtr<const char>(npc_name_str, 0x00)[0]) != null_ch) {
                detail::vcallAt<void>(npc_name_str, 0x04, 0x1c);
                const u32 dst_raw = detail::readField<u32>(action_name.ptr(), 0x00);
                const u32 src_raw = detail::readField<u32>(npc_name_str, 0x00);
                if (dst_raw != src_raw) {
                    s32 len = calcStringLength(npc_name_str, null_ch);
                    const s32 cap = static_cast<s32>(action_name->capacity);
                    if (len >= cap)
                        len = static_cast<s32>(static_cast<u32>(cap) - 1u);
                    botw::abi::call<void>(0x0200bfccu, detail::globalPtr<char>(dst_raw),
                                          detail::globalPtr<const char>(src_raw),
                                          static_cast<u32>(len), 0u);
                    detail::writeGlobal<u8>(dst_raw + static_cast<u32>(len), null_ch);
                }
            } else {
                void* const actor_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x390);
                detail::vcallAt<void>(actor_ctrl, 0x0c, 0xfc, action_name.ptr());
            }

            bool matched_talk = false;
            if (findSafeStringIndex(action_name.ptr(), 0x10087bdcu, null_ch) != -1) {
                matched_talk = true;
            } else if (findSafeStringIndex(action_name.ptr(), 0x10087c00u, null_ch) != -1 &&
                       (npc_flags & kNpcFlagBit20) == 0u) {
                matched_talk = true;
            } else if (findSafeStringIndex(action_name.ptr(), 0x10087c10u, null_ch) != -1) {
                matched_talk = true;
            } else if (findSafeStringIndex(action_name.ptr(), 0x10087be4u, null_ch) != -1) {
                matched_talk = true;
            }

            if (matched_talk) {
                const u32 idx = detail::readField<u32>(npc_param, 0x10c);
                detail::writeField<s32>(this, 0x20,
                                        detail::readGlobal<s32>(kTurnTableAddr + (idx << 2)));
            } else {
                const u32 idx_off = detail::readField<u8>(npc_actor, 0x591) != 0u ? 0x114u : 0x110u;
                const u32 idx = detail::readField<u32>(npc_param, static_cast<s32>(idx_off));
                detail::writeField<s32>(this, 0x20,
                                        detail::readGlobal<s32>(kTurnTableAddr + (idx << 2)));
                if (detail::readField<s32>(npc_param, 0x104) <= 1)
                    alt_state = 1;
            }
        }
    }

    const s32 mode_before_reset = detail::readField<s32>(this, 0x20);
    if (mode_before_reset == 3 || mode_before_reset == 5)
        botw::abi::call<void>(0x02950880u, detail::ptrOf(mActor));

    if (void* const sub_414 = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x414)) {
        if ((detail::readField<u16>(sub_414, 0x18) & 1u) != 0u &&
            detail::readField<s32>(this, 0x20) != 5) {
            detail::writeField<s32>(this, 0x20, 2);
        }
    }

    const void* const sub_404 = detail::readPtr(npc_actor, 0x404);
    const void* const sub_str = detail::readPtr(sub_404, 0x60);
    if (detail::readField<u8>(sub_str, 0x00) != null_ch) {
        const s32 cur_mode = detail::readField<s32>(this, 0x20);
        const s32 turn_state = ((cur_mode == 1 || cur_mode == 6) && alt_state != 0) ? 2 : 1;
        detail::writeField<s32>(npc_actor, 0xb80, turn_state);
    }

    detail::writeField<u8>(this, 0x3d, 0u);
    const u32 zero_bits = detail::readGlobal<u32>(0x10087bbcu);
    const f32 zero_val = std::bit_cast<f32>(zero_bits);
    f32 turn_offset = zero_val;
    f32 angle_thresh = detail::readGlobal<f32>(0x10087bc0u);
    const f32 deg_to_rad = detail::readGlobal<f32>(0x10087bc4u);
    detail::writeField<u8>(this, 0x3c, 0u);

    botw::GuestLocal<TurnActorLink> player_handle;
    botw::abi::call<void>(0x02d41c94u, player_handle.ptr());
    const void* const player_mtx = botw::abi::call<const void*>(0x030e3a9cu, player_handle.ptr());
    const f32 player_x = detail::readField<f32>(player_mtx, 0x0c);
    const f32 player_y = detail::readField<f32>(player_mtx, 0x1c);
    const f32 player_z = detail::readField<f32>(player_mtx, 0x2c);

    void* const dir_ptr = detail::fieldPtr(this, 0x24);
    const u32 mode = detail::readField<u32>(this, 0x20);
    switch (mode) {
    case 1: {
        void* const actor = detail::ptrOf(mActor);
        const f32 dx = player_x - detail::readField<f32>(actor, 0x204);
        const f32 dz = player_z - detail::readField<f32>(actor, 0x224);
        detail::writeField<f32>(this, 0x24, dx);
        detail::writeField<f32>(this, 0x2c, dz);
        normalizeXZAt(dir_ptr, zero_val);
        break;
    }
    case 2: {
        void* const actor = detail::ptrOf(mActor);
        const f32 dx = player_x - detail::readField<f32>(actor, 0x204);
        const f32 dy = player_y - detail::readField<f32>(actor, 0x214);
        const f32 dz = player_z - detail::readField<f32>(actor, 0x224);
        detail::writeField<f32>(this, 0x24, dx);
        detail::writeField<f32>(this, 0x28, dy);
        detail::writeField<f32>(this, 0x2c, dz);
        botw::abi::call<void>(0x0202c208u, npc_actor, 1u, 1u, detail::globalPtr(0x10549dd0u), 0u);
        normalizeXZAt(dir_ptr, zero_val);
        break;
    }
    case 3: {
        const u32 base_x_bits = detail::readGlobal<u32>(0x10549df4u);
        const u32 base_y_bits = detail::readGlobal<u32>(0x10549df8u);
        const u32 base_z_bits = detail::readGlobal<u32>(0x10549dfcu);
        detail::writeField<u32>(this, 0x24, base_x_bits);
        detail::writeField<u32>(this, 0x28, base_y_bits);
        detail::writeField<u32>(this, 0x2c, base_z_bits);

        const f32 turn_dir = static_cast<f32>(*detail::ptrOf(mTurnDirection_d));
        botw::GuestLocal<sead::Vector3f> rot_vec;
        detail::writeField<u32>(rot_vec.ptr(), 0x00, zero_bits);
        detail::writeField<f32>(rot_vec.ptr(), 0x04, turn_dir * deg_to_rad);
        detail::writeField<u32>(rot_vec.ptr(), 0x08, zero_bits);

        botw::GuestLocal<std::array<be<f32>, 9>> rot_mtx;
        botw::abi::call<void>(0x020344ecu, rot_mtx.ptr(), rot_vec.ptr());

        const f32 tx = std::bit_cast<f32>(base_x_bits);
        const f32 ty = std::bit_cast<f32>(base_y_bits);
        const f32 tz = std::bit_cast<f32>(base_z_bits);
        const f32 m00 = static_cast<f32>((*rot_mtx)[0]);
        const f32 m01 = static_cast<f32>((*rot_mtx)[1]);
        const f32 m02 = static_cast<f32>((*rot_mtx)[2]);
        const f32 m20 = static_cast<f32>((*rot_mtx)[6]);
        const f32 m21 = static_cast<f32>((*rot_mtx)[7]);
        const f32 m22 = static_cast<f32>((*rot_mtx)[8]);

        const f32 rx = std::fmaf(m02, tz, std::fmaf(m00, tx, m01 * ty));
        const f32 rz = std::fmaf(m22, tz, std::fmaf(m20, tx, m21 * ty));
        detail::writeField<f32>(this, 0x24, rx);
        detail::writeField<f32>(this, 0x2c, rz);
        normalizeXZAt(dir_ptr, zero_val);
        break;
    }
    case 4: {
        botw::GuestLocal<TurnActorLink> target_handle;
        botw::abi::call<void>(0x0339a314u, target_handle.ptr(), detail::ptrOf(mActor),
                              &mActorName_d);
        if (detail::ptrOf(target_handle->actor) != nullptr) {
            const void* const target_mtx =
                botw::abi::call<const void*>(0x030e3a9cu, target_handle.ptr());
            void* const actor = detail::ptrOf(mActor);
            const f32 dx =
                detail::readField<f32>(target_mtx, 0x0c) - detail::readField<f32>(actor, 0x204);
            const f32 dy =
                detail::readField<f32>(target_mtx, 0x1c) - detail::readField<f32>(actor, 0x214);
            const f32 dz =
                detail::readField<f32>(target_mtx, 0x2c) - detail::readField<f32>(actor, 0x224);
            detail::writeField<f32>(this, 0x24, dx);
            detail::writeField<f32>(this, 0x28, dy);
            detail::writeField<f32>(this, 0x2c, dz);
            botw::abi::call<void>(0x030e005cu, target_handle.ptr(), detail::fieldPtr(this, 0x30));
        } else {
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10087bd8u));
            void* const obj = botw::abi::call<void*>(0x0339a630u, detail::ptrOf(mActor),
                                                     &mActorName_d, key.ptr(), 0u);
            if (obj != nullptr) {
                detail::writeField<u8>(this, 0x3c, 1u);
                const f32 tx = std::bit_cast<f32>(detail::readField<u32>(obj, 0x38));
                const f32 ty = std::bit_cast<f32>(detail::readField<u32>(obj, 0x3c));
                const f32 tz = std::bit_cast<f32>(detail::readField<u32>(obj, 0x40));
                void* const actor = detail::ptrOf(mActor);
                detail::writeField<f32>(this, 0x24, tx - detail::readField<f32>(actor, 0x204));
                detail::writeField<f32>(this, 0x28, ty - detail::readField<f32>(actor, 0x214));
                detail::writeField<f32>(this, 0x2c, tz - detail::readField<f32>(actor, 0x224));
                botw::abi::call<void>(0x02950880u, actor);
            }
        }
        botw::abi::call<void>(0x031f9d70u, target_handle.ptr(), 2u);
        normalizeXZAt(dir_ptr, zero_val);
        break;
    }
    case 5: {
        detail::setFinished(this);
        botw::abi::call<void>(0x031f9d70u, player_handle.ptr(), 2u);
        return;
    }
    case 6: {
        void* const actor = detail::ptrOf(mActor);
        const f32 dx = player_x - detail::readField<f32>(actor, 0x204);
        const f32 dz = player_z - detail::readField<f32>(actor, 0x224);
        detail::writeField<f32>(this, 0x24, dx);
        detail::writeField<u32>(this, 0x28, zero_bits);
        detail::writeField<f32>(this, 0x2c, dz);
        if (void* const cam_mgr = detail::readGlobalPtr(0x1046d6d8u)) {
            if (void* const cam_sub = detail::readPtr(cam_mgr, 0x14)) {
                turn_offset = detail::readField<f32>(cam_sub, 0x3ac);
                angle_thresh = turn_offset * deg_to_rad;
            }
        }
        normalizeXZAt(dir_ptr, zero_val);
        break;
    }
    default:
        normalizeXZAt(dir_ptr, zero_val);
        break;
    }

    void* const actor = detail::ptrOf(mActor);
    const u32 fx_bits = detail::readField<u32>(actor, 0x200);
    const u32 fz_bits = detail::readField<u32>(actor, 0x220);
    botw::GuestLocal<sead::Vector3f> fwd_vec;
    detail::writeField<u32>(fwd_vec.ptr(), 0x00, fx_bits);
    detail::writeField<u32>(fwd_vec.ptr(), 0x04, zero_bits);
    detail::writeField<u32>(fwd_vec.ptr(), 0x08, fz_bits);
    normalizeXZAt(fwd_vec.ptr(), zero_val);

    botw::GuestLocal<sead::Vector3f> cross_out;
    botw::GuestLocal<be<f32>> angle_out;
    botw::abi::call<void>(0x037cd9b8u, cross_out.ptr(), angle_out.ptr(), fwd_vec.ptr(), dir_ptr,
                          detail::globalPtr(0x10549de8u));

    const f32 angle = static_cast<f32>(*angle_out);
    const f32 rad_to_deg = detail::readGlobal<f32>(0x10087bd0u);
    const f32 turn_deg =
        std::fmaf(angle, rad_to_deg, -turn_offset) * static_cast<f32>(cross_out->y);
    botw::abi::call<void>(0x03713060u, detail::readPtr(detail::ptrOf(mActor), 0x394), 9u, 0u,
                          turn_deg);

    if (detail::readField<s32>(this, 0x20) == 2) {
        detail::setFinished(this);
        botw::abi::call<void>(0x031f9d70u, player_handle.ptr(), 2u);
        return;
    }

    if (std::fabs(angle) < angle_thresh) {
        botw::abi::call<void>(0x02334c7cu, this);
        detail::setFinished(this);
        botw::abi::call<void>(0x031f9d70u, player_handle.ptr(), 2u);
        return;
    }

    const char* const as_name = detail::vcallAt<const char*>(this, 0x0c, 0x104);
    const f32 blend = detail::readGlobal<f32>(0x10087bd4u);
    botw::abi::call<void>(0x037946f0u, this, as_name, 0u, 0u, 0u, blend);
    botw::abi::call<void>(0x031f9d70u, player_handle.ptr(), 2u);
#endif
}

void NPCTurnToObject::calc_() {
#if BOTW_GUEST_LAYOUT
    const u32 zero_bits = detail::readGlobal<u32>(0x10087bbcu);
    const f32 zero_val = std::bit_cast<f32>(zero_bits);

    botw::GuestLocal<sead::Vector3f> neg_up;
    neg_up->x = -detail::readGlobal<f32>(0x10549de8u);
    neg_up->y = -detail::readGlobal<f32>(0x10549decu);
    neg_up->z = -detail::readGlobal<f32>(0x10549df0u);
    botw::abi::call<void>(0x02b74230u, detail::ptrOf(mActor), neg_up.ptr(), zero_val);

    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        botw::abi::call<void>(0x02b746c0u, detail::ptrOf(mActor), zero_val);
        return;
    }

    void* const act_ctx = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (act_ctx == nullptr)
        return;

    void* const actor = detail::ptrOf(mActor);
    const u32 fx_bits = detail::readField<u32>(actor, 0x200);
    const u32 fz_bits = detail::readField<u32>(actor, 0x220);

    botw::GuestLocal<sead::Vector3f> fwd_vec;
    detail::writeField<u32>(fwd_vec.ptr(), 0x00, fx_bits);
    detail::writeField<u32>(fwd_vec.ptr(), 0x04, zero_bits);
    detail::writeField<u32>(fwd_vec.ptr(), 0x08, fz_bits);

    const f32 fx = std::bit_cast<f32>(fx_bits);
    const f32 fz = std::bit_cast<f32>(fz_bits);
    const f32 sq = std::fmaf(fx, fx, fz * fz);
    if (sq > zero_val) {
        const f32 inv = turnInvSqrt(sq);
        detail::writeField<f32>(fwd_vec.ptr(), 0x00, fx * inv);
        detail::writeField<f32>(fwd_vec.ptr(), 0x04, zero_val * inv);
        detail::writeField<f32>(fwd_vec.ptr(), 0x08, fz * inv);
    }

    botw::GuestLocal<sead::Vector3f> cross_out;
    botw::GuestLocal<be<f32>> angle_out;
    botw::abi::call<void>(0x037cd9b8u, cross_out.ptr(), angle_out.ptr(), fwd_vec.ptr(),
                          detail::fieldPtr(this, 0x24), detail::globalPtr(0x10549de8u));

    const void* const as_vel =
        botw::abi::call<const void*>(0x0370edecu, detail::readPtr(detail::ptrOf(mActor), 0x394));
    const u32 vel0_bits = detail::readField<u32>(as_vel, 0x00);
    const u32 vel1_bits = detail::readField<u32>(as_vel, 0x04);
    const u32 vel2_bits = detail::readField<u32>(as_vel, 0x08);
    const f32 vel1 = std::bit_cast<f32>(vel1_bits);
    const f32 angle = static_cast<f32>(*angle_out);
    const f32 scale = detail::readGlobal<f32>(0x10087c24u);

    if (angle < std::fabs(vel1)) {
        const u8 null_ch = detail::readGlobal<u8>(kNullCharAddr);
        if (equalsSafeStringAddr(detail::fieldPtr(detail::ptrOf(mActor), 0x04), 0x10087c28u,
                                 null_ch)) {
            return;
        }
        botw::GuestLocal<sead::Vector3f> ang_vel;
        detail::writeField<f32>(ang_vel.ptr(), 0x00, zero_val * scale);
        detail::writeField<f32>(ang_vel.ptr(), 0x04,
                                (angle * static_cast<f32>(cross_out->y)) * scale);
        detail::writeField<u32>(ang_vel.ptr(), 0x08, zero_bits);
        botw::abi::call<void>(0x0344afc8u, act_ctx, ang_vel.ptr());
        botw::abi::call<void>(0x02334c7cu, this);
        detail::setFinished(this);
        return;
    }

    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
        botw::abi::call<void>(0x02334c7cu, this);
        detail::setFinished(this);
        return;
    }

    botw::GuestLocal<sead::Vector3f> ang_vel;
    detail::writeField<f32>(ang_vel.ptr(), 0x00, std::bit_cast<f32>(vel0_bits) * scale);
    detail::writeField<f32>(ang_vel.ptr(), 0x04, vel1 * scale);
    detail::writeField<f32>(ang_vel.ptr(), 0x08, std::bit_cast<f32>(vel2_bits) * scale);
    botw::abi::call<void>(0x0344afc8u, act_ctx, ang_vel.ptr());
#endif
}

void NPCTurnToObject::loadParams_() {
    getDynamicParam(&mObjectId_d, "ObjectId");
    getDynamicParam(&mTurnDirection_d, "TurnDirection");
    getDynamicParam(&mActorName_d, "ActorName");
}

bool NPCTurnToObject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489eb8u, 0x10489eb4u, 0x10087984u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100878fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100878ecu>>(type);
}

void NPCTurnToObject::leave_() { botw::abi::tail_call<void>(0x02334c7cu, this); }

BOTW_EXPORT(0x02334dd4, &NPCTurnToObject::enter_);
BOTW_EXPORT(0x02336038, &NPCTurnToObject::calc_);
BOTW_EXPORT(0x02336474, &NPCTurnToObject::leave_);
BOTW_EXPORT(0x02336478, &NPCTurnToObject::loadParams_);
BOTW_EXPORT(0x023379dc, &NPCTurnToObject::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
