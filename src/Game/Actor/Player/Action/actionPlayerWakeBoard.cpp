// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWakeBoard.h"

#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "math/seadVector.h"

namespace uking::action {

namespace {

struct WakeBoardSubObjView {
    BOTW_PAD(0x00, 0x27c);
    be<u32> mFlags27c{};
};
BOTW_CHECK_OFFSET(WakeBoardSubObjView, mFlags27c, 0x27c);

struct WakeBoardCamView {
    BOTW_PAD(0x00, 0x70);
    gptr<void> mSub70{};
};
BOTW_CHECK_OFFSET(WakeBoardCamView, mSub70, 0x70);

struct WakeBoardPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0xfc4 - 0x398);
    be<u8> mFlagFc4{};
};
BOTW_CHECK_OFFSET(WakeBoardPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(WakeBoardPlayerView, mFlagFc4, 0xfc4);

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

bool isWakeBoardAsEqual(void* actor, u32 slot, u32 mode, u32 str_addr) {
    const auto* cur = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::readPtr(actor, 0x394), slot, mode);
    botw::GuestLocal<sead::SafeString> target(
        reinterpret_cast<const char*>(detail::globalPtr(str_addr)));
    return safeStringsEqual(cur, target.ptr());
}

void writeWakeBoardSafeStringPair(sead::SafeString* dst, u32 guest_addr) {
    detail::writeField<u32>(dst, 0x0, detail::readGlobal<u32>(guest_addr));
    detail::writeField<u32>(dst, 0x4, detail::readGlobal<u32>(guest_addr + 4u));
}

void copyWakeBoardGlobalF32Bits(void* dst, u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    std::memcpy(dst, botw::guest_to_host<const void>(guest_addr), sizeof(f32));
#else
    (void)dst;
    (void)guest_addr;
#endif
}

f32 invSqrtWakeBoard(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 est_half = static_cast<f32>(est * static_cast<f64>(half));
    return -std::fmaf(est_sq, x, -three) * est_half;
}

bool isWakeBoardSpeedAboveLimit(void* player, f32 f_zero, f32 f_half, f32 f_three) {
    const f32 vz = detail::readField<f32>(player, 0x264);
    const f32 vx = detail::readField<f32>(player, 0x25c);
    const f32 speed_sq = std::fmaf(vx, vx, vz * vz);
    const f32 inv_s = speed_sq > f_zero ? invSqrtWakeBoard(speed_sq, f_half, f_three) : f_zero;
    return inv_s * speed_sq > detail::readGlobal<f32>(0x101dc784u);
}

u32 updateWakeBoardAs(void* actor, void* sub70) {
    const u32 bit = (detail::readField<u32>(actor, 0x8dc) >> 17) & 1u;
    botw::abi::call<void>(0x033637f8u, sub70, detail::readPtr(actor, 0x394), bit);
    botw::GuestLocal<sead::SafeString> key_c4f8{};
    writeWakeBoardSafeStringPair(key_c4f8.ptr(), 0x101dc4f8u);
    return botw::abi::call<u32>(0x03712d8cu, detail::readPtr(actor, 0x394), 1u, 1u, key_c4f8.ptr());
}

u32 computeWakeBoardHeadingIdx(f32 vx, f32 vz, f32 f_zero) {
    if (!(vz < f_zero)) {
        if (!(vx < f_zero)) {
            if (!(vz < vx))
                return botw::abi::call<u32>(0x030ab9a0u, vx / vz);
            return 0x40000000u - botw::abi::call<u32>(0x030ab9a0u, vz / vx);
        }
        if (!(vz < -vx))
            return 0u - botw::abi::call<u32>(0x030ab9a0u, -(vx / vz));
        return botw::abi::call<u32>(0x030ab9a0u, -(vz / vx)) + 0xc0000000u;
    }
    if (vx < f_zero) {
        if (!(vz > vx))
            return botw::abi::call<u32>(0x030ab9a0u, vx / vz) + 0x80000000u;
        return 0xc0000000u - botw::abi::call<u32>(0x030ab9a0u, vz / vx);
    }
    if (!(-vz < vx))
        return 0x80000000u - botw::abi::call<u32>(0x030ab9a0u, -(vx / vz));
    return botw::abi::call<u32>(0x030ab9a0u, -(vz / vx)) + 0x40000000u;
}

struct WakeBoardHandleStorage {
    u8 raw[0xc]{};
};
BOTW_CHECK_SIZE(WakeBoardHandleStorage, 0xc);

} // namespace

void PlayerWakeBoard::calc_() {
    void* player = detail::ptrOf(mActor);
    if (detail::readField<s32>(player, 0x16dc) == 0x53 &&
        botw::abi::call<u32>(0x02de42bcu, detail::readPtr(player, 0x1298), 0u) != 0u) {
        botw::abi::call<void>(0x03073758u, detail::readField<u32>(detail::ptrOf(mActor), 0x16dc));
        botw::abi::call<void>(0x02d4b8bcu, detail::ptrOf(mActor), detail::globalPtr(0x101dc7a4u));
    }

    if (isWakeBoardAsEqual(detail::ptrOf(mActor), 3u, 0u, 0x101dc7a4u) ||
        isWakeBoardAsEqual(detail::ptrOf(mActor), 3u, 0u, 0x101dc7dcu)) {
        if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 3u,
                                 0u) != 0u) {
            botw::abi::call<void>(0x02d4b8bcu, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101dc7b4u));
        }
    } else {
        player = detail::ptrOf(mActor);
        const f32 lim = detail::readGlobal<f32>(0x101dc770u);
        if (!(detail::readField<f32>(player, 0x1ac8) > lim) &&
            detail::readField<f32>(player, 0x1ac4) > lim) {
            botw::GuestLocal<be<u32>> t_now{};
            botw::abi::call<void>(0x02d5a5d8u, player, t_now.ptr());
            const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
            botw::GuestLocal<be<u32>> diff_masked{};
            *diff_masked =
                (detail::readField<u32>(player, 0x16a0) - static_cast<u32>(*t_now)) & mask;
            botw::GuestLocal<be<u32>> flag_masked{};
            *flag_masked = mask & 0x20000000u;
            if (botw::abi::call<s32>(0x02d69d4cu, player, diff_masked.ptr(), flag_masked.ptr()) ==
                    1 &&
                !isWakeBoardAsEqual(detail::ptrOf(mActor), 0u, 0u, 0x101dc7f0u) &&
                !isWakeBoardAsEqual(detail::ptrOf(mActor), 0u, 0u, 0x101dc7c0u) &&
                !isWakeBoardAsEqual(detail::ptrOf(mActor), 0u, 0u, 0x101dc800u)) {
                botw::abi::call<void>(0x02d4b8bcu, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101dc7dcu));
            }
        }
    }

    const f32 f_zero = detail::readGlobal<f32>(0x101dc75cu);
    player = detail::ptrOf(mActor);
    copyWakeBoardGlobalF32Bits(detail::fieldPtr(player, 0x1ae4), 0x101dc75cu);
    copyWakeBoardGlobalF32Bits(detail::fieldPtr(player, 0x1ae8), 0x101dc75cu);

    auto* cam = detail::vcallAt<WakeBoardCamView*>(detail::ptrOf(mActor), 0xe8, 0x83c);
    void* sub70 = detail::ptrOf(cam->mSub70);
    if (sub70 == nullptr) {
        detail::setFinished(this);
        return;
    }

    player = detail::ptrOf(mActor);
    if (detail::readField<u8>(player, 0x12a8) == 0u &&
        botw::abi::call<u32>(0x0378af4cu, player) != 0u) {
        if ((detail::readField<u16>(sub70, 0x44) & 1u) == 0u)
            botw::abi::call<void>(0x03363d20u, sub70);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 1u);
    }

    if (detail::readField<u32>(sub70, 0x18) == 0u &&
        !isWakeBoardAsEqual(detail::ptrOf(mActor), 0u, 0u, 0x101dc800u)) {
        detail::setFinished(this);
        return;
    }

    if (isWakeBoardAsEqual(detail::ptrOf(mActor), 0u, 0u, 0x101dc7f0u) &&
        botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u) !=
            0u) {
        detail::setFailed(this);
        return;
    }

    botw::GuestLocal<WakeBoardHandleStorage> handle_buf{};
    detail::writeField<u8>(handle_buf.ptr(), 0x8, 0u);
    detail::writeField<u32>(handle_buf.ptr(), 0x4, 0u);
    detail::writeField<u8>(handle_buf.ptr(), 0x0, 0u);

    player = detail::ptrOf(mActor);
    const s32 link_idx = detail::readField<s32>(player, 0xa54);
    if (link_idx == -1) {
        botw::abi::call<void>(0x031f9dc0u, handle_buf.ptr(), nullptr);
    } else {
        void* mgr = detail::readPtr(player, 0xa50);
        void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
        void* target =
            botw::abi::call<void*>(0x0378d8dcu, mgr, static_cast<u32>(link_idx),
                                   static_cast<u32>(detail::readField<u8>(player, 0xa58)));
        if (target != nullptr) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x101dc540u);
            }
            if (detail::vcallAt<u32>(target, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u)
                target = nullptr;
            botw::abi::call<void>(0x031f9dc0u, handle_buf.ptr(), target);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    const f32 f_half = detail::readGlobal<f32>(0x101dc774u);
    const f32 f_three = detail::readGlobal<f32>(0x101dc778u);
    const f32 f_one = detail::readGlobal<f32>(0x101dc77cu);
    const f32 f_blend = detail::readGlobal<f32>(0x101dc760u);

    bool too_far = false;
    if (detail::readPtr(handle_buf.ptr(), 0x4) != nullptr) {
        void* mtx = botw::abi::call<void*>(0x030e3a9cu, handle_buf.ptr());
        const f32 rx = detail::readField<f32>(mtx, 0x0c);
        const f32 rz = detail::readField<f32>(mtx, 0x2c);
        player = detail::ptrOf(mActor);
        const f32 dx = detail::readField<f32>(player, 0x204) - rx;
        const f32 dz = detail::readField<f32>(player, 0x224) - rz;
        const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
        const f32 inv_d = dist_sq > f_zero ? invSqrtWakeBoard(dist_sq, f_half, f_three) : f_zero;
        const f32 dist = inv_d * dist_sq;
        too_far = !(dist < detail::readGlobal<f32>(0x10463f28u));
    }

    player = detail::ptrOf(mActor);
    bool should_detach = detail::readField<u8>(player, 0xfc4) != 0u;
    if (!should_detach) {
        const bool check_release =
            detail::vcallAt<u32>(player, 0xe8, 0x59c) == 0u &&
            botw::abi::call<u32>(0x02de42bcu, detail::readPtr(detail::ptrOf(mActor), 0x1298),
                                 0xeu) != 0u;
        should_detach = check_release || too_far || detail::readField<u8>(this, 0x14) != 0u;
    }

    if (should_detach) {
        auto* obj =
            botw::abi::call<WakeBoardSubObjView*>(0x031cb9ecu, detail::readGlobalPtr(0x1046d3acu));
        if (obj != nullptr && (static_cast<u32>(obj->mFlags27c) & 0x80000000u) != 0u) {
            detail::writeField<u8>(detail::ptrOf(mActor), 0xfc4, 0u);
        } else if (!isWakeBoardAsEqual(detail::ptrOf(mActor), 0u, 0u, 0x101dc800u)) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101dc800u), 1u, f_blend);
            botw::abi::call<void>(0x03364334u, sub70);
            player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x8dc,
                                    detail::readField<u32>(player, 0x8dc) | 0x40000u);
            botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0u);
            botw::GuestLocal<sead::Vector3f> vec{};
            copyWakeBoardGlobalF32Bits(&vec->x, 0x101dc75cu);
            copyWakeBoardGlobalF32Bits(&vec->y, 0x101dc77cu);
            copyWakeBoardGlobalF32Bits(&vec->z, 0x101dc75cu);
            botw::abi::call<void>(0x02d68cecu, detail::ptrOf(mActor), vec.ptr(),
                                  detail::readGlobal<f32>(0x101dc780u));
        }
    }

    u32 as_trigger = 0u;
    if (isWakeBoardAsEqual(detail::ptrOf(mActor), 0u, 0u, 0x101dc7c0u)) {
        botw::GuestLocal<sead::SafeString> key_c500{};
        writeWakeBoardSafeStringPair(key_c500.ptr(), 0x101dc500u);
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x53u,
                                 0u, 0u, 0u, key_c500.ptr(), 1u) != 0u) {
            player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x8e0,
                                    detail::readField<u32>(player, 0x8e0) | 0x800000u);
            player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x8dc,
                                    detail::readField<u32>(player, 0x8dc) | 0x20000u);
            if (botw::abi::call<u32>(0x02d955e8u, detail::ptrOf(mActor)) != 0u) {
                botw::abi::call<void>(0x02d98a3cu, detail::ptrOf(mActor));
                player = detail::ptrOf(mActor);
                detail::writeField<u32>(player, 0x83c,
                                        detail::readField<u32>(player, 0x83c) & ~0x8u);
            }
        }
        if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                 0u) != 0u) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101dc80cu), 1u, f_blend);
            as_trigger = updateWakeBoardAs(detail::ptrOf(mActor), sub70);
        } else {
            botw::GuestLocal<sead::SafeString> key_c508{};
            writeWakeBoardSafeStringPair(key_c508.ptr(), 0x101dc508u);
            if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 2u,
                                     0u, 0u, 0u, key_c508.ptr(), 1u) != 0u &&
                detail::readField<u8>(detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x314),
                                      0x1c) != 0u &&
                isWakeBoardSpeedAboveLimit(detail::ptrOf(mActor), f_zero, f_half, f_three)) {
                botw::abi::call<void>(0x030734d8u, 0xfu);
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101dc7f0u), 1u, f_blend);
                botw::abi::call<void>(0x031f9d70u, handle_buf.ptr(), 2u);
                return;
            }
            as_trigger = updateWakeBoardAs(detail::ptrOf(mActor), sub70);
        }
    } else if (!isWakeBoardAsEqual(detail::ptrOf(mActor), 0u, 0u, 0x101dc7f0u) &&
               !isWakeBoardAsEqual(detail::ptrOf(mActor), 0u, 0u, 0x101dc800u)) {
        const bool can_fail =
            botw::abi::call<u32>(0x02d955e8u, detail::ptrOf(mActor)) == 0u ||
            detail::readField<u8>(detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x314),
                                  0x1c) != 0u;
        if (can_fail &&
            isWakeBoardSpeedAboveLimit(detail::ptrOf(mActor), f_zero, f_half, f_three)) {
            botw::abi::call<void>(0x030734d8u, 0xfu);
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101dc7f0u), 1u, f_blend);
            botw::abi::call<void>(0x031f9d70u, handle_buf.ptr(), 2u);
            return;
        }
        as_trigger = updateWakeBoardAs(detail::ptrOf(mActor), sub70);
    } else {
        as_trigger = updateWakeBoardAs(detail::ptrOf(mActor), sub70);
    }

    if ((as_trigger & 0xffu) == 1u)
        botw::abi::call<void>(0x02d4b0d8u, detail::ptrOf(mActor), f_one);

    botw::GuestLocal<sead::SafeString> key_c4f8{};
    writeWakeBoardSafeStringPair(key_c4f8.ptr(), 0x101dc4f8u);
    if ((botw::abi::call<u32>(0x03712d8cu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 1u,
                              key_c4f8.ptr()) &
         0xffu) == 1u) {
        botw::abi::call<void>(0x02d4b484u, detail::ptrOf(mActor), f_one);
    }

    if (void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); phys != nullptr) {
        botw::GuestLocal<sead::Vector3f> vel{};
        botw::abi::call<void>(0x0344a890u, phys, vel.ptr());
        const f32 vz = static_cast<f32>(vel->z);
        const f32 vx = static_cast<f32>(vel->x);
        const u32 heading =
            (vz == f_zero && vx == f_zero) ? 0u : computeWakeBoardHeadingIdx(vx, vz, f_zero);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x1694, heading);
    }

    player = detail::ptrOf(mActor);
    if (detail::readField<u8>(player, 0xfc4) != 0u) {
        copyWakeBoardGlobalF32Bits(detail::fieldPtr(player, 0x1ae4), 0x101dc75cu);
        copyWakeBoardGlobalF32Bits(detail::fieldPtr(player, 0x1ae8), 0x101dc75cu);
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));

        if (isWakeBoardAsEqual(detail::ptrOf(mActor), 0u, 0u, 0x101dc800u)) {
            player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 2u);
            botw::GuestLocal<sead::SafeString> key_c500{};
            writeWakeBoardSafeStringPair(key_c500.ptr(), 0x101dc500u);
            if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                     0x54u, 0u, 0u, 0u, key_c500.ptr(), 1u) != 0u) {
                botw::abi::call<void>(0x02d976ecu, detail::ptrOf(mActor));
            }
            if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                     0u) != 0u) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101dc794u), 1u, f_blend);
            }
        } else if (isWakeBoardAsEqual(detail::ptrOf(mActor), 0u, 0u, 0x101dc794u)) {
            if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                     0u) != 0u) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101dc79cu), 1u, f_blend);
                detail::writeField<u8>(detail::ptrOf(mActor), 0xfc4, 0u);
                detail::setFinished(this);
            }
        } else {
            detail::writeField<u8>(detail::ptrOf(mActor), 0xfc4, 0u);
            detail::setFinished(this);
        }
        botw::abi::call<void>(0x031f9d70u, handle_buf.ptr(), 2u);
        return;
    }

    if (isWakeBoardAsEqual(detail::ptrOf(mActor), 0u, 0u, 0x101dc800u)) {
        player = detail::ptrOf(mActor);
        detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 2u);
        botw::GuestLocal<sead::SafeString> key_c500{};
        writeWakeBoardSafeStringPair(key_c500.ptr(), 0x101dc500u);
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x54u,
                                 0u, 0u, 0u, key_c500.ptr(), 1u) != 0u) {
            botw::abi::call<void>(0x02d976ecu, detail::ptrOf(mActor));
        }
        if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                 0u) != 0u) {
            detail::writeField<u8>(detail::ptrOf(mActor), 0xfc4, 0u);
            detail::setFinished(this);
        }
        botw::abi::call<void>(0x031f9d70u, handle_buf.ptr(), 2u);
        return;
    }

    player = detail::ptrOf(mActor);
    const auto* cur_str =
        reinterpret_cast<const sead::SafeString*>(detail::fieldPtr(player, 0x948));
    const auto* target_str = botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, 0u);
    if (safeStringsEqual(cur_str, target_str))
        botw::abi::call<void>(0x02d97270u, detail::ptrOf(mActor), 0u);

    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x59c) != 0u)
        botw::abi::call<void>(0x02d8ba7cu, detail::ptrOf(mActor), 0u);

    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x5a4) != 0u) {
        botw::GuestLocal<be<u32>> t_a{};
        botw::abi::call<void>(0x02e65d74u, t_a.ptr());
        botw::GuestLocal<be<u32>> t_b{};
        botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), t_b.ptr());
        botw::GuestLocal<be<u32>> diff_masked{};
        *diff_masked = (static_cast<u32>(*t_a) - static_cast<u32>(*t_b)) &
                       detail::readGlobal<u32>(0x1031c9f4u);
        const s32 ticks = botw::abi::call<s32>(0x037cd5acu, diff_masked.ptr());
        const u64 ticks_u64 =
            (0x43300000ull << 32) | static_cast<u64>(static_cast<u32>(ticks) ^ 0x80000000u);
        const f32 ticks_f =
            static_cast<f32>(std::bit_cast<f64>(ticks_u64) - detail::readGlobal<f64>(0x101dc788u));
        f32 phase =
            (ticks_f * detail::readGlobal<f32>(0x1058039cu)) / detail::readGlobal<f32>(0x101dc790u);
        if (phase < f_zero)
            phase += f_one;
        if (phase < f_zero)
            phase = f_zero;
        else if (phase > f_one)
            phase = f_one;
        botw::abi::call<void>(0x0370e50cu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 1u,
                              phase);
        botw::GuestLocal<sead::SafeString> target_7cc(
            reinterpret_cast<const char*>(detail::globalPtr(0x101dc7ccu)));
        const auto* cur_as_1 = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 1u);
        const bool eq_7cc = safeStringsEqual(cur_as_1, target_7cc.ptr());
        botw::abi::call<void>(0x02cf37d0u, target_7cc.ptr(), 2u);
        if (!eq_7cc) {
            botw::abi::call<void>(0x02d4b4f8u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101dc7ccu), 0u, f_blend);
        }
        botw::abi::call<void>(0x031f9d70u, handle_buf.ptr(), 2u);
        return;
    }

    botw::abi::call<void>(0x02d4b63cu, detail::ptrOf(mActor), f_blend);
    botw::abi::call<void>(0x031f9d70u, handle_buf.ptr(), 2u);
}

void PlayerWakeBoard::leave_() {
    auto* player = reinterpret_cast<WakeBoardPlayerView*>(detail::ptrOf(mActor));
    player->mFlagFc4 = 0;

    if (auto* obj =
            botw::abi::call<WakeBoardSubObjView*>(0x031cb9ecu, detail::readGlobalPtr(0x1046d3acu));
        obj != nullptr && (static_cast<u32>(obj->mFlags27c) & 0x80000000u) != 0u) {
        player = reinterpret_cast<WakeBoardPlayerView*>(detail::ptrOf(mActor));
        botw::GuestLocal<sead::SafeString> target(
            reinterpret_cast<const char*>(detail::globalPtr(0x101dc81cu)));
        const auto* cur = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
        if (!safeStringsEqual(cur, target.ptr()))
            return;
    }

    auto* cam = detail::vcallAt<WakeBoardCamView*>(detail::ptrOf(mActor), 0xe8, 0x83c);
    if (void* sub70 = detail::ptrOf(cam->mSub70); sub70 != nullptr)
        botw::abi::call<void>(0x03364334u, sub70);

    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0u);

    const f32 xz = detail::readGlobal<f32>(0x101dc75cu);
    botw::GuestLocal<sead::Vector3f> vec{};
    vec->x = xz;
    vec->y = detail::readGlobal<f32>(0x101dc77cu);
    vec->z = xz;
    botw::abi::call<void>(0x02d68cecu, detail::ptrOf(mActor), vec.ptr(),
                          detail::readGlobal<f32>(0x101dc780u));
    botw::abi::call<void>(0x02d976ecu, detail::ptrOf(mActor));
}

bool PlayerWakeBoard::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900a8u, 0x1049114cu, 0x101dc560u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dc550u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dc530u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dc520u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dc510u>>(type);
}

BOTW_EXPORT(0x02cf0fb8, &PlayerWakeBoard::calc_);
BOTW_EXPORT(0x02cf2be4, &PlayerWakeBoard::leave_);
BOTW_EXPORT(0x02cf3888, &PlayerWakeBoard::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf39c8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
