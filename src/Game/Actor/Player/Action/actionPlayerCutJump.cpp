// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutJump.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Player/playerHelpers.h"

namespace uking::action {

namespace {

struct CutJumpAiView {
    BOTW_PAD(0x00, 0x14);
    be<u16> mChildIdx{};
};
BOTW_CHECK_OFFSET(CutJumpAiView, mChildIdx, 0x14);

struct CutJumpFallAttackArg {
    be<s32> mField00{};
    be<u32> mField04{};
    be<u32> mPosX{};
    be<u32> mPosY{};
    be<u32> mPosZ{};
    be<u32> mVelX{};
    be<u32> mVelY{};
    be<u32> mVelZ{};
    u8 mLink20[0x0c]{};
    be<u32> mScale2c{};
    be<f32> mRadius{};
    be<s32> mField34{};
    u8 mField38{};
    u8 mPad39[0x03]{};
    be<u32> mField3c{};
};
BOTW_CHECK_SIZE(CutJumpFallAttackArg, 0x40);

void initSafeStringPair(sead::SafeString* out, u32 str_addr, u32 vtbl_addr) {
    detail::writeField<u32>(out, 0x0, detail::readGlobal<u32>(str_addr));
    detail::writeField<u32>(out, 0x4, detail::readGlobal<u32>(vtbl_addr));
}

} // namespace

void PlayerCutJump::enter_(ksys::act::ai::InlineParamPack* params) {
    if (botw::abi::call<u32>(0x037b7cacu, this, params) != 0) {
        const auto* view = reinterpret_cast<const CutJumpAiView*>(this);
        botw::abi::call<void>(0x037b7e9cu, this,
                              static_cast<u32>(static_cast<u16>(view->mChildIdx)), 0u);
        return;
    }
    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x614) != 0) {
        botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x101ded30u), 0u);
        return;
    }
    botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x101ded40u), 0u);
}

void PlayerCutJump::loadParams_() {
    getStaticParam(&mAttackRatioNSword_s, "AttackRatioNSword");
    getStaticParam(&mAttackRatioLSword_s, "AttackRatioLSword");
    getStaticParam(&mAttackRatioSpear_s, "AttackRatioSpear");
    getStaticParam(&mCutJumpSpeedF_s, "CutJumpSpeedF");
    getStaticParam(&mCutJumpHeight_s, "CutJumpHeight");
    getStaticParam(&mCutJumpShortSpeedF_s, "CutJumpShortSpeedF");
    getStaticParam(&mCutJumpShortHeight_s, "CutJumpShortHeight");
    getStaticParam(&mCutJumpSpeedFLSword_s, "CutJumpSpeedFLSword");
    getStaticParam(&mAimDistOffset_s, "AimDistOffset");
    getStaticParam(&mSwingFrameBeforeGround_s, "SwingFrameBeforeGround");
    getStaticParam(&mFallSpAttackHeight_s, "FallSpAttackHeight");
    getStaticParam(&mFallSpAttackRadiusMin_s, "FallSpAttackRadiusMin");
    getStaticParam(&mFallSpAttackRadiusMax_s, "FallSpAttackRadiusMax");
    getStaticParam(&mFallSpAttackRadiusAdd_s, "FallSpAttackRadiusAdd");
    getStaticParam(&mFallSpAttackRadiusAddLSword_s, "FallSpAttackRadiusAddLSword");
    getStaticParam(&mFallSpAttackCheckUnderDist_s, "FallSpAttackCheckUnderDist");
    getStaticParam(&mFallSpLargeAttackRadius_s, "FallSpLargeAttackRadius");
    getStaticParam(&mRumbleType_s, "RumbleType");
    getStaticParam(&mRumblePowerMin_s, "RumblePowerMin");
    getStaticParam(&mRumblePowerMax_s, "RumblePowerMax");
    getStaticParam(&mParashawlInvalidTime_s, "ParashawlInvalidTime");
}

bool PlayerCutJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe9cu, 0x10490f10u, 0x101ca9e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ca9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ca998u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ca988u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ca978u>>(type);
}

void PlayerCutJump::calc_() { botw::abi::tail_call<void>(0x037b84ecu, this); }

void PlayerCutJump::calcCutJump_() {
    botw::abi::call<void>(0x02d88658u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02c6fef8u, this);

    botw::GuestLocal<sead::SafeString> state_str(sead::SafeString::fromGuestAddr(0x101caa50u));
    auto* cur_state = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
    const bool matches_state = cur_state->isEqual(*state_str);
    const f32 c_neg_one = detail::readGlobal<f32>(0x101caa0cu);
    const u32 c_neg_one_bits = detail::readGlobal<u32>(0x101caa0cu);

    if (matches_state) {
        if (botw::abi::call<u32>(0x02de4280u, detail::readPtr(detail::ptrOf(mActor), 0x1298), 3u) ==
                0u ||
            botw::abi::call<u32>(0x02c707f4u, this) != 0u) {
            botw::GuestLocal<sead::SafeString> key_2{};
            initSafeStringPair(key_2.ptr(), 0x101ca960u, 0x101ca964u);
            if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 2u,
                                     0u, 0u, 0u, key_2.ptr(), 1u) != 0u) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101caa5cu), 1u, c_neg_one);
            }
        }
    }

    const f32 c_zero = detail::readGlobal<f32>(0x101caa2cu);
    void* player = detail::ptrOf(mActor);
    if (detail::readField<f32>(player, 0x12fc) > c_zero) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(player, 0x12fc));
    } else if (botw::abi::call<u32>(0x02d82148u, player) == 0u) {
        mStatePad[0] = 1u;
    }

    const u32 c_spd_zero_bits = detail::readGlobal<u32>(0x101ca9f8u);
    const f32 c_one = detail::readGlobal<f32>(0x101caa28u);
    const u32 c_one_bits = detail::readGlobal<u32>(0x101caa28u);
    player = detail::ptrOf(mActor);

    bool check_weapon_scale = false;
    if (detail::readField<u8>(player, 0x12a8) != 0u) {
        detail::writeField<u32>(player, 0x1ae8, c_spd_zero_bits);
        detail::writeField<u32>(player, 0x1ae4, c_spd_zero_bits);
        detail::vcallAt<void>(this, 0x0c, 0x104);
        check_weapon_scale = botw::abi::call<u32>(0x02c19940u, detail::ptrOf(mActor)) != 0u;
    } else {
        bool need_lerp = false;
        const u32 cur_12ec = detail::readField<u32>(player, 0x12ec);
        if (detail::readField<u32>(player, 0x1694) == cur_12ec) {
            if (detail::vcallAt<u32>(player, 0xe8, 0x55c) != 0u) {
                player = detail::ptrOf(mActor);
                const u32 masked = (detail::readField<u32>(player, 0x1694) + 0x80000000u) &
                                   detail::readGlobal<u32>(0x1031c9f4u);
                detail::writeField<u32>(player, 0x1694, masked);
                player = detail::ptrOf(mActor);
                const u32 c_aa30_bits = detail::readGlobal<u32>(0x101caa30u);
                detail::writeField<u32>(player, 0x1ae4, c_aa30_bits);
                detail::writeField<u32>(player, 0x1ae8, c_aa30_bits);
                player = detail::ptrOf(mActor);
            } else {
                player = detail::ptrOf(mActor);
                need_lerp = detail::readField<u32>(player, 0x1694) !=
                            detail::readField<u32>(player, 0x12ec);
            }
        } else {
            need_lerp = detail::readField<u32>(player, 0x1694) != cur_12ec;
        }

        if (need_lerp) {
            botw::GuestLocal<be<u32>> target_dir{};
            *target_dir = detail::readGlobal<u32>(0x101caa34u);
            botw::abi::call<void>(0x037945e8u, detail::fieldPtr(player, 0x1ae4), target_dir.ptr(),
                                  detail::readGlobal<f32>(0x101caa38u));
            player = detail::ptrOf(mActor);
        }

        if (detail::readField<u8>(player, 0x16eb) == 0u) {
            void* dst_player = detail::ptrOf(mActor);
            const u8 ground_flag = botw::abi::call<u8>(0x02da3414u, player);
            detail::writeField<u8>(dst_player, 0x16eb, ground_flag);
            player = detail::ptrOf(mActor);
        }

        botw::GuestLocal<sead::SafeString> key_0{};
        initSafeStringPair(key_0.ptr(), 0x101ca958u, 0x101ca95cu);
        botw::abi::call<void>(0x03712cfcu, detail::readPtr(player, 0x394), 0u, 0u, key_0.ptr());

        if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
            player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x1ae4, c_spd_zero_bits);
            detail::writeField<u32>(player, 0x1ae8, c_spd_zero_bits);
        }

        if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
            player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) & ~2u);
            player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 1u);

            player = detail::ptrOf(mActor);
            if (detail::readField<f32>(player, 0xfd4) > c_zero) {
                detail::writeField<u8>(player, 0xfc4, 1u);
                player = detail::ptrOf(mActor);
            }

            const auto* life_ptr = detail::vcallAt<const be<s32>*>(player, 0xe8, 0x2bc);
            if (life_ptr == nullptr || static_cast<s32>(*life_ptr) > 0) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101caa44u), 1u, c_neg_one);
            } else {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101caa68u), 1u, c_neg_one);
            }

            player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x1ae8, c_spd_zero_bits);
            detail::writeField<u32>(player, 0x1ae4, c_spd_zero_bits);
            player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x854, detail::readField<u32>(player, 0x854) | 1u);
            player = detail::ptrOf(mActor);
            detail::writeField<u8>(player, 0x12a8, 1u);
            player = detail::ptrOf(mActor);
            mStatePad[0] = 0u;
            if ((detail::readField<u32>(player, 0x894) & 0x00020000u) != 0u) {
                detail::writeField<u32>(player, 0x848, detail::readField<u32>(player, 0x848) | 4u);
                player = detail::ptrOf(mActor);
            }

            f32 fall_height =
                detail::readField<f32>(player, 0x1af8) - detail::readField<f32>(player, 0x123c);
            void* sub_mgr = detail::vcallAt<void*>(player, 0xe8, 0x3fc);
            if (detail::vcallAt<s32>(sub_mgr, 0x1c, 0x3c) == 15) {
                fall_height = detail::readGlobal<f32>(0x101caa3cu);
            }

            const f32 base_height =
                detail::readField<f32>(detail::ptrOf(mFallSpAttackHeight_s), 0x0);
            if (fall_height < base_height) {
                fall_height = base_height;
            }

            botw::GuestLocal<sead::Vector3f> hit_pos{};
            const f32 check_dist =
                detail::readField<f32>(detail::ptrOf(mFallSpAttackCheckUnderDist_s), 0x0);
            if (botw::abi::call<u32>(0x02da4c3cu, detail::ptrOf(mActor), hit_pos.ptr(),
                                     check_dist) != 0u) {
                botw::GuestLocal<CutJumpFallAttackArg> attack_arg{};
                detail::writeField<u32>(attack_arg.ptr(), 0x10, c_spd_zero_bits);
                attack_arg->mField00 = -1;
                detail::writeField<u32>(attack_arg.ptr(), 0x0c, c_spd_zero_bits);
                attack_arg->mField04 = 0u;
                detail::writeField<u32>(attack_arg.ptr(), 0x1c, c_spd_zero_bits);
                detail::writeField<u32>(attack_arg.ptr(), 0x14, c_spd_zero_bits);
                detail::writeField<u32>(attack_arg.ptr(), 0x08, c_spd_zero_bits);
                detail::writeField<u32>(attack_arg.ptr(), 0x18, c_spd_zero_bits);
                botw::abi::call<void>(0x0378dca0u, attack_arg->mLink20);

                detail::writeField<u32>(attack_arg.ptr(), 0x08,
                                        detail::readField<u32>(hit_pos.ptr(), 0x0));
                detail::writeField<u32>(attack_arg.ptr(), 0x10,
                                        detail::readField<u32>(hit_pos.ptr(), 0x8));
                detail::writeField<u32>(attack_arg.ptr(), 0x2c, c_one_bits);
                attack_arg->mField3c = 0u;
                attack_arg->mField34 = -1;
                detail::writeField<u32>(attack_arg.ptr(), 0x30, c_one_bits);
                attack_arg->mField00 = 8;
                detail::writeField<u32>(attack_arg.ptr(), 0x0c,
                                        detail::readField<u32>(hit_pos.ptr(), 0x4));
                attack_arg->mField38 = 0u;

                const f32 h_base =
                    detail::readField<f32>(detail::ptrOf(mFallSpAttackHeight_s), 0x0);
                const f32 r_min =
                    detail::readField<f32>(detail::ptrOf(mFallSpAttackRadiusMin_s), 0x0);
                const f32 r_add =
                    detail::readField<f32>(detail::ptrOf(mFallSpAttackRadiusAdd_s), 0x0);
                const f32 r_max =
                    detail::readField<f32>(detail::ptrOf(mFallSpAttackRadiusMax_s), 0x0);
                f32 radius = std::fmaf(fall_height - h_base, r_add, r_min);
                player = detail::ptrOf(mActor);
                const s32 weapon_kind = detail::readField<s32>(player, 0x914);
                if (radius > r_max) {
                    radius = r_max;
                } else if (radius < r_min) {
                    radius = r_min;
                }

                if (weapon_kind == 1) {
                    radius +=
                        detail::readField<f32>(detail::ptrOf(mFallSpAttackRadiusAddLSword_s), 0x0);
                }

                const f32 r_large =
                    detail::readField<f32>(detail::ptrOf(mFallSpLargeAttackRadius_s), 0x0);
                if (!(radius < r_large)) {
                    attack_arg->mField04 = 2u;
                    const f32 cur_r_large =
                        detail::readField<f32>(detail::ptrOf(mFallSpLargeAttackRadius_s), 0x0);
                    const f32 cur_r_max =
                        detail::readField<f32>(detail::ptrOf(mFallSpAttackRadiusMax_s), 0x0);
                    const f32 p_min = detail::readField<f32>(detail::ptrOf(mRumblePowerMin_s), 0x0);
                    const f32 p_max = detail::readField<f32>(detail::ptrOf(mRumblePowerMax_s), 0x0);
                    const f32 power = std::fmaf((radius - cur_r_large) / (cur_r_max - cur_r_large),
                                                p_max - p_min, p_min);
                    const f32 rumble_scale = detail::readGlobal<f32>(0x101caa40u);
                    const u32 rumble_type =
                        detail::readField<u32>(detail::ptrOf(mRumbleType_s), 0x0);
                    botw::abi::call<void>(0x02b7a5bcu, rumble_type, hit_pos.ptr(), 2u, 0u,
                                          detail::globalPtr(0x10549de8u), 1u, power, rumble_scale);
                }

                player = detail::ptrOf(mActor);
                attack_arg->mRadius = radius;
                const u32 slot = botw::abi::call<u32>(0x02da588cu, player);
                botw::abi::call<void>(0x0294caa0u, player, slot, attack_arg.ptr());
                botw::abi::call<void>(0x0378da14u, attack_arg->mLink20);
            }
        }

        check_weapon_scale = botw::abi::call<u32>(0x02c19940u, detail::ptrOf(mActor)) != 0u;
    }

    if (check_weapon_scale) {
        player = detail::ptrOf(mActor);
        void* sub_39c = detail::readPtr(player, 0x39c);
        void* arr_a = detail::readPtr(sub_39c, 0x78);
        const u32 count_a = detail::readField<u32>(arr_a, 0x240);
        void* ptr_a = detail::readPtr(arr_a, 0x244);
        if (count_a > 21u) {
            ptr_a = detail::fieldPtr(ptr_a, 0x54);
        }
        const f32 scale_a = detail::readField<f32>(detail::readPtr(ptr_a, 0x0), 0x61c);

        void* arr_b = detail::readPtr(sub_39c, 0x78);
        const u32 count_b = detail::readField<u32>(arr_b, 0x240);
        void* ptr_b = detail::readPtr(arr_b, 0x244);
        if (count_b > 21u) {
            ptr_b = detail::fieldPtr(ptr_b, 0x54);
        }
        const f32 scale_b = detail::readField<f32>(detail::readPtr(ptr_b, 0x0), 0x64c);

        const f32 combined = scale_a * scale_b;
        detail::writeField<u32>(player, 0x17ec, c_neg_one_bits);
        detail::writeField<f32>(player, 0x17e4, combined);
        detail::writeField<f32>(player, 0x17e8, combined);
    }

    botw::GuestLocal<sead::SafeString> empty_str(sead::SafeString::fromGuestAddr(0x10263a00u));
    botw::GuestLocal<sead::SafeString> key_3_a{};
    initSafeStringPair(key_3_a.ptr(), 0x101ca968u, 0x101ca96cu);
    bool should_finish = false;
    if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 3u,
                             empty_str.ptr(), 0u, 0u, key_3_a.ptr(), 1u) != 0u) {
        botw::abi::call<void>(0x02da3470u, detail::ptrOf(mActor), empty_str.ptr());
        botw::GuestLocal<u8> flags_buf(0x10u);
        player = detail::ptrOf(mActor);
        const u32 slot = botw::abi::call<u32>(0x02da588cu, player);
        const f32 atk_ratio = botw::abi::call<f32>(0x02c6febcu, this);
        botw::abi::call<void>(0x0294d2d4u, player, slot, 0u, empty_str.ptr(), flags_buf.ptr(), 1u,
                              atk_ratio, c_one);
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        should_finish = botw::abi::call<u32>(0x02d72a38u, detail::ptrOf(mActor), 0u, 0u) != 0u;
    } else {
        botw::GuestLocal<sead::SafeString> key_3_b{};
        initSafeStringPair(key_3_b.ptr(), 0x101ca970u, 0x101ca974u);
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 3u, 0u,
                                 0u, 0u, key_3_b.ptr(), 1u) != 0u) {
            player = detail::ptrOf(mActor);
            const u32 slot = botw::abi::call<u32>(0x02da588cu, player);
            botw::GuestLocal<player::WeaponAttackArg> arg{};
            detail::writeField<u32>(arg.ptr(), 0x08, c_one_bits);
            detail::writeField<u32>(arg.ptr(), 0x0c, c_one_bits);
            botw::abi::call<void>(0x0294cbccu, player, slot, arg.ptr());
        }
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        should_finish = botw::abi::call<u32>(0x02d72a38u, detail::ptrOf(mActor), 0u, 0u) != 0u;
    }

    if (should_finish) {
        setFinished();
    }
}

BOTW_EXPORT(0x02c70d88, &PlayerCutJump::calcCutJump_);
BOTW_EXPORT(0x02d03244, &PlayerCutJump::enter_);
BOTW_EXPORT(0x02d032ec, &PlayerCutJump::calc_);
BOTW_EXPORT(0x02c716c0, &PlayerCutJump::loadParams_);

BOTW_EXPORT(0x02c71c88, &PlayerCutJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c71dc8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
