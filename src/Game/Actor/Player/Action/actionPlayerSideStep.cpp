// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSideStep.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

#if BOTW_GUEST_LAYOUT
struct SideStepAnimKey {
    be<u32> word0{};
    be<u32> word1{};
};
BOTW_CHECK_SIZE(SideStepAnimKey, 0x08);

f32 sideStepInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(estimate * estimate);
    const f32 half_est = static_cast<f32>(estimate * static_cast<f64>(half));
    return -std::fmaf(est_sq, x, -three) * half_est;
}

f32 getSideStepAnimParam(void* anim_ctrl, u32 key_addr) {
    botw::GuestLocal<SideStepAnimKey> anim_key{};
    detail::writeField<u32>(anim_key.ptr(), 0x0, detail::readGlobal<u32>(key_addr));
    detail::writeField<u32>(anim_key.ptr(), 0x4, detail::readGlobal<u32>(key_addr + 4u));
    return botw::abi::call<f32>(0x03712cfcu, anim_ctrl, 0u, 0u, anim_key.ptr());
}

void setSideStepAnimParam(void* anim_ctrl, u32 key_addr, f32 value) {
    botw::GuestLocal<SideStepAnimKey> anim_key{};
    detail::writeField<u32>(anim_key.ptr(), 0x0, detail::readGlobal<u32>(key_addr));
    detail::writeField<u32>(anim_key.ptr(), 0x4, detail::readGlobal<u32>(key_addr + 4u));
    botw::abi::call<void>(0x0370e720u, anim_ctrl, 0u, 0u, anim_key.ptr(), value);
}

bool isSideStepAnimNameEqual(void* anim_ctrl, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> wanted{};
    detail::writeField<u32>(wanted.ptr(), 0x00, str_addr);
    detail::writeField<u32>(wanted.ptr(), 0x04, 0x10263910u);
    auto* cur = botw::abi::call<const sead::SafeString*>(0x0370e458u, anim_ctrl, 1u, 1u);
    return cur->isEqual(*wanted);
}
#endif

} // namespace

void PlayerSideStep::loadParams_() {
    getStaticParam(&mSpeedF_s, "SpeedF");
    getStaticParam(&mHeight_s, "Height");
    getStaticParam(&mFSpeedF_s, "FSpeedF");
    getStaticParam(&mFHeight_s, "FHeight");
    getStaticParam(&mUHeight_s, "UHeight");
    getStaticParam(&mNoDamageTime_s, "NoDamageTime");
    getStaticParam(&mJustAvoidTime_s, "JustAvoidTime");
    getStaticParam(&mForceSlowTime_s, "ForceSlowTime");
    getStaticParam(&mMySlowStartFrame_s, "MySlowStartFrame");
}

void PlayerSideStep::enter_(ksys::act::ai::InlineParamPack* params) {
#if BOTW_GUEST_LAYOUT
    const u32 saved_flag = (detail::readField<u32>(detail::ptrOf(mActor), 0x8e4) >> 1) & 1u;
    botw::abi::call<void>(0x02c64378u, this, params);

    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x10000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x2u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x08000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x4u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x00020000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x00100000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x00080000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x00200000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x01000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x854, detail::readField<u32>(actor, 0x854) | 0x10u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x83c, detail::readField<u32>(actor, 0x83c) & ~0x100u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x83c, detail::readField<u32>(actor, 0x83c) & ~0x200u);

    if (botw::abi::call<u32>(0x02da1f18u, detail::ptrOf(mActor)) != 0u) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x840, detail::readField<u32>(actor, 0x840) | 0x01000000u);
    }

    actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(actor, 0x90c) == 0u) {
        detail::writeField<u32>(actor, 0x840, detail::readField<u32>(actor, 0x840) | 0x00040000u);
    }

    botw::GuestLocal<be<u32>> yaw_index{};
    botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), yaw_index.ptr());
    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    const u32 zero_bits = detail::readGlobal<u32>(0x101d7b5cu);
    const f32 zero = std::bit_cast<f32>(zero_bits);

    u32 mask = 0u;
    if (phys == nullptr) {
        actor = detail::ptrOf(mActor);
        mask = detail::readGlobal<u32>(0x1031c9f4u);
        const u32 sum = static_cast<u32>(*yaw_index) + detail::readField<u32>(actor, 0x12ec);
        detail::writeField<u32>(actor, 0x1694, sum & mask);
    } else {
        botw::abi::call<void>(0x0344a3e8u, phys, 1u);
        actor = detail::ptrOf(mActor);
        const u8 mode = detail::readField<u8>(actor, 0x90c);
        if (mode == 0u) {
            detail::writeField<u32>(actor, 0x12ec, 0u);
            const f32 eps = detail::readGlobal<f32>(0x101d7b60u);
            actor = detail::ptrOf(mActor);
            if (detail::readField<f32>(actor, 0x1ac4) > eps || saved_flag != 0u) {
                const auto* fheight_ptr = detail::ptrOf(mFHeight_s);
                const f32 scale = botw::abi::call<f32>(0x02d5fe98u, actor);
                const f32 fheight = detail::readField<f32>(fheight_ptr, 0x0);
                botw::abi::call<void>(0x0344e840u, phys, fheight * scale);
                const u32 fspeed_bits = detail::readField<u32>(detail::ptrOf(mFSpeedF_s), 0x0);
                actor = detail::ptrOf(mActor);
                detail::writeField<u32>(actor, 0x1ae4, fspeed_bits);
                detail::writeField<u32>(actor, 0x1ae8, fspeed_bits);
            } else {
                const auto* uheight_ptr = detail::ptrOf(mUHeight_s);
                const f32 scale = botw::abi::call<f32>(0x02d5fe98u, actor);
                const f32 uheight = detail::readField<f32>(uheight_ptr, 0x0);
                botw::abi::call<void>(0x0344e840u, phys, uheight * scale);
                actor = detail::ptrOf(mActor);
                detail::writeField<u32>(actor, 0x1ae4, zero_bits);
                detail::writeField<u32>(actor, 0x1ae8, zero_bits);
            }
            mask = detail::readGlobal<u32>(0x1031c9f4u);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 0u);
        } else {
            if (mode == 2u) {
                mask = detail::readGlobal<u32>(0x1031c9f4u);
                detail::writeField<u32>(actor, 0x12ec, mask & 0x40000000u);
            } else if (mode == 3u) {
                mask = detail::readGlobal<u32>(0x1031c9f4u);
                detail::writeField<u32>(actor, 0x12ec, mask & 0xc0000000u);
            } else {
                detail::writeField<u32>(actor, 0x12ec, 0x80000000u);
                mask = detail::readGlobal<u32>(0x1031c9f4u);
            }
            const auto* height_ptr = detail::ptrOf(mHeight_s);
            const f32 scale = botw::abi::call<f32>(0x02d5fe98u, detail::ptrOf(mActor));
            const f32 height = detail::readField<f32>(height_ptr, 0x0);
            botw::abi::call<void>(0x0344e840u, phys, height * scale);
            const u32 speed_bits = detail::readField<u32>(detail::ptrOf(mSpeedF_s), 0x0);
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x1ae4, speed_bits);
            detail::writeField<u32>(actor, 0x1ae8, speed_bits);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 1u);
        }
        actor = detail::ptrOf(mActor);
        const u32 sum = static_cast<u32>(*yaw_index) + detail::readField<u32>(actor, 0x12ec);
        detail::writeField<u32>(actor, 0x1694, sum & mask);
    }

    actor = detail::ptrOf(mActor);
    void* anim_ctrl = detail::readPtr(actor, 0x394);
    const u32 ang_u = botw::abi::call<u32>(0x037cd5acu, detail::fieldPtr(actor, 0x12ec));
    const f32 ang_f = static_cast<f32>(static_cast<s32>(ang_u));
    const f32 deg_scale = detail::readGlobal<f32>(0x1058039cu);
    botw::abi::call<void>(0x03713060u, anim_ctrl, 9u, 0u, ang_f * deg_scale);

    actor = detail::ptrOf(mActor);
    void* input = detail::readPtr(actor, 0x1298);
    const f32 stick_x = detail::readField<f32>(input, 0x11c);
    const f32 stick_y = detail::readField<f32>(input, 0x120);
    void* anim_ctrl_spd = detail::readPtr(actor, 0x394);
    const f32 stick_len_sq = std::fmaf(stick_x, stick_x, stick_y * stick_y);
    f32 inv_len = zero;
    if (stick_len_sq > zero) {
        const f32 half = detail::readGlobal<f32>(0x101d7b70u);
        const f32 three = detail::readGlobal<f32>(0x101d7b74u);
        inv_len = sideStepInvSqrt(stick_len_sq, half, three);
    }
    botw::abi::call<void>(0x037130a8u, anim_ctrl_spd, 0u, 1u, 0u, inv_len * stick_len_sq);

    actor = detail::ptrOf(mActor);
    const bool use_step_lower = ((detail::readField<u32>(actor, 0x840) & 0x100u) != 0u) &&
                                (detail::readField<u8>(actor, 0x901) == 0u);
    const u32 anim_name_addr = use_step_lower ? 0x101d7b88u : 0x101d7b80u;
    const u32 neg_one_bits = detail::readGlobal<u32>(0x101d7b78u);
    botw::abi::call<void>(0x02d4ad40u, actor, detail::globalPtr(anim_name_addr), 1u,
                          std::bit_cast<f32>(neg_one_bits));

    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x1af0, detail::readField<u32>(actor, 0x1ae4));
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, 0u);

    const u32 just_avoid_bits = detail::readField<u32>(detail::ptrOf(mJustAvoidTime_s), 0x0);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x12fc, just_avoid_bits);
    detail::writeField<u32>(actor, 0x1300, just_avoid_bits);
    detail::writeField<u32>(actor, 0x1304, neg_one_bits);

    const u32 force_slow_bits = detail::readField<u32>(detail::ptrOf(mForceSlowTime_s), 0x0);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x130c, force_slow_bits);
    detail::writeField<u32>(actor, 0x1310, neg_one_bits);
    detail::writeField<u32>(actor, 0x1308, force_slow_bits);

    const u32 no_damage_bits = detail::readField<u32>(detail::ptrOf(mNoDamageTime_s), 0x0);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x173c, no_damage_bits);
    detail::writeField<u32>(actor, 0x1740, no_damage_bits);
    detail::writeField<u32>(actor, 0x1744, neg_one_bits);

    void* call_actor = detail::ptrOf(mActor);
    const bool is_call_anim =
        isSideStepAnimNameEqual(detail::readPtr(call_actor, 0x394), 0x101d7b38u) ||
        isSideStepAnimNameEqual(detail::readPtr(call_actor, 0x394), 0x101d7b44u) ||
        isSideStepAnimNameEqual(detail::readPtr(call_actor, 0x394), 0x101d7b50u);

    if (is_call_anim) {
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
        const u32 four_bits = detail::readGlobal<u32>(0x101d7b7cu);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x18f0, four_bits);
        detail::writeField<u32>(actor, 0x18f4, neg_one_bits);
        detail::writeField<u32>(actor, 0x18ec, four_bits);
    } else {
        const u32 four_bits = detail::readGlobal<u32>(0x101d7b7cu);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x18f0, four_bits);
        detail::writeField<u32>(actor, 0x18ec, four_bits);
        detail::writeField<u32>(actor, 0x18f4, neg_one_bits);
    }
#else
    (void)params;
#endif
}

void PlayerSideStep::calc_() {
#if BOTW_GUEST_LAYOUT
    const f32 zero = detail::readGlobal<f32>(0x101d7b94u);
    void* actor = detail::ptrOf(mActor);

    if (detail::readField<f32>(actor, 0x12fc) > zero) {
        detail::writeField<u32>(actor, 0x850, detail::readField<u32>(actor, 0x850) | 0x100u);
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(detail::ptrOf(mActor), 0x12fc));
        actor = detail::ptrOf(mActor);
    }

    if (!(detail::readField<f32>(actor, 0x179c) > zero)) {
        botw::abi::call<void>(0x02d88658u, actor);
        actor = detail::ptrOf(mActor);
    }

    if (detail::readField<u8>(actor, 0x900) != 0u && detail::readField<u8>(actor, 0x12a8) != 0u) {
        void* lock_mgr = detail::readGlobalPtr(0x1046ce48u);
        if (botw::abi::call<u32>(0x031726fcu, lock_mgr, 1u) == 0u) {
            botw::GuestLocal<std::array<u8, 0x10>> target_ref{};
            detail::writeField<u8>(target_ref.ptr(), 0x00, 0u);
            detail::writeField<u32>(target_ref.ptr(), 0x04, 0u);
            detail::writeField<u8>(target_ref.ptr(), 0x08, 0u);
            botw::GuestLocal<std::array<u32, 3>> target_pos{};
            detail::writeField<u32>(target_pos.ptr(), 0x00, detail::readGlobal<u32>(0x10549dd0u));
            detail::writeField<u32>(target_pos.ptr(), 0x04, detail::readGlobal<u32>(0x10549dd4u));
            detail::writeField<u32>(target_pos.ptr(), 0x08, detail::readGlobal<u32>(0x10549dd8u));

            if (botw::abi::call<u32>(0x031727e4u, detail::readGlobalPtr(0x1046ce48u), 1u, 0u,
                                     target_ref.ptr()) != 0u) {
                void* target_mtx = botw::abi::call<void*>(0x030e3a9cu, target_ref.ptr());
                const u32 tx_bits = detail::readField<u32>(target_mtx, 0x0c);
                const u32 ty_bits = detail::readField<u32>(target_mtx, 0x1c);
                const u32 tz_bits = detail::readField<u32>(target_mtx, 0x2c);
                detail::writeField<u32>(target_pos.ptr(), 0x00, tx_bits);
                detail::writeField<u32>(target_pos.ptr(), 0x04, ty_bits);
                detail::writeField<u32>(target_pos.ptr(), 0x08, tz_bits);

                actor = detail::ptrOf(mActor);
                const f32 dx = std::bit_cast<f32>(tx_bits) - detail::readField<f32>(actor, 0x1238);
                const f32 dz = std::bit_cast<f32>(tz_bits) - detail::readField<f32>(actor, 0x1240);
                const f32 angle = botw::abi::call<f32>(0x04210e90u, dx, dz);
                const f32 scaled = angle * detail::readGlobal<f32>(0x101d7b98u);
                const u32 ang_bits = static_cast<u32>(botw::abi::call<u64>(0x0421184cu, scaled));

                botw::GuestLocal<be<u32>> out_ang_a(ang_bits);
                botw::GuestLocal<be<u32>> out_ang_b(ang_bits);
                botw::abi::call<void>(0x02d66930u, detail::ptrOf(mActor), out_ang_a.ptr());
                void* angle_actor = detail::ptrOf(mActor);
                botw::abi::call<void>(0x02d5a5d8u, angle_actor, out_ang_b.ptr());

                actor = detail::ptrOf(mActor);
                const u32 sum =
                    static_cast<u32>(*out_ang_b) + detail::readField<u32>(actor, 0x12ec);
                detail::writeField<u32>(angle_actor, 0x1694,
                                        sum & detail::readGlobal<u32>(0x1031c9f4u));
            }
            botw::abi::call<void>(0x031f9d70u, target_ref.ptr(), 2u);
        }
        actor = detail::ptrOf(mActor);
    }

    if (botw::abi::call<u32>(0x02da2328u, actor) != 0u) {
        actor = detail::ptrOf(mActor);
        if (botw::abi::call<u32>(0x02d353e0u, actor) != 0u ||
            botw::abi::call<s32>(0x02d43414u, actor) != 0) {
            actor = detail::ptrOf(mActor);
            if ((detail::readField<u32>(actor, 0x840) & (1u << 21)) == 0u &&
                (detail::readField<u32>(actor, 0x83c) & (1u << 13)) == 0u) {
                if (detail::readField<u8>(actor, 0x90c) == 0u) {
                    const auto* target_name =
                        botw::abi::call<const sead::SafeString*>(0x02d331b4u, actor, 1u);
                    const auto* actor_name = detail::fieldPtr<const sead::SafeString>(actor, 0x91c);
                    if (!actor_name->isEqual(*target_name)) {
                        botw::abi::call<void>(0x02d97c40u, detail::ptrOf(mActor), 0u, 0u);
                        botw::abi::call<void>(0x02d9b938u, detail::ptrOf(mActor), 1u);
                    }
                } else {
                    if (detail::readField<f32>(actor, 0x179c) > zero) {
                        detail::writeField<u32>(actor, 0x83c,
                                                detail::readField<u32>(actor, 0x83c) | 0x200u);
                    } else {
                        detail::writeField<u32>(actor, 0x83c,
                                                detail::readField<u32>(actor, 0x83c) | 0x100u);
                    }
                    actor = detail::ptrOf(mActor);
                    botw::GuestLocal<sead::SafeString> wanted_as(
                        sead::SafeString::fromGuestAddr(0x101d7ba0u));
                    const auto* cur_as = botw::abi::call<const sead::SafeString*>(
                        0x0370e458u, detail::readPtr(actor, 0x394), 0u, 0u);
                    if (!cur_as->isEqual(*wanted_as)) {
                        actor = detail::ptrOf(mActor);
                        detail::writeField<u32>(actor, 0x8e0,
                                                detail::readField<u32>(actor, 0x8e0) | 0x02000000u);
                        actor = detail::ptrOf(mActor);
                        const auto* target_name =
                            botw::abi::call<const sead::SafeString*>(0x02d331b4u, actor, 1u);
                        const auto* actor_name =
                            detail::fieldPtr<const sead::SafeString>(actor, 0x91c);
                        if (!actor_name->isEqual(*target_name)) {
                            botw::abi::call<void>(0x02d9b938u, detail::ptrOf(mActor), 1u);
                        }
                        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                              detail::globalPtr(0x101d7ba0u), 1u,
                                              detail::readGlobal<f32>(0x101d7b78u));
                        actor = detail::ptrOf(mActor);
                        if (detail::readField<s32>(actor, 0x16dc) == 0x54 &&
                            (botw::abi::call<u32>(0x02d353e0u, actor) != 0u ||
                             botw::abi::call<s32>(0x02d43414u, actor) != 0)) {
                            botw::abi::call<void>(
                                0x03073758u, detail::readField<s32>(detail::ptrOf(mActor), 0x16dc));
                        }
                    }
                }
            }
        }
    }

    actor = detail::ptrOf(mActor);
    const bool check_stamina =
        botw::abi::call<u32>(0x02de4280u, detail::readPtr(actor, 0x1298), 0xdu) == 0u ||
        detail::vcallAt<u32>(actor, 0xe8, 0x654) != 0u ||
        (detail::readField<u32>(actor, 0x840) & (1u << 13)) != 0u ||
        detail::vcallAt<u32>(actor, 0xe8, 0x594) != 0u;

    if (check_stamina && botw::abi::call<u32>(0x02d8a680u, detail::ptrOf(mActor)) == 0u) {
        actor = detail::ptrOf(mActor);
        const f32 height_limit =
            detail::readField<f32>(actor, 0x1b80) - detail::readGlobal<f32>(0x101e43b0u);
        if (detail::readField<f32>(actor, 0x123c) < height_limit) {
            setFailed();
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
            return;
        }
    }

    void* sub_obj = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3fc);
    if (detail::readGlobal<u32>(0x10486254u) == 0u) {
        detail::writeGlobal<u32>(0x10486254u, 1u);
        detail::writeGlobal<u32>(0x10486510u, 0x101d7b08u);
    }
    if (sub_obj != nullptr &&
        detail::vcallAt<u32>(sub_obj, 0x1c, 0x0c, detail::globalPtr(0x10486510u)) != 0u) {
        actor = detail::ptrOf(mActor);
        if (detail::readField<u8>(actor, 0x90c) != 0u) {
            const u16 prev_flags = detail::readField<u16>(sub_obj, 0x188);
            if (detail::readField<f32>(actor, 0x173c) > zero) {
                detail::writeField<u16>(sub_obj, 0x188, static_cast<u16>(prev_flags | 0x293u));
            } else {
                detail::writeField<u16>(sub_obj, 0x188, static_cast<u16>(prev_flags & 0xfd6cu));
            }
        }
    }

    const u32 lead_bits = detail::readGlobal<u32>(0x101d7b9cu);
    const f32 lead_offset = std::bit_cast<f32>(lead_bits);
    if (botw::abi::call<u32>(0x02d33cbcu, detail::ptrOf(mActor)) != 0u) {
        actor = detail::ptrOf(mActor);
        if ((detail::readField<u32>(actor, 0x848) & 0x100u) != 0u) {
            botw::abi::call<void>(0x0317295cu, detail::readGlobalPtr(0x1046ce48u),
                                  detail::fieldPtr(actor, 0xdcc));
            if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
                const f32 anim_len = getSideStepAnimParam(
                    detail::readPtr(detail::ptrOf(mActor), 0x394), 0x101d7ac0u);
                const f32 anim_frame = getSideStepAnimParam(
                    detail::readPtr(detail::ptrOf(mActor), 0x394), 0x101d7ab0u);
                if (anim_frame > (anim_len - lead_offset)) {
                    setSideStepAnimParam(detail::readPtr(detail::ptrOf(mActor), 0x394), 0x101d7ab8u,
                                         anim_len);
                }
            }

            actor = detail::ptrOf(mActor);
            if (detail::readField<f32>(actor, 0x1314) > zero) {
                botw::abi::call<void>(0x037924b4u, detail::fieldPtr(actor, 0x1314));
                botw::abi::call<void>(0x034c04f4u, detail::readPtr(detail::ptrOf(mActor), 0x3a0),
                                      0u);
            } else if (detail::readField<f32>(actor, 0x1308) > zero) {
                botw::abi::call<void>(0x037924b4u, detail::fieldPtr(actor, 0x1308));
                botw::abi::call<void>(0x034c04f4u, detail::readPtr(detail::ptrOf(mActor), 0x3a0),
                                      1u);
                void* flags_actor = detail::ptrOf(mActor);
                detail::writeField<u32>(flags_actor, 0x83c,
                                        detail::readField<u32>(flags_actor, 0x83c) | 0x10000u);
            } else {
                botw::abi::call<void>(0x034c04f4u, detail::readPtr(actor, 0x3a0), 0u);
                void* flags_actor = detail::ptrOf(mActor);
                detail::writeField<u32>(flags_actor, 0x83c,
                                        detail::readField<u32>(flags_actor, 0x83c) & 0xfffeffffu);
            }

            actor = detail::ptrOf(mActor);
            if ((detail::readField<u32>(actor, 0x840) & (1u << 21)) == 0u) {
                detail::writeField<u32>(actor, 0x16dc, 0x4eu);
            }
        }
    }

    actor = detail::ptrOf(mActor);
    detail::writeField<u8>(actor, 0x12a9, 1u);
    actor = detail::ptrOf(mActor);
    if ((detail::readField<u32>(actor, 0x83c) & 0x100u) == 0u) {
        botw::abi::call<void>(0x02da383cu, actor);
        actor = detail::ptrOf(mActor);
    }
    if ((detail::readField<u32>(actor, 0x840) & 0x100u) != 0u &&
        detail::readField<u8>(actor, 0x901) == 0u) {
        botw::abi::call<void>(0x02d9cfecu, actor);
    }

    const u32 is_landed = botw::abi::call<u32>(0x02d33cbcu, detail::ptrOf(mActor));
    actor = detail::ptrOf(mActor);
    if (is_landed == 0u || (detail::readField<u32>(actor, 0x83c) & (1u << 13)) != 0u) {
        if (detail::vcallAt<u32>(actor, 0xe8, 0x59c) != 0u) {
            botw::abi::call<void>(0x02d8ba7cu, detail::ptrOf(mActor), 0u);
            actor = detail::ptrOf(mActor);
            const auto* target_name =
                botw::abi::call<const sead::SafeString*>(0x02d331b4u, actor, 0u);
            const auto* actor_name = detail::fieldPtr<const sead::SafeString>(actor, 0x91c);
            if (actor_name->isEqual(*target_name) &&
                (detail::readField<u32>(actor, 0x83c) & (1u << 3)) == 0u) {
                setFinished();
                return;
            }
            if (botw::abi::call<u32>(0x02d8a680u, detail::ptrOf(mActor)) != 0u) {
                botw::abi::call<void>(0x02d9cfecu, detail::ptrOf(mActor));
            }
        }
    } else if (detail::vcallAt<u32>(actor, 0xe8, 0x59c) != 0u &&
               botw::abi::call<u32>(0x02d8a680u, detail::ptrOf(mActor)) != 0u) {
        botw::abi::call<void>(0x02d8b0a8u, detail::ptrOf(mActor));
        actor = detail::ptrOf(mActor);
        const s32 action_idx = botw::abi::call<s32>(0x02d8d0e4u, actor);
        const u32 fill_bits = detail::readGlobal<u32>(0x101d7b5cu);
        botw::GuestLocal<std::array<u8, 0x40>> req{};
        detail::writeField<u32>(req.ptr(), 0x00, 3u);
        detail::writeField<u32>(req.ptr(), 0x04, 0u);
        for (s32 off = 0x08; off <= 0x1c; off += 4) {
            detail::writeField<u32>(req.ptr(), off, fill_bits);
        }
        botw::abi::call<void>(0x0378dca0u, detail::fieldPtr(req.ptr(), 0x20));
        detail::writeField<u32>(req.ptr(), 0x2c, lead_bits);
        detail::writeField<u32>(req.ptr(), 0x30, lead_bits);
        detail::writeField<u32>(req.ptr(), 0x34, 0xffffffffu);
        detail::writeField<u8>(req.ptr(), 0x38, 0u);
        detail::writeField<u32>(req.ptr(), 0x3c, 0u);
        botw::abi::call<void>(0x0294caa0u, actor, action_idx, req.ptr());
        botw::abi::call<void>(0x0378da14u, detail::fieldPtr(req.ptr(), 0x20));
    }

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
#endif
}

bool PlayerSideStep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490004u, 0x104910a4u, 0x101d7b28u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d7b18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d7ae8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d7ad8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d7ac8u>>(type);
}

bool PlayerSideStep::isChangeable() const { return true; }

bool PlayerSideStep::isFinished() const {
    u32 res_1 = botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return ((0u & 0xffu)) != 0;
    }
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mActor), 0x12a9);
    if (val_2 == 0) {
        return ((0u & 0xffu)) != 0;
    }
    return ((1u & 0xffu)) != 0;
}

BOTW_EXPORT(0x02cd033c, &PlayerSideStep::isFinished);
BOTW_EXPORT(0x02cd0398, &PlayerSideStep::enter_);
BOTW_EXPORT(0x02cd0ab0, &PlayerSideStep::calc_);
BOTW_EXPORT(0x02cd164c, &PlayerSideStep::loadParams_);

BOTW_EXPORT(0x02cd1a58, &PlayerSideStep::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd1b98, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cd1bec, &PlayerSideStep::isChangeable);

} // namespace uking::action
