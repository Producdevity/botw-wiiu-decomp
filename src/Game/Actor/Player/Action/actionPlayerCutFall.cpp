// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutFall.h"
#include "Game/Actor/Player/playerHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct FallAttackArg {
    be<u32> mField00{};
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
BOTW_CHECK_SIZE(FallAttackArg, 0x40);

void initSafeStringPair(sead::SafeString* out, u32 str_addr, u32 vtbl_addr) {
    detail::writeField<u32>(out, 0x0, detail::readGlobal<u32>(str_addr));
    detail::writeField<u32>(out, 0x4, detail::readGlobal<u32>(vtbl_addr));
}

bool isEquipSwordActor(void* weapon) {
    if (detail::readGlobal<u32>(0x10486440u) == 0u) {
        detail::writeGlobal<u32>(0x10486440u, 1u);
        detail::writeGlobal<u32>(0x104864a4u, 0x101ca270u);
    }
    return weapon != nullptr &&
           detail::vcallAt<u32>(weapon, 0xe8, 0x0c, detail::globalPtr(0x104864a4u)) != 0u;
}

} // namespace

void PlayerCutFall::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);

    void* player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 2u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e0, detail::readField<u32>(player, 0x8e0) | 0x02000000u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e0, detail::readField<u32>(player, 0x8e0) | 0x04000000u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e4, detail::readField<u32>(player, 0x8e4) | 0x20000000u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e8, detail::readField<u32>(player, 0x8e8) | 4u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e8, detail::readField<u32>(player, 0x8e8) | 1u);

    player = detail::ptrOf(mActor);
    if (detail::readField<s32>(player, 0x16dc) == 0x54)
        botw::abi::call<void>(0x03073758u, 0x54u);

    if (!player::isRuneSelected(detail::ptrOf(mActor), player::Rune::RemoteBomb))
        botw::abi::call<void>(0x02d9b938u, detail::ptrOf(mActor), 1u);

    player = detail::ptrOf(mActor);
    const u32 slot = botw::abi::call<u32>(0x02da588cu, player);
    void* equip_mgr = detail::vcallAt<void*>(player, 0xe8, 0x314);
    void* weapon = botw::abi::call<void*>(0x033bccd8u, equip_mgr, slot);
    if (isEquipSwordActor(weapon)) {
        void* as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
        const void* weapon_name = botw::abi::call<const void*>(0x03798bf0u, weapon);
        botw::abi::call<void>(0x0370ee34u, as_ctrl, 0x2cu, weapon_name, 0u);
    }

    const u32 neg_one_bits = detail::readGlobal<u32>(0x101ca2a0u);
    const f32 blend = detail::readGlobal<f32>(0x101ca2a0u);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101ca2a4u), 1u,
                          blend);

    player = detail::ptrOf(mActor);
    detail::writeField<u8>(player, 0x12a8, 0u);
    const u32 invalid_time_bits =
        detail::readField<u32>(detail::ptrOf(mParashawlInvalidTime_s), 0x0);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x1304, neg_one_bits);
    detail::writeField<u32>(player, 0x1300, invalid_time_bits);
    detail::writeField<u32>(player, 0x12fc, invalid_time_bits);
}

void PlayerCutFall::calc_() {
    botw::GuestLocal<sead::SafeString> key_53;
    initSafeStringPair(key_53.ptr(), 0x101ca208u, 0x101ca20cu);
    if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x53u, 0u,
                             0u, 0u, key_53.ptr(), 1u) != 0u) {
        if (player::isRuneSelected(detail::ptrOf(mActor), player::Rune::RemoteBomb)) {
            void* player = detail::ptrOf(mActor);
            if (detail::readField<u32>(player, 0x914) == 0u)
                botw::abi::call<void>(0x02d98a3cu, player);
        }
    }

    void* player = detail::ptrOf(mActor);
    const f32 timer_12fc = detail::readField<f32>(player, 0x12fc);
    const f32 c_zero = detail::readGlobal<f32>(0x101ca2acu);
    if (timer_12fc > c_zero) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(player, 0x12fc));
    } else if (botw::abi::call<u32>(0x02d82148u, player) == 0u) {
        mStatePad[0] = 1u;
    }

    player = detail::ptrOf(mActor);
    const u32 c_zero_bits = detail::readGlobal<u32>(0x101ca2b0u);
    const f32 c_one = detail::readGlobal<f32>(0x101ca2b4u);
    const f32 c_neg_one = detail::readGlobal<f32>(0x101ca2a0u);
    const u32 c_neg_one_bits = detail::readGlobal<u32>(0x101ca2a0u);

    if (detail::readField<u8>(player, 0x12a8) != 0u) {
        detail::writeField<u32>(player, 0x1ae4, c_zero_bits);
        detail::writeField<u32>(player, 0x1ae8, c_zero_bits);

        if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                 0u) != 0u) {
            setFinished();
            return;
        }

        botw::GuestLocal<sead::SafeString> key_2;
        initSafeStringPair(key_2.ptr(), 0x101ca210u, 0x101ca214u);
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 2u, 0u,
                                 0u, 0u, key_2.ptr(), 1u) != 0u) {
            player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x8dc,
                                    detail::readField<u32>(player, 0x8dc) | 0x08000000u);
            mStatePad[0] = 1u;
        }

        botw::GuestLocal<sead::SafeString> key_3;
        initSafeStringPair(key_3.ptr(), 0x101ca218u, 0x101ca21cu);
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 3u, 0u,
                                 0u, 0u, key_3.ptr(), 1u) != 0u) {
            player = detail::ptrOf(mActor);
            const u32 slot = botw::abi::call<u32>(0x02da588cu, player);
            botw::GuestLocal<player::WeaponAttackArg> arg;
            arg->mField08 = c_one;
            arg->mField0c = c_one;
            botw::abi::call<void>(0x0294cbccu, player, slot, arg.ptr());
        }
    } else {
        botw::GuestLocal<sead::SafeString> empty_str(sead::SafeString::fromGuestAddr(0x10263a00u));
        if (botw::abi::call<u32>(0x02d82148u, player) == 0u) {
            botw::GuestLocal<sead::SafeString> key_air;
            initSafeStringPair(key_air.ptr(), 0x101ca210u, 0x101ca214u);
            if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 3u,
                                     empty_str.ptr(), 0u, 0u, key_air.ptr(), 1u) != 0u) {
                botw::abi::call<void>(0x02da3470u, detail::ptrOf(mActor), empty_str.ptr());
                player = detail::ptrOf(mActor);
                const u32 slot = botw::abi::call<u32>(0x02da588cu, player);
                botw::GuestLocal<u8> flags_buf(0x10u);
                botw::abi::call<void>(0x0294d2d4u, player, slot, 2u, 0u, flags_buf.ptr(), 1u, c_one,
                                      c_one);
            }
        } else {
            mStatePad[0] = 0u;
            player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) & ~2u);
            player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 1u);

            player = detail::ptrOf(mActor);
            if (detail::readField<f32>(player, 0xfd4) > c_zero)
                detail::writeField<u8>(player, 0xfc4, 1u);

            player = detail::ptrOf(mActor);
            const auto* life_ptr = detail::vcallAt<const be<s32>*>(player, 0xe8, 0x2bc);
            if (life_ptr == nullptr || static_cast<s32>(*life_ptr) <= 0) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101ca2ccu), 1u, c_neg_one);
                player = detail::ptrOf(mActor);
                detail::writeField<u32>(player, 0x1ae8, c_zero_bits);
                detail::writeField<u32>(player, 0x1ae4, c_zero_bits);
            } else {
                player = detail::ptrOf(mActor);
                if (detail::readField<u32>(player, 0x914) == 0u &&
                    botw::abi::call<u32>(0x02d955e8u, player) != 0u) {
                    botw::abi::call<u32>(0x03713120u, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                         0x42u, 0x1eu, 1u, 0u);
                }
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101ca2c0u), 1u, c_neg_one);
                player = detail::ptrOf(mActor);
                detail::writeField<u32>(player, 0x1ae4, c_zero_bits);
                detail::writeField<u32>(player, 0x1ae8, c_zero_bits);
            }

            player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x854, detail::readField<u32>(player, 0x854) | 1u);
            player = detail::ptrOf(mActor);
            detail::writeField<u8>(player, 0x12a8, 1u);

            player = detail::ptrOf(mActor);
            f32 fall_height =
                detail::readField<f32>(player, 0x1af8) - detail::readField<f32>(player, 0x123c);
            void* sub_3fc = detail::vcallAt<void*>(player, 0xe8, 0x3fc);
            const s32 mat_type = detail::vcallAt<s32>(sub_3fc, 0x1c, 0x3c);
            if (mat_type == 0xf)
                fall_height = detail::readGlobal<f32>(0x101ca2b8u);

            botw::GuestLocal<FallAttackArg> attack_arg;
            attack_arg->mField04 = 0u;
            detail::writeField<u32>(&*attack_arg, 0x08, c_zero_bits);
            detail::writeField<u32>(&*attack_arg, 0x0c, c_zero_bits);
            detail::writeField<u32>(&*attack_arg, 0x10, c_zero_bits);
            detail::writeField<u32>(&*attack_arg, 0x14, c_zero_bits);
            detail::writeField<u32>(&*attack_arg, 0x18, c_zero_bits);
            detail::writeField<u32>(&*attack_arg, 0x1c, c_zero_bits);
            botw::abi::call<void>(0x0378dca0u, attack_arg->mLink20);
            detail::writeField<u32>(&*attack_arg, 0x2c, detail::readGlobal<u32>(0x101ca2b4u));
            detail::writeField<u32>(&*attack_arg, 0x30, detail::readGlobal<u32>(0x101ca2b4u));
            attack_arg->mField34 = -1;
            attack_arg->mField38 = 0u;
            attack_arg->mField3c = 0u;
            attack_arg->mField00 = 8u;

            player = detail::ptrOf(mActor);
            detail::writeField<u32>(&*attack_arg, 0x08, detail::readField<u32>(player, 0x1238));
            detail::writeField<u32>(&*attack_arg, 0x0c, detail::readField<u32>(player, 0x123c));
            detail::writeField<u32>(&*attack_arg, 0x10, detail::readField<u32>(player, 0x1240));

            const f32 min_radius =
                detail::readField<f32>(detail::ptrOf(mFallSpAttackRadiusMin_s), 0x0);
            const f32 max_radius =
                detail::readField<f32>(detail::ptrOf(mFallSpAttackRadiusMax_s), 0x0);
            const f32 base_height =
                detail::readField<f32>(detail::ptrOf(mFallSpAttackHeight_s), 0x0);
            const f32 radius_add =
                detail::readField<f32>(detail::ptrOf(mFallSpAttackRadiusAdd_s), 0x0);
            f32 radius = (fall_height - base_height) * radius_add + min_radius;
            if (radius > max_radius) {
                radius = max_radius;
            } else if (radius < min_radius) {
                radius = min_radius;
            }
            if (detail::readField<s32>(player, 0x914) == 1) {
                radius +=
                    detail::readField<f32>(detail::ptrOf(mFallSpAttackRadiusAddLSword_s), 0x0);
            }
            const f32 large_radius =
                detail::readField<f32>(detail::ptrOf(mFallSpLargeAttackRadius_s), 0x0);
            if (radius >= large_radius) {
                attack_arg->mField04 = 2u;
                const f32 p_min = detail::readField<f32>(detail::ptrOf(mRumblePowerMin_s), 0x0);
                const f32 p_max = detail::readField<f32>(detail::ptrOf(mRumblePowerMax_s), 0x0);
                const f32 power =
                    ((radius - large_radius) / (max_radius - large_radius)) * (p_max - p_min) +
                    p_min;
                const f32 rumble_scale = detail::readGlobal<f32>(0x101ca2bcu);
                const u32 rumble_type = detail::readField<u32>(detail::ptrOf(mRumbleType_s), 0x0);
                botw::abi::call<void>(0x02b7a5bcu, rumble_type, detail::fieldPtr(player, 0x1238),
                                      2u, 0u, detail::globalPtr(0x10549de8u), 1u, power,
                                      rumble_scale);
            }
            attack_arg->mRadius = radius;
            player = detail::ptrOf(mActor);
            const u32 slot = botw::abi::call<u32>(0x02da588cu, player);
            botw::abi::call<void>(0x0294caa0u, player, slot, attack_arg.ptr());
            botw::abi::call<void>(0x0378da14u, attack_arg->mLink20);
        }
    }

    if (botw::abi::call<u32>(0x02c19940u, detail::ptrOf(mActor)) != 0u) {
        player = detail::ptrOf(mActor);
        void* sub_78_a = detail::readPtr(detail::readPtr(player, 0x39c), 0x78);
        void* buf_a = detail::readPtr(sub_78_a, 0x244);
        if (detail::readField<u32>(sub_78_a, 0x240) > 0x15u)
            buf_a = detail::fieldPtr(buf_a, 0x54);
        const f32 val_a = detail::readField<f32>(detail::readPtr(buf_a, 0x0), 0x61c);

        void* sub_78_b = detail::readPtr(detail::readPtr(player, 0x39c), 0x78);
        void* buf_b = detail::readPtr(sub_78_b, 0x244);
        if (detail::readField<u32>(sub_78_b, 0x240) > 0x15u)
            buf_b = detail::fieldPtr(buf_b, 0x54);
        const f32 val_b = detail::readField<f32>(detail::readPtr(buf_b, 0x0), 0x64c);

        const f32 prod = val_a * val_b;
        detail::writeField<u32>(player, 0x17ec, c_neg_one_bits);
        detail::writeField<f32>(player, 0x17e4, prod);
        detail::writeField<f32>(player, 0x17e8, prod);
    }

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x02d72a38u, detail::ptrOf(mActor), 0u, 0u) != 0u)
        setFinished();
}

void PlayerCutFall::loadParams_() {
    getStaticParam(&mParashawlInvalidTime_s, "ParashawlInvalidTime");
    getStaticParam(&mFallSpAttackHeight_s, "FallSpAttackHeight");
    getStaticParam(&mFallSpAttackRadiusMin_s, "FallSpAttackRadiusMin");
    getStaticParam(&mFallSpAttackRadiusMax_s, "FallSpAttackRadiusMax");
    getStaticParam(&mFallSpAttackRadiusAdd_s, "FallSpAttackRadiusAdd");
    getStaticParam(&mFallSpAttackRadiusAddLSword_s, "FallSpAttackRadiusAddLSword");
    getStaticParam(&mFallSpLargeAttackRadius_s, "FallSpLargeAttackRadius");
    getStaticParam(&mRumbleType_s, "RumbleType");
    getStaticParam(&mRumblePowerMin_s, "RumblePowerMin");
    getStaticParam(&mRumblePowerMax_s, "RumblePowerMax");
}

bool PlayerCutFall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe90u, 0x10490f04u, 0x101ca290u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ca280u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ca240u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ca230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ca220u>>(type);
}

bool PlayerCutFall::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

void PlayerCutFall::leave_() {
    constexpr s32 kIsAttacking = 0xfc4;
    detail::writeField<u8>(detail::ptrOf(mActor), kIsAttacking, 0);
    player::endWeaponAttack(detail::ptrOf(mActor));
    player::putRemoteBombAway(mActor);
}

BOTW_EXPORT(0x02c6d58c, &PlayerCutFall::enter_);
BOTW_EXPORT(0x02c6e6f4, &PlayerCutFall::isChangeable);
BOTW_EXPORT(0x02c6e128, &PlayerCutFall::loadParams_);

BOTW_EXPORT(0x02c6e560, &PlayerCutFall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c6e6a0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c6d7f8, &PlayerCutFall::calc_);
BOTW_EXPORT(0x02c6dfa0, &PlayerCutFall::leave_);

} // namespace uking::action
