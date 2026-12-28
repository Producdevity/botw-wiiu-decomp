// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHorseGetOff.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct HorseGetOffSub4FCView {
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(HorseGetOffSub4FCView, mFlags, 0x0);

struct HorseGetOffSub3A0View {
    BOTW_PAD(0x00, 0xd8);
    gptr<void> mWorldMgr{};
};
BOTW_CHECK_OFFSET(HorseGetOffSub3A0View, mWorldMgr, 0xd8);

struct HorseGetOffPlayerView {
    BOTW_PAD(0x00, 0xfc);
    be<u32> mFieldFC{};
    BOTW_PAD(0x100, 0x25c - 0x100);
    std::array<be<f32>, 3> mVec25C{};
    BOTW_PAD(0x268, 0x394 - 0x268);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x3a0 - 0x398);
    gptr<HorseGetOffSub3A0View> mSub3A0{};
    BOTW_PAD(0x3a4, 0x4fc - 0x3a4);
    gptr<HorseGetOffSub4FCView> mSub4FC{};
    BOTW_PAD(0x500, 0x840 - 0x500);
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0x854 - 0x844);
    be<u32> mFlags854{};
    BOTW_PAD(0x858, 0x8dc - 0x858);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x1238 - 0x8e0);
    std::array<be<u32>, 3> mPos1238{};
    BOTW_PAD(0x1244, 0x12a9 - 0x1244);
    be<u8> mStateFlagB{};
    BOTW_PAD(0x12aa, 0x12fc - 0x12aa);
    be<f32> mTimerA{};
    be<f32> mTimerB{};
    be<f32> mTimerC{};
    BOTW_PAD(0x1308, 0x1568 - 0x1308);
    std::array<be<f32>, 12> mMtx1568{};
    BOTW_PAD(0x1598, 0x1f74 - 0x1598);
    u8 mSub1F74[0x18]{};
    be<u16> mFlags1F8C{};
};
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mFieldFC, 0xfc);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mVec25C, 0x25c);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mSub3A0, 0x3a0);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mSub4FC, 0x4fc);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mFlags840, 0x840);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mFlags854, 0x854);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mPos1238, 0x1238);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mStateFlagB, 0x12a9);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mTimerA, 0x12fc);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mTimerB, 0x1300);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mTimerC, 0x1304);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mMtx1568, 0x1568);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mSub1F74, 0x1f74);
BOTW_CHECK_OFFSET(HorseGetOffPlayerView, mFlags1F8C, 0x1f8c);

struct HorseGetOffMaskPair {
    be<u32> mSet{};
    be<u32> mClear{};
};
BOTW_CHECK_SIZE(HorseGetOffMaskPair, 0x8);

struct HorseGetOffMaskFilter {
    std::array<HorseGetOffMaskPair, 2> mPairs{};
    gptr<const void> mVtable{};
};
BOTW_CHECK_SIZE(HorseGetOffMaskFilter, 0x14);
BOTW_CHECK_OFFSET(HorseGetOffMaskFilter, mVtable, 0x10);

struct HorseGetOffContactIter {
    BOTW_PAD(0x00, 0x10);
    gptr<const void> mVtable{};
};
BOTW_CHECK_SIZE(HorseGetOffContactIter, 0x14);
BOTW_CHECK_OFFSET(HorseGetOffContactIter, mVtable, 0x10);

struct HorseGetOffVec3Bits {
    be<u32> x{};
    be<u32> y{};
    be<u32> z{};
};
BOTW_CHECK_SIZE(HorseGetOffVec3Bits, 0xc);

f32 bitsToF32(u32 bits) { return std::bit_cast<f32>(bits); }

u32 f32ToBits(f32 val) { return std::bit_cast<u32>(val); }

f32 horseGetOffInvSqrt(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estimate_squared = static_cast<f32>(estimate * estimate);
    const f32 half_estimate = static_cast<f32>(estimate * 0.5);
    return -std::fmaf(estimate_squared, x, -3.0f) * half_estimate;
}

bool isFinishedFlagClear(const HorseGetOffPlayerView* player) {
    if (static_cast<u32>(player->mFieldFC) != 0u)
        return false;
    const auto* sub = detail::ptrOf(player->mSub4FC);
    return sub == nullptr || (static_cast<u32>(sub->mFlags) & 0x00020000u) == 0u;
}

bool safeStringsEqual(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    const char* a = detail::ptrOf(lhs->mStringTop);
    detail::vcallAt<void>(rhs, 0x04, 0x1c);
    const char* b = detail::ptrOf(rhs->mStringTop);
    if (a == b)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

void copyRawVec3(HorseGetOffVec3Bits* dst, const be<u32>* src) {
    std::array<u8, 4> x{};
    std::array<u8, 4> y{};
    std::array<u8, 4> z{};
    std::memcpy(x.data(), src + 0, sizeof(x));
    std::memcpy(y.data(), src + 1, sizeof(y));
    std::memcpy(z.data(), src + 2, sizeof(z));
    std::memcpy(&dst->x, x.data(), sizeof(x));
    std::memcpy(&dst->y, y.data(), sizeof(y));
    std::memcpy(&dst->z, z.data(), sizeof(z));
}

void copyRawVec3(std::array<be<f32>, 3>& dst, const std::array<be<f32>, 3>& src) {
    std::array<u8, 4> x{};
    std::array<u8, 4> y{};
    std::array<u8, 4> z{};
    std::memcpy(x.data(), &src[0], sizeof(x));
    std::memcpy(y.data(), &src[1], sizeof(y));
    std::memcpy(z.data(), &src[2], sizeof(z));
    std::memcpy(&dst[0], x.data(), sizeof(x));
    std::memcpy(&dst[1], y.data(), sizeof(y));
    std::memcpy(&dst[2], z.data(), sizeof(z));
}

} // namespace

void PlayerHorseGetOff::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x00200002u;
    player->mFlags840 = static_cast<u32>(player->mFlags840) | 2u;
    botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
    const f32 blend = detail::readGlobal<f32>(0x101d0fbcu);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d0fc4u), 1u,
                          blend);
    if (void* obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); obj != nullptr) {
        botw::GuestLocal<be<u32>> flag;
        *flag = 3u;
        botw::abi::call<void>(0x0344a898u, obj, flag.ptr());
    }
    mGetOffState = 0u;
    player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
    player->mStateFlagB = 1;
    const f32 val = detail::readGlobal<f32>(0x101d0fc0u);
    player->mTimerC = blend;
    player->mTimerB = val;
    player->mTimerA = val;
}

void PlayerHorseGetOff::calc_() {
    auto* player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
    const u32 state = static_cast<u32>(mGetOffState) + 1u;
    mGetOffState = state;
    if (state == 2u) {
        void* vel = botw::abi::call<void*>(0x0370eda4u, detail::ptrOf(player->mSub394));
        const f32 mag = botw::abi::call<f32>(0x03c6fcf0u, vel);
        player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
        if (std::fabs(mag) > detail::readGlobal<f32>(0x101d0fd4u)) {
            player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x00800000u;
        } else {
            player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x00400000u;
        }
    }

    const f32 blend = detail::readGlobal<f32>(0x101d0fbcu);
    player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
    if ((static_cast<u16>(player->mFlags1F8C) & 1u) != 0u) {
        botw::GuestLocal<std::array<be<u32>, 2>> tag_a;
        (*tag_a)[0] = detail::readGlobal<u32>(0x101d0f54u);
        (*tag_a)[1] = detail::readGlobal<u32>(0x101d0f58u);
        if (botw::abi::call<u32>(0x0370f324u, detail::ptrOf(player->mSub394), 0x26u, 0u, 0u, 0u,
                                 tag_a.ptr(), 1u) != 0u) {
            player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
            botw::GuestLocal<std::array<be<u32>, 2>> tag_b;
            (*tag_b)[0] = detail::readGlobal<u32>(0x101d0f54u);
            (*tag_b)[1] = detail::readGlobal<u32>(0x101d0f58u);
            if (botw::abi::call<u32>(0x0370f324u, detail::ptrOf(player->mSub394), 0x27u, 0u, 0u, 0u,
                                     tag_b.ptr(), 1u) != 0u) {
                player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
                botw::abi::call<void>(0x0330556cu, player->mSub1F74);

                player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
                botw::GuestLocal<std::array<be<u32>, 2>> anim_key;
                (*anim_key)[0] = detail::readGlobal<u32>(0x101d0f4cu);
                (*anim_key)[1] = detail::readGlobal<u32>(0x101d0f50u);
                const f32 base_angle = botw::abi::call<f32>(
                    0x03712cfcu, detail::ptrOf(player->mSub394), 0u, 0u, anim_key.ptr());

                const f32 k_zero = detail::readGlobal<f32>(0x101d0f44u);
                player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
                botw::GuestLocal<std::array<be<f32>, 12>> mtx_a;
                botw::abi::call<void>(0x03712e18u, detail::ptrOf(player->mSub394), mtx_a.ptr(), 0u,
                                      k_zero);
                const f32 pos_a_x = static_cast<f32>((*mtx_a)[3]);
                const f32 pos_a_y = static_cast<f32>((*mtx_a)[7]);
                const f32 pos_a_z = static_cast<f32>((*mtx_a)[11]);

                const f32 next_angle = base_angle + detail::readGlobal<f32>(0x101d0f3cu);
                player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
                botw::GuestLocal<std::array<be<f32>, 12>> mtx_b;
                botw::abi::call<void>(0x03712e18u, detail::ptrOf(player->mSub394), mtx_b.ptr(), 0u,
                                      next_angle);
                botw::GuestLocal<std::array<be<f32>, 3>> delta_pos;
                (*delta_pos)[0] = static_cast<f32>((*mtx_b)[3]) - pos_a_x;
                (*delta_pos)[1] = static_cast<f32>((*mtx_b)[7]) - pos_a_y;
                (*delta_pos)[2] = static_cast<f32>((*mtx_b)[11]) - pos_a_z;

                player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
                f32 dir_x = static_cast<f32>(player->mMtx1568[2]);
                const f32 dir_y = static_cast<f32>(player->mMtx1568[6]);
                f32 dir_z = static_cast<f32>(player->mMtx1568[10]);
                const f32 dir_sq = std::fmaf(dir_z, dir_z, std::fmaf(dir_x, dir_x, dir_y * dir_y));
                if (dir_sq > k_zero) {
                    const f32 inv = horseGetOffInvSqrt(dir_sq);
                    dir_x *= inv;
                    dir_z *= inv;
                }
                const f32 yaw = botw::abi::call<f32>(0x04210e90u, dir_x, dir_z);
                botw::abi::call<void>(0x037ce568u, delta_pos.ptr(), yaw);

                void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
                if (phys != nullptr) {
                    botw::abi::call<void>(0x0344a064u, phys);
                    player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
                    const f32 base_x = bitsToF32(static_cast<u32>(player->mPos1238[0]));
                    const f32 base_y = bitsToF32(static_cast<u32>(player->mPos1238[1]));
                    const f32 base_z = bitsToF32(static_cast<u32>(player->mPos1238[2]));
                    const f32 side_scale = detail::readGlobal<f32>(0x101d0f38u);
                    botw::GuestLocal<std::array<be<f32>, 3>> target_pos;
                    (*target_pos)[0] = (base_x + static_cast<f32>((*delta_pos)[0])) +
                                       static_cast<f32>(player->mVec25C[0]) * side_scale;
                    (*target_pos)[1] = (base_y + static_cast<f32>((*delta_pos)[1])) +
                                       static_cast<f32>(player->mVec25C[1]) * side_scale;
                    const f32 side_z = static_cast<f32>(player->mVec25C[2]);
                    (*target_pos)[2] =
                        (base_z + static_cast<f32>((*delta_pos)[2])) + (side_z + side_z);

                    botw::GuestLocal<be<f32>> radius_val(detail::readGlobal<f32>(0x101d0fd8u));
                    botw::abi::call<void>(0x0344ec58u, phys, radius_val.ptr(), 0u);
                    const f32 radius =
                        static_cast<f32>(*radius_val) * detail::readGlobal<f32>(0x101d0fdcu);
                    *radius_val = radius;

                    player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
                    void* world_mgr = detail::ptrOf(detail::ptrOf(player->mSub3A0)->mWorldMgr);
                    botw::GuestLocal<be<u32>> query_type(3u);
                    botw::GuestLocal<be<u32>> query_sub_type(0u);
                    botw::GuestLocal<std::array<be<f32>, 3>> shape_offset;
                    (*shape_offset)[0] = k_zero;
                    (*shape_offset)[1] = radius;
                    (*shape_offset)[2] = k_zero;
                    botw::GuestLocal<std::array<u8, 0x48>> query;
                    botw::abi::call<void>(
                        0x034d1b60u, query.ptr(), query_type.ptr(), query_sub_type.ptr(), world_mgr,
                        0x80u, 0u, shape_offset.ptr(), detail::globalPtr(0x10549fecu), 0u, radius);

                    bool hit_obstacle = false;
                    void* query_sub = detail::readPtr(query.ptr(), 0x04);
                    if (query_sub != nullptr) {
                        botw::GuestLocal<HorseGetOffMaskFilter> filter;
                        filter->mVtable = detail::globalPtr<const void>(0x101d0f8cu);
                        botw::abi::call<void>(0x04211384u, filter.ptr(), 0x10u);
                        botw::abi::call<void>(0x0420cbd8u, filter.ptr(), 2u, 8u, 0x02c9c760u);

                        static constexpr std::array<u32, 5> kLayers = {8u, 9u, 2u, 12u, 7u};
                        for (u32 layer : kLayers) {
                            botw::GuestLocal<be<u32>> layer_a(layer);
                            const u32 word_idx = botw::abi::call<u32>(0x0332ebe4u, layer_a.ptr());
                            botw::GuestLocal<be<u32>> layer_b(layer);
                            const u32 bit = botw::abi::call<u32>(0x0332ec0cu, layer_b.ptr());
                            const u32 idx = word_idx < 2u ? word_idx : 0u;
                            filter->mPairs[idx].mSet =
                                static_cast<u32>(filter->mPairs[idx].mSet) | bit;
                        }
                        for (u32 i = 0u; i < 2u; ++i) {
                            const s32 set_off = 0x0c + static_cast<s32>(i * 4u);
                            const s32 clr_off = 0x14 + static_cast<s32>(i * 4u);
                            detail::writeField<u32>(query_sub, set_off,
                                                    static_cast<u32>(filter->mPairs[i].mSet));
                            detail::writeField<u32>(query_sub, clr_off,
                                                    static_cast<u32>(filter->mPairs[i].mClear));
                        }

                        player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
                        const f32 back_scale = detail::readGlobal<f32>(0x101d0fe0u);
                        const f32 back_x = static_cast<f32>(player->mMtx1568[1]) * back_scale;
                        const f32 back_y = static_cast<f32>(player->mMtx1568[5]) * back_scale;
                        const f32 back_z = static_cast<f32>(player->mMtx1568[9]) * back_scale;
                        botw::GuestLocal<std::array<be<f32>, 3>> cast_start;
                        (*cast_start)[0] =
                            bitsToF32(static_cast<u32>(player->mPos1238[0])) - back_x;
                        (*cast_start)[1] =
                            bitsToF32(static_cast<u32>(player->mPos1238[1])) - back_y;
                        (*cast_start)[2] =
                            bitsToF32(static_cast<u32>(player->mPos1238[2])) - back_z;

                        f32 seg_x =
                            static_cast<f32>((*target_pos)[0]) - static_cast<f32>((*cast_start)[0]);
                        f32 seg_y =
                            static_cast<f32>((*target_pos)[1]) - static_cast<f32>((*cast_start)[1]);
                        f32 seg_z =
                            static_cast<f32>((*target_pos)[2]) - static_cast<f32>((*cast_start)[2]);
                        const f32 seg_sq =
                            std::fmaf(seg_z, seg_z, std::fmaf(seg_x, seg_x, seg_y * seg_y));
                        if (seg_sq > k_zero) {
                            const f32 inv = horseGetOffInvSqrt(seg_sq);
                            seg_x *= inv;
                            seg_y *= inv;
                            seg_z *= inv;
                        }
                        const f32 cast_scale = detail::readGlobal<f32>(0x101d0fe4u);
                        botw::GuestLocal<std::array<be<f32>, 3>> cast_end;
                        (*cast_end)[0] =
                            static_cast<f32>((*cast_start)[0]) + (seg_x * radius) * cast_scale;
                        (*cast_end)[1] =
                            static_cast<f32>((*cast_start)[1]) + (seg_y * radius) * cast_scale;
                        (*cast_end)[2] =
                            static_cast<f32>((*cast_start)[2]) + (seg_z * radius) * cast_scale;

                        botw::abi::call<void>(0x034d0170u, query.ptr(), cast_end.ptr(),
                                              cast_start.ptr());
                        if (detail::vcallAt<u32>(query.ptr(), 0x3c, 0x1c, 1u) != 0u) {
                            hit_obstacle = true;
                            const u32 list = detail::readField<u32>(query_sub, 0x08);
                            void* point_buf = detail::fieldPtr(query_sub, 0x34);
                            botw::GuestLocal<HorseGetOffContactIter> iter;
                            botw::abi::call<void>(0x034cefacu, iter.ptr(), point_buf, list);
                            iter->mVtable = detail::globalPtr<const void>(0x102ccd20u);

                            botw::GuestLocal<std::array<be<f32>, 3>> hit_pos;
                            botw::abi::call<void>(0x034c991cu, iter.ptr(), hit_pos.ptr(),
                                                  query.ptr());
                            copyRawVec3(*target_pos, *hit_pos);

                            player =
                                reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
                            void* ray_world =
                                detail::ptrOf(detail::ptrOf(player->mSub3A0)->mWorldMgr);
                            botw::GuestLocal<be<u32>> ray_param(0u);
                            botw::GuestLocal<std::array<u8, 0x98>> ray_query;
                            botw::abi::call<void>(0x034cc1f8u, ray_query.ptr(), ray_world,
                                                  ray_param.ptr());
                            botw::abi::call<void>(0x034c9c70u, ray_query.ptr(), filter.ptr());

                            const f32 ray_len = detail::readGlobal<f32>(0x101d0fe8u);
                            botw::GuestLocal<std::array<be<f32>, 3>> ray_delta;
                            (*ray_delta)[0] = detail::readGlobal<f32>(0x10549de8u) * ray_len;
                            (*ray_delta)[1] = detail::readGlobal<f32>(0x10549decu) * ray_len;
                            (*ray_delta)[2] = detail::readGlobal<f32>(0x10549df0u) * ray_len;
                            botw::abi::call<void>(0x034c9e1cu, ray_query.ptr(), hit_pos.ptr(),
                                                  ray_delta.ptr());
                            botw::abi::call<void>(0x034cc2ccu, ray_query.ptr(), 0u);
                            if (detail::readField<u8>(ray_query.ptr(), 0x20) != 0u) {
                                player =
                                    reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
                                botw::GuestLocal<HorseGetOffVec3Bits> fallback_start;
                                copyRawVec3(fallback_start.ptr(), player->mPos1238.data());
                                botw::GuestLocal<HorseGetOffVec3Bits> fallback_end;
                                fallback_end->x = static_cast<u32>(fallback_start->x);
                                fallback_end->y = f32ToBits(
                                    bitsToF32(static_cast<u32>(fallback_start->y)) - ray_len);
                                fallback_end->z = static_cast<u32>(fallback_start->z);
                                botw::abi::call<void>(0x034c9df4u, ray_query.ptr(),
                                                      fallback_start.ptr(), fallback_end.ptr());
                                botw::abi::call<void>(0x034cc2ccu, ray_query.ptr(), 0u);
                                if (detail::readField<u8>(ray_query.ptr(), 0x20) != 0u) {
                                    botw::abi::call<void>(0x034c9f68u, ray_query.ptr(),
                                                          target_pos.ptr());
                                } else {
                                    std::array<u8, 4> x{};
                                    std::array<u8, 4> y{};
                                    std::array<u8, 4> z{};
                                    std::memcpy(x.data(), &fallback_end->x, sizeof(x));
                                    std::memcpy(y.data(), &fallback_end->y, sizeof(y));
                                    std::memcpy(z.data(), &fallback_end->z, sizeof(z));
                                    std::memcpy(&(*target_pos)[0], x.data(), sizeof(x));
                                    std::memcpy(&(*target_pos)[1], y.data(), sizeof(y));
                                    std::memcpy(&(*target_pos)[2], z.data(), sizeof(z));
                                }
                            }
                            botw::abi::call<void>(0x034cc278u, ray_query.ptr(), 2u);
                        }
                    }
                    botw::abi::call<void>(0x034d1dd0u, query.ptr(), 2u);

                    botw::abi::call<void>(0x0344b8e4u, phys, target_pos.ptr());
                    if (void* attach = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
                        attach != nullptr) {
                        botw::abi::call<void>(0x0335d6b0u, attach, 1u, target_pos.ptr());
                    }

                    botw::GuestLocal<std::array<be<f32>, 12>> mtx_c;
                    botw::GuestLocal<std::array<be<f32>, 12>> mtx_d;
                    botw::abi::call<void>(0x03c6ff74u, mtx_c.ptr(), mtx_c.ptr());
                    botw::abi::call<void>(0x03c6fe90u, mtx_d.ptr(), mtx_c.ptr(), mtx_d.ptr());

                    player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
                    botw::GuestLocal<std::array<be<f32>, 12>> mtx_e;
                    std::memcpy(mtx_e->data(), player->mMtx1568.data(), sizeof(*mtx_e));
                    botw::abi::call<void>(0x03c6fe90u, mtx_d.ptr(), mtx_e.ptr(), mtx_e.ptr());

                    f32 up_x = static_cast<f32>((*mtx_e)[1]);
                    f32 up_y = static_cast<f32>((*mtx_e)[5]);
                    f32 up_z = static_cast<f32>((*mtx_e)[9]);
                    const f32 up_sq = std::fmaf(up_z, up_z, std::fmaf(up_x, up_x, up_y * up_y));
                    if (up_sq > k_zero) {
                        const f32 inv = horseGetOffInvSqrt(up_sq);
                        up_x *= inv;
                        up_y *= inv;
                        up_z *= inv;
                    }
                    botw::GuestLocal<std::array<be<f32>, 3>> up_axis;
                    (*up_axis)[0] = up_x;
                    (*up_axis)[1] = up_y;
                    (*up_axis)[2] = up_z;
                    botw::GuestLocal<std::array<be<f32>, 9>> rot_mtx;
                    botw::abi::call<void>(0x021f8b1cu, rot_mtx.ptr(), up_axis.ptr(),
                                          detail::globalPtr(0x10549de8u));

                    std::array<f32, 9> rot{};
                    for (size_t i = 0; i < rot.size(); ++i)
                        rot[i] = static_cast<f32>((*rot_mtx)[i]);
                    std::array<f32, 12> src{};
                    for (size_t i = 0; i < src.size(); ++i)
                        src[i] = static_cast<f32>((*mtx_e)[i]);
                    for (size_t row = 0; row < 3; ++row) {
                        const size_t r = row * 3;
                        for (size_t col = 0; col < 4; ++col) {
                            const f32 acc =
                                std::fmaf(rot[r + 2], src[8 + col],
                                          std::fmaf(rot[r + 1], src[4 + col], rot[r] * src[col]));
                            (*mtx_e)[row * 4 + col] = acc;
                        }
                    }

                    player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
                    std::array<u8, 4> pos_x{};
                    std::array<u8, 4> pos_y{};
                    std::array<u8, 4> pos_z{};
                    std::memcpy(pos_x.data(), &player->mPos1238[0], sizeof(pos_x));
                    std::memcpy(pos_y.data(), &player->mPos1238[1], sizeof(pos_y));
                    std::memcpy(pos_z.data(), &player->mPos1238[2], sizeof(pos_z));
                    std::memcpy(&(*mtx_e)[3], pos_x.data(), sizeof(pos_x));
                    std::memcpy(&(*mtx_e)[7], pos_y.data(), sizeof(pos_y));
                    std::memcpy(&(*mtx_e)[11], pos_z.data(), sizeof(pos_z));
                    botw::abi::call<void>(0x03c6fe5cu, mtx_e.ptr(), player->mMtx1568.data());
                    botw::abi::call<void>(0x0344b1dcu, phys, mtx_e.ptr());

                    player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
                    if ((static_cast<u32>(player->mFlags8dc) & 0x00400000u) != 0u) {
                        player->mFlags854 = static_cast<u32>(player->mFlags854) | 0x80000000u;
                        player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
                        player->mFlags854 = static_cast<u32>(player->mFlags854) | 0x40000000u;
                        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                              detail::globalPtr(0x101d0ff0u), 1u, blend);

                        const f32 side_fall = -static_cast<f32>(*detail::ptrOf(mSideFallSpeed_s));
                        botw::GuestLocal<std::array<be<f32>, 3>> fall_vel;
                        if (!hit_obstacle) {
                            (*fall_vel)[0] = k_zero;
                            (*fall_vel)[1] = side_fall;
                            (*fall_vel)[2] = k_zero;
                        } else {
                            (*fall_vel)[0] = k_zero;
                            (*fall_vel)[1] = k_zero;
                            (*fall_vel)[2] = k_zero;
                        }
                        botw::abi::call<void>(0x0344ae90u, phys, fall_vel.ptr());

                        player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
                        if (isFinishedFlagClear(player))
                            detail::setFinished(this);
                    }
                }
            }
        }
    } else {
        if ((static_cast<u32>(player->mFlags8dc) & 0x00400000u) != 0u) {
            botw::abi::call<void>(0x02d6b514u, player);
        } else {
            botw::abi::call<void>(0x02d7af44u, player, detail::globalPtr(0x10549dd0u));
        }
    }

    player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
    if (isFinishedFlagClear(player)) {
        if (botw::abi::call<u32>(0x0370e3bcu, detail::ptrOf(player->mSub394), 0u, 0u) != 0u)
            detail::setFinished(this);
        return;
    }

    botw::GuestLocal<sead::SafeString> target_a(
        reinterpret_cast<const char*>(detail::globalPtr(0x101d0ff0u)));
    const auto* cur_a = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
    if (safeStringsEqual(cur_a, target_a.ptr())) {
        if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101d0ff8u), 1u, blend);
        }
    } else {
        botw::GuestLocal<sead::SafeString> target_b(
            reinterpret_cast<const char*>(detail::globalPtr(0x101d0ff8u)));
        player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
        const auto* cur_b = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
        if (safeStringsEqual(cur_b, target_b.ptr())) {
            player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
            if (botw::abi::call<u32>(0x0370e3bcu, detail::ptrOf(player->mSub394), 0u, 0u) != 0u) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101d1000u), 1u, blend);
                detail::setFinished(this);
            }
        }
    }

    player = reinterpret_cast<HorseGetOffPlayerView*>(detail::ptrOf(mActor));
    if (static_cast<f32>(player->mTimerA) > detail::readGlobal<f32>(0x101d0fecu)) {
        botw::abi::call<void>(0x037924b4u, &player->mTimerA);
    } else {
        detail::setFinished(this);
    }
}

void PlayerHorseGetOff::loadParams_() { getStaticParam(&mSideFallSpeed_s, "SideFallSpeed"); }

bool PlayerHorseGetOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff50u, 0x10490ff0u, 0x101d0facu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d0f9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d0f7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d0f6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d0f5cu>>(type);
}

bool PlayerHorseGetOff::isChangeable() const { return false; }

BOTW_EXPORT(0x02c9b378, &PlayerHorseGetOff::enter_);
BOTW_EXPORT(0x02c9b464, &PlayerHorseGetOff::calc_);
BOTW_EXPORT(0x02c9c45c, &PlayerHorseGetOff::loadParams_);

BOTW_EXPORT(0x02c9c7e4, &PlayerHorseGetOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c9c924, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c9c978, &PlayerHorseGetOff::isChangeable);

} // namespace uking::action
