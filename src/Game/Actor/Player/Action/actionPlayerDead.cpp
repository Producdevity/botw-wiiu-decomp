// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDead.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;
constexpr u32 kVec3ZeroAddr = 0x10549dd0u;
constexpr u32 kMaxStrCmpLen = 0x80001u;

struct DeadEffectNode {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mGen{};
    gptr<void> mEmitter{};
    gptr<const be<u32>> mIndexPtr{};
};
BOTW_CHECK_OFFSET(DeadEffectNode, mGen, 0x0c);
BOTW_CHECK_OFFSET(DeadEffectNode, mEmitter, 0x10);
BOTW_CHECK_OFFSET(DeadEffectNode, mIndexPtr, 0x14);

struct DeadSub3a0View {
    BOTW_PAD(0x00, 0x10);
    be<u32> mFlags10{};
};
BOTW_CHECK_OFFSET(DeadSub3a0View, mFlags10, 0x10);

struct DeadBodyView {
    BOTW_PAD(0x00, 0xe8);
    be<u32> mFlagsE8{};
};
BOTW_CHECK_OFFSET(DeadBodyView, mFlagsE8, 0xe8);

struct DeadPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x08);
    gptr<DeadSub3a0View> mSub3a0{};
    BOTW_PAD(0x3a4, 0x844 - 0x3a4);
    be<u32> mFlags844{};
    be<u32> mFlags848{};
    BOTW_PAD(0x84c, 0x8ec - 0x84c);
    be<u32> mField8ec{};
    BOTW_PAD(0x8f0, 0x908 - 0x8f0);
    be<s32> mField908{};
    BOTW_PAD(0x90c, 0x1568 - 0x90c);
    u8 mField1568[0x0c]{};
    BOTW_PAD(0x1574, 0x1d6c - 0x1574);
    gptr<void> mEffectHandle{};
    be<u32> mEffectGen{};
};
BOTW_CHECK_OFFSET(DeadPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(DeadPlayerView, mSub3a0, 0x3a0);
BOTW_CHECK_OFFSET(DeadPlayerView, mFlags844, 0x844);
BOTW_CHECK_OFFSET(DeadPlayerView, mFlags848, 0x848);
BOTW_CHECK_OFFSET(DeadPlayerView, mField8ec, 0x8ec);
BOTW_CHECK_OFFSET(DeadPlayerView, mField908, 0x908);
BOTW_CHECK_OFFSET(DeadPlayerView, mField1568, 0x1568);
BOTW_CHECK_OFFSET(DeadPlayerView, mEffectHandle, 0x1d6c);
BOTW_CHECK_OFFSET(DeadPlayerView, mEffectGen, 0x1d70);

struct DeadPair {
    be<u32> mWord0{};
    be<u32> mWord4{};
};
BOTW_CHECK_SIZE(DeadPair, 0x08);

struct DeadSafeString {
    be<u32> mStrPtr{};
    be<u32> mVtable{};
};
BOTW_CHECK_SIZE(DeadSafeString, 0x08);

struct DeadVec3f {
    be<f32> x{};
    be<f32> y{};
    be<f32> z{};
};
BOTW_CHECK_SIZE(DeadVec3f, 0x0c);

struct DeadMatrix33 {
    be<f32> m[3][3]{};
};
BOTW_CHECK_SIZE(DeadMatrix33, 0x24);

struct DeadMatrix34 {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(DeadMatrix34, 0x30);

f32 invSqrtWithConsts(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(estimate * estimate);
    const f32 est_half = static_cast<f32>(estimate * static_cast<f64>(half));
    return -std::fmaf(est_sq, x, -three) * est_half;
}

bool deadSafeStringsEqual(const void* lhs, const void* rhs) {
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    const auto* lhs_str = detail::readPtr<const u8>(lhs, 0x00);
    detail::vcallAt<void>(rhs, 0x04, 0x1c);
    const auto* rhs_str = detail::readPtr<const u8>(rhs, 0x00);
    if (lhs_str == rhs_str)
        return true;
    const u8 term = detail::readGlobal<u8>(kEmptyCharAddr);
    for (u32 i = 0; i < kMaxStrCmpLen; ++i) {
        const u8 lc = lhs_str[i];
        const u8 rc = rhs_str[i];
        if (lc != rc)
            return false;
        if (lc == term)
            return true;
    }
    return false;
}

void writeVec3Raw(DeadVec3f* dst, u32 x_bits, u32 y_bits, u32 z_bits) {
    std::memcpy(&dst->x, &x_bits, sizeof(x_bits));
    std::memcpy(&dst->y, &y_bits, sizeof(y_bits));
    std::memcpy(&dst->z, &z_bits, sizeof(z_bits));
}

u32 floatToRawU32(f32 v) {
    u32 bits = 0u;
    std::memcpy(&bits, &v, sizeof(bits));
    return bits;
}

DeadVec3f mulMat33Vec3(const DeadMatrix33& mtx, const DeadVec3f& vec) {
    const f32 vx = static_cast<f32>(vec.x);
    const f32 vy = static_cast<f32>(vec.y);
    const f32 vz = static_cast<f32>(vec.z);
    DeadVec3f out{};
    const f32 rx =
        std::fmaf(static_cast<f32>(mtx.m[0][2]), vz,
                  std::fmaf(static_cast<f32>(mtx.m[0][0]), vx, static_cast<f32>(mtx.m[0][1]) * vy));
    const f32 ry =
        std::fmaf(static_cast<f32>(mtx.m[1][2]), vz,
                  std::fmaf(static_cast<f32>(mtx.m[1][0]), vx, static_cast<f32>(mtx.m[1][1]) * vy));
    const f32 rz =
        std::fmaf(static_cast<f32>(mtx.m[2][2]), vz,
                  std::fmaf(static_cast<f32>(mtx.m[2][0]), vx, static_cast<f32>(mtx.m[2][1]) * vy));
    out.x = rx;
    out.y = ry;
    out.z = rz;
    return out;
}

void applyDeadBodyMode(void* actor, const be<f32>* ragdoll_time_ptr, DeadBodyView* body) {
    if (detail::vcallAt<u32>(actor, 0xe8, 0x6f4) != 0u) {
        void* cam = detail::vcallAt<void*>(actor, 0xe8, 0x83c);
        const f32 ragdoll_time = static_cast<f32>(*ragdoll_time_ptr);
        botw::abi::call<void>(0x0335d3dcu, cam, 1u, ragdoll_time);
    } else if (detail::vcallAt<u32>(actor, 0xe8, 0x6ec) != 0u) {
        const u32 flag = (botw::abi::call<u32>(0x02d82148u, actor) ^ 1u) & 0xffu;
        void* cam = detail::vcallAt<void*>(actor, 0xe8, 0x83c);
        const f32 ragdoll_time = static_cast<f32>(*ragdoll_time_ptr);
        botw::abi::call<void>(0x0335d338u, cam, flag, 1u, ragdoll_time);
    } else {
        const u32 flag = (botw::abi::call<u32>(0x02d82148u, actor) ^ 1u) & 0xffu;
        void* cam = detail::vcallAt<void*>(actor, 0xe8, 0x83c);
        const f32 ragdoll_time = static_cast<f32>(*ragdoll_time_ptr);
        botw::abi::call<void>(0x0335d338u, cam, flag, 0u, ragdoll_time);
    }
    botw::GuestLocal<be<u32>> mode(0u);
    botw::abi::call<void>(0x0344ba94u, body, mode.ptr());
}

void releaseDeadEffectAt(void* player, s32 handle_offset) {
    auto* eff = detail::readPtr<DeadEffectNode>(player, handle_offset);
    const u32 gen = detail::readField<u32>(player, handle_offset + 4);
    if (eff == nullptr || static_cast<u32>(eff->mGen) != gen)
        return;
    void* emitter = detail::ptrOf(eff->mEmitter);
    const void* fmt = detail::globalPtr(0x101cbc98u);
    botw::abi::call<void>(0x03b9f470u, emitter, fmt,
                          static_cast<u32>(*detail::ptrOf(eff->mIndexPtr)));
    auto* eff2 = detail::readPtr<DeadEffectNode>(player, handle_offset);
    botw::abi::call<void>(0x03ba12a8u, emitter, eff2, fmt,
                          static_cast<u32>(*detail::ptrOf(eff2->mIndexPtr)));
    botw::abi::call<void>(0x03b95ad8u, detail::readPtr(player, handle_offset), -1);
}

bool deadCurAsMatches(void* player, u32 str_addr) {
    const void* cur_as =
        botw::abi::call<const void*>(0x0370e458u, detail::readPtr(player, 0x394), 0u, 0u);
    botw::GuestLocal<DeadSafeString> expected{};
    expected->mStrPtr = str_addr;
    expected->mVtable = kSafeStringVtable;
    return deadSafeStringsEqual(cur_as, expected.ptr());
}

void releaseDeadEffect(DeadPlayerView* player) { releaseDeadEffectAt(player, 0x1d6c); }

} // namespace

void PlayerDead::enter_(ksys::act::ai::InlineParamPack* params) {
    void* player = detail::ptrOf(mActor);
    const u32 flag_5d4 = detail::vcallAt<u32>(player, 0xe8, 0x5d4);

    player = detail::ptrOf(mActor);
    const u32 bit_8e4 = (detail::readField<u32>(player, 0x8e4) >> 1) & 1u;
    const u32 flag_5e4 = detail::vcallAt<u32>(player, 0xe8, 0x5e4);

    player = detail::ptrOf(mActor);
    const u8 mode_4 = static_cast<u8>(detail::vcallAt<u32>(player, 0xe8, 0x4bc, 4u) & 0xffu);
    detail::writeField<u8>(player, 0x12aa, mode_4);

    botw::abi::call<void>(0x02c64378u, this, params);

    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 0x80000000u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e0, detail::readField<u32>(player, 0x8e0) | 0x00000100u);
    if (flag_5e4 != 0u) {
        player = detail::ptrOf(mActor);
        detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 0x00000400u);
    }

    auto* body = botw::abi::call<DeadBodyView*>(0x037966a8u, detail::ptrOf(mActor));
    const u32 flag_2148 = botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor));
    const u32 f_zero_bits = detail::readGlobal<u32>(0x101cbe90u);
    const void* zero_vec = detail::globalPtr(kVec3ZeroAddr);

    if (flag_2148 != 0u) {
        player = detail::ptrOf(mActor);
        detail::writeField<u32>(player, 0x1ae8, f_zero_bits);
        detail::writeField<u32>(player, 0x1ae4, f_zero_bits);
        if (body != nullptr)
            botw::abi::call<void>(0x0344ae90u, body, zero_vec);
    }
    if (body != nullptr) {
        const f32 scale = detail::readGlobal<f32>(0x101cbe94u);
        botw::GuestLocal<DeadVec3f> scaled_zero{};
        scaled_zero->x = detail::readField<f32>(zero_vec, 0x00) * scale;
        scaled_zero->y = detail::readField<f32>(zero_vec, 0x04) * scale;
        scaled_zero->z = detail::readField<f32>(zero_vec, 0x08) * scale;
        botw::abi::call<void>(0x0344f600u, body, scaled_zero.ptr());
    }

    player = detail::ptrOf(mActor);
    detail::writeField<u8>(player, 0x12a9, 0u);
    player = detail::ptrOf(mActor);
    detail::writeField<u8>(player, 0x12ab, 0u);

    botw::GuestLocal<DeadVec3f> offset_vec{};
    writeVec3Raw(offset_vec.ptr(), f_zero_bits, detail::readGlobal<u32>(0x101cbe98u), f_zero_bits);
    botw::abi::call<void>(0x02d68cecu, detail::ptrOf(mActor), offset_vec.ptr(),
                          detail::readGlobal<f32>(0x101cbe9cu));

    releaseDeadEffectAt(detail::ptrOf(mActor), 0x1d44);

    const u16 actor_kind =
        static_cast<u16>(botw::abi::call<u32>(0x02b72c30u, detail::ptrOf(mActor)) & 0xffffu);
    if (actor_kind == 0xbu && detail::readField<s32>(detail::ptrOf(mActor), 0x908) == 0) {
        botw::abi::call<void>(0x0359baa8u, detail::ptrOf(mActor), detail::globalPtr(0x101cbea4u),
                              0u);
    }

    if (!deadCurAsMatches(detail::ptrOf(mActor), 0x101cbed8u)) {
        const bool is_special =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x4bc, 3u) != 0u ||
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x4bc, 4u) != 0u ||
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x5e4) != 0u ||
            (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u &&
             (flag_5d4 | bit_8e4) != 0u) ||
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c) != 0u;
        if (is_special) {
            if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x6ec) != 0u) {
                if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x4bc, 3u) != 0u ||
                    detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x4bc, 4u) != 0u) {
                    detail::writeField<u8>(detail::ptrOf(mActor), 0x12ab, 1u);
                    return;
                }
                const u32 cam_fn = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x6f4) != 0u
                                       ? 0x0335d2e0u
                                       : 0x0335d288u;
                void* cam = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
                botw::abi::call<void>(cam_fn, cam, 1u);
                return;
            }
            void* cam = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
            botw::abi::call<void>(0x0335d288u, cam, 0u);
            return;
        }
    }

    const f32 blend_time = detail::readGlobal<f32>(0x101cbea0u);
    if (actor_kind == 0xbu && detail::readField<s32>(detail::ptrOf(mActor), 0x908) == 0) {
        static constexpr std::array<u32, 5> kMountedAsNames = {
            0x101cbeb4u, 0x101cbee8u, 0x101cbef8u, 0x101cbeccu, 0x101cbf08u,
        };
        for (u32 str_addr : kMountedAsNames) {
            if (deadCurAsMatches(detail::ptrOf(mActor), str_addr)) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101cbeacu), 1u, blend_time);
                return;
            }
        }
        return;
    }

    void* cam = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
    if (((detail::readField<u32>(cam, 0xb0) >> 9) & 1u) != 0u)
        return;

    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x6ec) == 0u) {
        void* cam_dst = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
        const f32 ragdoll_time = static_cast<f32>(*detail::ptrOf(mRagdollChangeTime_s));
        botw::abi::call<void>(0x0335d338u, cam_dst, 1u, 0u, ragdoll_time);
    } else if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x6f4) == 0u) {
        void* cam_dst = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
        const f32 ragdoll_time = static_cast<f32>(*detail::ptrOf(mRagdollChangeTime_s));
        botw::abi::call<void>(0x0335d338u, cam_dst, 1u, 1u, ragdoll_time);
    } else {
        void* cam_dst = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
        const f32 ragdoll_time = static_cast<f32>(*detail::ptrOf(mRagdollChangeTime_s));
        botw::abi::call<void>(0x0335d3dcu, cam_dst, 1u, ragdoll_time);
    }

    if (body != nullptr) {
        botw::GuestLocal<be<u32>> mode(0u);
        botw::abi::call<void>(0x0344ba94u, body, mode.ptr());
    }
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101cbec0u), 1u,
                          blend_time);
}

void PlayerDead::calc_() {
    auto* body = botw::abi::call<DeadBodyView*>(0x037966a8u, detail::ptrOf(mActor));
    if (body == nullptr)
        return;

    void* player = detail::ptrOf(mActor);
    const f32 add_time = detail::readGlobal<f32>(0x101e5f9cu);
    const f32 cur_time = detail::readField<f32>(player, 0x123c);
    const f32 limit_time = detail::readField<f32>(player, 0x1afc);
    if (static_cast<f32>(cur_time + add_time) < limit_time &&
        detail::readField<u8>(body, 0x159) == 2u) {
        body->mFlagsE8 = static_cast<u32>(body->mFlagsE8) & ~0x8u;
    }

    const u32 f_zero_bits = detail::readGlobal<u32>(0x101cbe90u);
    const f32 f_zero = detail::bitsToFloat(f_zero_bits);
    const f32 f_blend = detail::readGlobal<f32>(0x101cbea0u);
    const u32 mode_4bc = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x4bc, 3u);

    if (mode_4bc != 0u) {
        player = detail::ptrOf(mActor);
        detail::writeField<u32>(player, 0x1ea0, f_zero_bits);
        const u32 flag_2f64 = botw::abi::call<u32>(0x02d32f64u, detail::ptrOf(mActor));
        player = detail::ptrOf(mActor);
        if (flag_2f64 == 0u && detail::readField<u8>(player, 0x12ab) == 0u) {
            detail::writeField<u32>(player, 0x1ae8, f_zero_bits);
            detail::writeField<u32>(player, 0x1ae4, f_zero_bits);
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        } else if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
            player = detail::ptrOf(mActor);
            if ((detail::readField<u32>(player, 0x8f0) & 1u) == 0u) {
                detail::vcallWithThis<void>(player, 0x1e88, 0x6c, detail::addOffset(player, 0x1e7c),
                                            3u);
                player = detail::ptrOf(mActor);
                detail::writeField<u32>(player, 0x8dc,
                                        detail::readField<u32>(player, 0x8dc) | 0x00080000u);
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101cbf40u), 1u, f_blend);
                applyDeadBodyMode(detail::ptrOf(mActor), detail::ptrOf(mRagdollChangeTime_s), body);
            }
        }
    } else {
        player = detail::ptrOf(mActor);
        bool run_water_check = true;
        if (detail::readField<s32>(player, 0x908) == 0) {
            const void* cur_as =
                botw::abi::call<const void*>(0x0370e458u, detail::readPtr(player, 0x394), 0u, 0u);
            botw::GuestLocal<DeadSafeString> str_bf30{};
            str_bf30->mStrPtr = 0x101cbf30u;
            str_bf30->mVtable = kSafeStringVtable;
            if (deadSafeStringsEqual(cur_as, str_bf30.ptr())) {
                run_water_check = false;
                if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
                    void* cam = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
                    const f32 ragdoll_time = static_cast<f32>(*detail::ptrOf(mRagdollChangeTime_s));
                    botw::abi::call<void>(0x0335d338u, cam, 1u, 0u, ragdoll_time);
                    botw::GuestLocal<be<u32>> mode(0u);
                    botw::abi::call<void>(0x0344ba94u, body, mode.ptr());
                    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                          detail::globalPtr(0x101cbf40u), 1u, f_blend);
                }
            }
        }

        if (run_water_check && botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
            void* cam = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
            if (((detail::readField<u32>(cam, 0xb0) >> 8) & 1u) != 0u) {
                if (botw::abi::call<u32>(0x02d7e39cu, detail::ptrOf(mActor)) == 0u) {
                    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                          detail::globalPtr(0x101cbf38u), 1u, f_blend);
                }
                player = detail::ptrOf(mActor);
                const void* cur_as = botw::abi::call<const void*>(
                    0x0370e458u, detail::readPtr(player, 0x394), 0u, 0u);
                botw::GuestLocal<DeadSafeString> str_bf38{};
                str_bf38->mStrPtr = 0x101cbf38u;
                str_bf38->mVtable = kSafeStringVtable;
                if (deadSafeStringsEqual(cur_as, str_bf38.ptr())) {
                    botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));
                    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                }
            }
        }

        player = detail::ptrOf(mActor);
        if (detail::readField<u8>(player, 0x12a9) == 0u) {
            botw::GuestLocal<DeadPair> pair_35{};
            pair_35->mWord0 = detail::readGlobal<u32>(0x101cbc04u);
            pair_35->mWord4 = detail::readGlobal<u32>(0x101cbc08u);
            const u32 trig_35 = botw::abi::call<u32>(0x0370f324u, detail::readPtr(player, 0x394),
                                                     0x23u, 0u, 0u, 0u, pair_35.ptr(), 1u);
            if (trig_35 != 0u) {
                player = detail::ptrOf(mActor);
                if (detail::readField<u8>(player, 0x12aa) != 0u) {
                    if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
                        player = detail::ptrOf(mActor);
                        detail::writeField<u8>(player, 0x12a9, 1u);
                        player = detail::ptrOf(mActor);
                        detail::writeField<u32>(
                            player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 0x00080000u);
                        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                              detail::globalPtr(0x101cbf40u), 1u, f_blend);
                        applyDeadBodyMode(detail::ptrOf(mActor),
                                          detail::ptrOf(mRagdollChangeTime_s), body);
                    }
                } else {
                    const void* cur_as = botw::abi::call<const void*>(
                        0x0370e458u, detail::readPtr(player, 0x394), 0u, 0u);
                    botw::GuestLocal<DeadSafeString> str_bf24{};
                    str_bf24->mStrPtr = 0x101cbf24u;
                    str_bf24->mVtable = kSafeStringVtable;
                    if (deadSafeStringsEqual(cur_as, str_bf24.ptr())) {
                        player = detail::ptrOf(mActor);
                        const f32 cur_val = detail::readField<f32>(player, 0x12fc);
                        const f32 threshold = detail::readGlobal<f32>(0x101cbf14u);
                        if (!(cur_val > threshold)) {
                            detail::writeField<u8>(player, 0x12a9, 1u);
                            player = detail::ptrOf(mActor);
                            detail::writeField<u32>(
                                player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 0x00080000u);
                            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                                  detail::globalPtr(0x101cbf40u), 1u, f_blend);

                            player = detail::ptrOf(mActor);
                            const f32 bx = detail::readField<f32>(body, 0x34);
                            const f32 by = detail::readField<f32>(body, 0x38);
                            const f32 bz = detail::readField<f32>(body, 0x3c);
                            const f32 scale_a = detail::readField<f32>(player, 0x12b8);
                            const f32 scale_b = detail::readField<f32>(player, 0x12bc);

                            botw::GuestLocal<DeadVec3f> vec_a{};
                            writeVec3Raw(vec_a.ptr(), floatToRawU32(bx * scale_a),
                                         floatToRawU32(by * scale_a), floatToRawU32(bz * scale_a));

                            botw::GuestLocal<DeadVec3f> vec_b{};
                            writeVec3Raw(vec_b.ptr(), floatToRawU32(bx * scale_b),
                                         floatToRawU32(by * scale_b), floatToRawU32(bz * scale_b));

                            botw::GuestLocal<DeadVec3f> rot_angles{};
                            writeVec3Raw(rot_angles.ptr(), f_zero_bits,
                                         detail::readGlobal<u32>(0x101cbf18u), f_zero_bits);

                            botw::GuestLocal<DeadMatrix33> rot_mtx{};
                            botw::abi::call<void>(0x020344ecu, rot_mtx.ptr(), rot_angles.ptr());
                            *vec_b = mulMat33Vec3(*rot_mtx, *vec_b);

                            const u32 flag_6ec =
                                detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x6ec);
                            void* cam = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
                            botw::abi::call<void>(0x0335d224u, cam, vec_a.ptr(), vec_b.ptr(),
                                                  flag_6ec);
                        }
                    } else {
                        player = detail::ptrOf(mActor);
                        detail::writeField<u8>(player, 0x12a9, 1u);
                        player = detail::ptrOf(mActor);
                        detail::writeField<u32>(
                            player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 0x00080000u);
                        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                              detail::globalPtr(0x101cbf40u), 1u, f_blend);
                        applyDeadBodyMode(detail::ptrOf(mActor),
                                          detail::ptrOf(mRagdollChangeTime_s), body);
                        if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c) != 0u) {
                            botw::abi::call<void>(0x0330556cu,
                                                  detail::addOffset(detail::ptrOf(mActor), 0x1f74));
                            player = detail::ptrOf(mActor);
                            void* sub3a0 = detail::readPtr(player, 0x3a0);
                            if (sub3a0 != nullptr) {
                                botw::abi::call<void>(0x034c44a4u, sub3a0,
                                                      detail::readField<u32>(sub3a0, 0xd0));
                                botw::abi::call<void>(0x034c44a4u, sub3a0,
                                                      detail::readField<u32>(sub3a0, 0xd4));
                            }
                        }
                    }
                }
            }
        }

        player = detail::ptrOf(mActor);
        void* cam = detail::vcallAt<void*>(player, 0xe8, 0x83c);
        if (detail::readField<u32>(cam, 0x10) != 0u) {
            player = detail::ptrOf(mActor);
            f32 vx = detail::readField<f32>(player, 0x1570);
            f32 vy = detail::readField<f32>(player, 0x1580);
            f32 vz = detail::readField<f32>(player, 0x1590);
            const f32 f_half = detail::readGlobal<f32>(0x101cbf1cu);
            const f32 f_three = detail::readGlobal<f32>(0x101cbf20u);
            const f32 len_sq = std::fmaf(vy, vy, vx * vx) + (vz * vz);
            if (len_sq > f_zero) {
                const f32 inv = invSqrtWithConsts(len_sq, f_half, f_three);
                vx = vx * inv;
                vy = vy * inv;
                vz = vz * inv;
            }
            vy = f_zero;
            const f32 xz_sq = (vx * vx) + (vz * vz);
            if (xz_sq > f_zero) {
                const f32 inv = invSqrtWithConsts(xz_sq, f_half, f_three);
                vx = vx * inv;
                vy = vy * inv;
                vz = vz * inv;
            }
            botw::GuestLocal<DeadVec3f> dir{};
            writeVec3Raw(dir.ptr(), floatToRawU32(vx), floatToRawU32(vy), floatToRawU32(vz));
            if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x6f4) == 0u) {
                botw::abi::call<void>(0x0344b2bcu, body, dir.ptr());
            }
        }
    }

    player = detail::ptrOf(mActor);
    botw::GuestLocal<DeadPair> pair_47{};
    pair_47->mWord0 = detail::readGlobal<u32>(0x101cbbfcu);
    pair_47->mWord4 = detail::readGlobal<u32>(0x101cbc00u);
    const u32 trig_47 = botw::abi::call<u32>(0x0370f324u, detail::readPtr(player, 0x394), 0x47u, 0u,
                                             0u, 0u, pair_47.ptr(), 1u);
    if (trig_47 != 0u) {
        const void* zero_vec = detail::globalPtr(kVec3ZeroAddr);
        player = detail::ptrOf(mActor);
        const void* rhs1 = botw::abi::call<const void*>(0x02d331b4u, player, 1u);
        if (deadSafeStringsEqual(detail::addOffset(player, 0x91c), rhs1)) {
            void* sub314 = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x314);
            botw::abi::call<void>(0x033bd09cu, sub314, 0u, zero_vec, 0u, 0u, 0u, 0u);
        }
        player = detail::ptrOf(mActor);
        if (((detail::readField<u32>(player, 0x83c) >> 3) & 1u) != 0u) {
            void* sub314 = detail::vcallAt<void*>(player, 0xe8, 0x314);
            botw::abi::call<void>(0x033bd09cu, sub314, 1u, zero_vec, 0u, 0u, 0u, 0u);
        }
        player = detail::ptrOf(mActor);
        const void* rhs3 = botw::abi::call<const void*>(0x02d331b4u, player, 3u);
        if (deadSafeStringsEqual(detail::addOffset(player, 0x91c), rhs3)) {
            void* sub314 = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x314);
            botw::abi::call<void>(0x033bd09cu, sub314, 2u, zero_vec, 0u, 0u, 0u, 0u);
        }
    }

    void* mgr_3ac = detail::readGlobalPtr(0x1046d3acu);
    if (mgr_3ac != nullptr) {
        if (mIsFirstCalc != 0u) {
            mIsFirstCalc = 0u;
            return;
        }
        botw::GuestLocal<detail::LocalStorage<0x118u>> link_arg{};
        const void* str_bf4c = detail::globalPtr(0x101cbf4cu);
        botw::abi::call<void>(0x031cf5fcu, link_arg.ptr(), str_bf4c, str_bf4c,
                              detail::globalPtr(0x101cbf2cu));
        botw::GuestLocal<detail::LocalStorage<0x128u>> handle_obj{};
        void* res_obj = botw::abi::call<void*>(0x031e0494u, handle_obj.ptr(), link_arg.ptr(),
                                               detail::ptrOf(mActor));
        botw::abi::call<void>(0x031cb8e0u, mgr_3ac, res_obj);
        botw::abi::call<void>(0x031cf8d0u, detail::addOffset(handle_obj.ptr(), 0x10), 2u);
        botw::abi::call<void>(0x0378da14u, detail::addOffset(handle_obj.ptr(), 0x04));
        botw::abi::call<void>(0x031cf8d0u, link_arg.ptr(), 2u);
    }

    mIsFirstCalc = 0u;
    void* mgr_e650 = detail::readGlobalPtr(0x1047e650u);
    const u32 count = detail::readField<u32>(mgr_e650, 0x14);
    void* slot_ptr = detail::readPtr(mgr_e650, 0x18);
    if (count > 0x4eu)
        slot_ptr = detail::addOffset(slot_ptr, 0x138);
    void* fade_mod = detail::readPtr(slot_ptr, 0x00);

    if (detail::readGlobal<u32>(0x10486f70u) == 0u) {
        detail::writeGlobal<u32>(0x10486f70u, 1u);
        detail::writeGlobal<u32>(0x10486f74u, 0x101cbc5cu);
    }

    const bool is_fade_type =
        fade_mod != nullptr &&
        detail::vcallAt<u32>(fade_mod, 0x0c, 0x14, detail::globalPtr(0x10486f74u)) != 0u;
    const u32 faded = botw::abi::call<u32>(0x03a3e880u, is_fade_type ? fade_mod : nullptr);
    if (faded != 0u) {
        void* body2 = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
        if (body2 != nullptr) {
            botw::abi::call<void>(0x0344ae90u, body2, detail::globalPtr(kVec3ZeroAddr));
            botw::abi::call<void>(0x0344a37cu, body2, f_zero);
        }
    }
}

void PlayerDead::leave_() {
    const f32 f_val = detail::readGlobal<f32>(0x101cbe98u);
    auto* player = reinterpret_cast<DeadPlayerView*>(detail::ptrOf(mActor));
    player->mFlags848 = static_cast<u32>(player->mFlags848) & ~0x00040000u;

    const auto* src_pair = detail::globalPtr<const DeadPair>(0x101cbbf4u);
    static constexpr u32 kSlots[5][2] = {{0u, 0u}, {1u, 0u}, {0u, 1u}, {1u, 1u}, {2u, 0u}};
    for (const auto& s : kSlots) {
        botw::GuestLocal<DeadPair> pair{};
        pair->mWord0 = static_cast<u32>(src_pair->mWord0);
        pair->mWord4 = static_cast<u32>(src_pair->mWord4);
        botw::abi::call<void>(0x0370e720u, detail::ptrOf(player->mSub394), s[0], s[1], pair.ptr(),
                              f_val);
    }

    void* cam = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
    botw::abi::call<void>(0x0335d460u, cam);

    player = reinterpret_cast<DeadPlayerView*>(detail::ptrOf(mActor));
    player->mField908 = -1;

    releaseDeadEffect(player);

    player = reinterpret_cast<DeadPlayerView*>(detail::ptrOf(mActor));
    auto* sub3a0 = detail::ptrOf(player->mSub3a0);
    sub3a0->mFlags10 = static_cast<u32>(sub3a0->mFlags10) & ~0x00020000u;

    botw::GuestLocal<DeadMatrix34> mtx{};
    if (auto* body = botw::abi::call<DeadBodyView*>(0x037966a8u, detail::ptrOf(mActor));
        body != nullptr) {
        if (detail::readGlobal<u8>(0x10463e69u) != 0) {
            botw::abi::call<void>(0x02d6dbf4u, detail::ptrOf(mActor));
            botw::abi::call<void>(0x0344ba50u, body);
            player = reinterpret_cast<DeadPlayerView*>(detail::ptrOf(mActor));
            player->mField8ec = 0u;
        }
        botw::abi::call<void>(0x0344e6a0u, body, mtx.ptr());
        botw::abi::call<void>(0x0344a37cu, body, f_val);
        body->mFlagsE8 = static_cast<u32>(body->mFlagsE8) | 0x8u;
        botw::abi::call<void>(0x0344bafcu, body);
        player = reinterpret_cast<DeadPlayerView*>(detail::ptrOf(mActor));
        player->mFlags844 = static_cast<u32>(player->mFlags844) & ~0x00400000u;
    }
    player = reinterpret_cast<DeadPlayerView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x03c6fe5cu, mtx.ptr(), player->mField1568);

    detail::writeGlobal<u8>(0x10463e6cu, 0);
    player = reinterpret_cast<DeadPlayerView*>(detail::ptrOf(mActor));
    releaseDeadEffect(player);
    botw::abi::call<void>(0x02e175a4u, 0u, 0u);
}

void PlayerDead::loadParams_() { getStaticParam(&mRagdollChangeTime_s, "RagdollChangeTime"); }

bool PlayerDead::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048feb4u, 0x10490f30u, 0x101cbc7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cbc6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cbc2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cbc1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cbc0cu>>(type);
}

bool PlayerDead::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c78304, &PlayerDead::enter_);
BOTW_EXPORT(0x02c78d08, &PlayerDead::calc_);
BOTW_EXPORT(0x02c79c38, &PlayerDead::leave_);
BOTW_EXPORT(0x02c7ab28, &PlayerDead::isChangeable);
BOTW_EXPORT(0x02c79f0c, &PlayerDead::loadParams_);

BOTW_EXPORT(0x02c7a994, &PlayerDead::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c7aad4, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
