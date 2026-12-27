// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutTurn.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct CutTurnHitParam {
    be<u32> mField00{};
    be<u32> mField04{};
    be<u32> mField08{};
    be<u32> mField0c{};
    be<s32> mField10{};
    u8 mField14{};
    u8 mPad15[3]{};
    be<u32> mField18{};
    be<u32> mField1c{};
    be<u32> mField20{};
    be<u32> mField24{};
    u8 mField28{};
    u8 mPad29[3]{};
};
BOTW_CHECK_SIZE(CutTurnHitParam, 0x2c);

f32 cutTurnInvSqrt(f32 x, f32 three, f32 half) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

void initCutTurnTag(void* out, u32 lo_addr, u32 hi_addr) {
    detail::writeField<u32>(out, 0x0, detail::readGlobal<u32>(lo_addr));
    detail::writeField<u32>(out, 0x4, detail::readGlobal<u32>(hi_addr));
}

u32 lookupCutTurnAtanIdx(f32 ratio) { return botw::abi::call<u32>(0x030ab9a0u, ratio); }

u32 calcCutTurnAngleOffset(f32 vx, f32 vz, f32 zero) {
    if (vz == zero && vx == zero)
        return 0u;
    if (vz < zero) {
        if (vx < zero) {
            if (vz > vx)
                return 0xc0000000u - lookupCutTurnAtanIdx(vz / vx);
            return lookupCutTurnAtanIdx(vx / vz) + 0x80000000u;
        }
        if (-vz < vx)
            return lookupCutTurnAtanIdx(-(vz / vx)) + 0x40000000u;
        return 0x80000000u - lookupCutTurnAtanIdx(-(vx / vz));
    }
    if (vx < zero) {
        if (vz < -vx)
            return lookupCutTurnAtanIdx(-(vz / vx)) + 0xc0000000u;
        return 0u - lookupCutTurnAtanIdx(-(vx / vz));
    }
    if (vz < vx)
        return 0x40000000u - lookupCutTurnAtanIdx(vz / vx);
    return lookupCutTurnAtanIdx(vx / vz);
}

} // namespace

void PlayerCutTurn::loadParams_() {
    getStaticParam(&mAttackRatioNSword_s, "AttackRatioNSword");
    getStaticParam(&mAttackRatioLSword_s, "AttackRatioLSword");
    getStaticParam(&mAttackRatioSpear_s, "AttackRatioSpear");
    getStaticParam(&mEnergyAttack_s, "EnergyAttack");
    getStaticParam(&mEnergyChargeStart_s, "EnergyChargeStart");
    getStaticParam(&mRangeDiam_s, "RangeDiam");
    getStaticParam(&mRangeDiamAdd_s, "RangeDiamAdd");
    getStaticParam(&mMaxChargeLvNSword_s, "MaxChargeLvNSword");
    getStaticParam(&mRangeDiamAddNSword_s, "RangeDiamAddNSword");
}

void PlayerCutTurn::calc_() {
    void* actor = detail::ptrOf(mActor);
    botw::abi::call<void>(0x02da4a04u, actor);

    const u32 c_b2c8_bits = detail::readGlobal<u32>(0x101cb2c8u);
    const f32 c_b2c8 = std::bit_cast<f32>(c_b2c8_bits);
    actor = detail::ptrOf(mActor);
    if (detail::readField<s32>(actor, 0x914) == 2 && detail::readField<u8>(actor, 0x12a8) == 0u) {
        if (botw::abi::call<s32>(0x0370e3bcu, detail::readPtr(actor, 0x394), 0u, 0u) != 0) {
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 1u);
            actor = detail::ptrOf(mActor);
            const u32 flags840 = detail::readField<u32>(actor, 0x840);
            void* sub394 = detail::readPtr(actor, 0x394);
            if ((flags840 & 0x00800000u) == 0u) {
                botw::abi::call<void>(0x03713120u, sub394, 0x42u, 0x21u, 1u, 0u);
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101cb308u), 1u, c_b2c8);
            } else {
                botw::abi::call<void>(0x03713120u, sub394, 0x42u, 0x21u, 0u, 0u);
                actor = detail::ptrOf(mActor);
                detail::writeField<u32>(actor, 0x8e4,
                                        detail::readField<u32>(actor, 0x8e4) & 0xfffeffffu);
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101cb308u), 1u, c_b2c8);
            }
        }
        actor = detail::ptrOf(mActor);
    }

    botw::GuestLocal<sead::SafeString> hit_name(detail::globalPtr<const char>(0x10263a00u));
    botw::GuestLocal<std::array<be<u32>, 2>> tag_f0{};
    initCutTurnTag(tag_f0.ptr(), 0x101cb1f0u, 0x101cb1f4u);

    if (botw::abi::call<s32>(0x0370f324u, detail::readPtr(actor, 0x394), 3u, hit_name.ptr(), 0u, 0u,
                             tag_f0.ptr(), 1u) != 0) {
        botw::abi::call<void>(0x02da3470u, detail::ptrOf(mActor), hit_name.ptr());
        actor = detail::ptrOf(mActor);
        if (detail::readField<s32>(actor, 0x914) == 2) {
            if ((detail::readField<u32>(actor, 0x840) & 0x00800000u) == 0u) {
                botw::GuestLocal<u8> hit_flag(static_cast<u8>(8u));
                u32 atk_flags = 0x4000000u;
                if (detail::readField<u8>(actor, 0x12a8) != 0u) {
                    *hit_flag = 0x18u;
                    atk_flags = 0x400002u;
                }
                const u32 slot = botw::abi::call<u32>(0x02da588cu, actor);
                const f32 ratio = botw::abi::call<f32>(0x02c741f4u, this);
                const f32 mult = botw::abi::call<f32>(0x02d73724u, detail::ptrOf(mActor));
                const f32 dmg = ratio * mult;
                const f32 range = botw::abi::call<f32>(0x02c7473cu, this);
                botw::abi::call<void>(0x0294d2d4u, actor, slot, atk_flags, hit_name.ptr(),
                                      hit_flag.ptr(), 1u, dmg, range);
            } else {
                const u32 slot = botw::abi::call<u32>(0x02da588cu, actor);
                const f32 ratio = botw::abi::call<f32>(0x02c741f4u, this);
                const f32 mult = botw::abi::call<f32>(0x02d73724u, detail::ptrOf(mActor));
                const f32 dmg = ratio * mult;
                const f32 range = botw::abi::call<f32>(0x02c7473cu, this);
                botw::abi::call<void>(0x0294d2d4u, actor, slot, 0u, hit_name.ptr(), nullptr, 1u,
                                      dmg, range);
            }
        } else {
            botw::GuestLocal<u8> hit_flag(static_cast<u8>(8u));
            if ((detail::readField<u32>(actor, 0x840) & 0x00800000u) == 0u) {
                *hit_flag = 0x18u;
                const u32 slot = botw::abi::call<u32>(0x02da588cu, actor);
                const f32 ratio = botw::abi::call<f32>(0x02c741f4u, this);
                const f32 mult = botw::abi::call<f32>(0x02d73724u, detail::ptrOf(mActor));
                const f32 dmg = ratio * mult;
                const f32 range = botw::abi::call<f32>(0x02c7473cu, this);
                const u32 charge =
                    static_cast<u32>(detail::readField<s32>(detail::ptrOf(mActor), 0x19bc) + 2);
                botw::abi::call<void>(0x0294d048u, actor, slot, 0x400002u, hit_name.ptr(),
                                      hit_flag.ptr(), 1u, 1u, 0u, charge, dmg, range);
            } else {
                const u32 slot = botw::abi::call<u32>(0x02da588cu, actor);
                const f32 ratio = botw::abi::call<f32>(0x02c741f4u, this);
                const f32 mult = botw::abi::call<f32>(0x02d73724u, detail::ptrOf(mActor));
                const f32 dmg = ratio * mult;
                const f32 range = botw::abi::call<f32>(0x02c7473cu, this);
                botw::abi::call<void>(0x0294d048u, actor, slot, 0u, hit_name.ptr(), hit_flag.ptr(),
                                      1u, 1u, 0u, 1u, dmg, range);
            }
        }
    } else {
        botw::GuestLocal<std::array<be<u32>, 2>> tag_f8{};
        initCutTurnTag(tag_f8.ptr(), 0x101cb1f8u, 0x101cb1fcu);
        if (botw::abi::call<s32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 3u,
                                 nullptr, 0u, 0u, tag_f8.ptr(), 1u) != 0) {
            actor = detail::ptrOf(mActor);
            const u32 slot = botw::abi::call<u32>(0x02da588cu, actor);
            const u32 c_b2bc_bits = detail::readGlobal<u32>(0x101cb2bcu);
            botw::GuestLocal<CutTurnHitParam> hit_param{};
            detail::writeField<u32>(hit_param.ptr(), 0x00, 1u);
            detail::writeField<u32>(hit_param.ptr(), 0x04, 0u);
            detail::writeField<u32>(hit_param.ptr(), 0x08, c_b2bc_bits);
            detail::writeField<u32>(hit_param.ptr(), 0x0c, c_b2bc_bits);
            detail::writeField<s32>(hit_param.ptr(), 0x10, -1);
            detail::writeField<u8>(hit_param.ptr(), 0x14, 0u);
            detail::writeField<u32>(hit_param.ptr(), 0x18, 1u);
            detail::writeField<u32>(hit_param.ptr(), 0x1c, 1u);
            detail::writeField<u32>(hit_param.ptr(), 0x20, 0u);
            detail::writeField<u32>(hit_param.ptr(), 0x24, 1u);
            detail::writeField<u8>(hit_param.ptr(), 0x28, 0u);
            botw::abi::call<void>(0x0294cbccu, actor, slot, hit_param.ptr());
        }
    }

    botw::GuestLocal<std::array<be<u32>, 2>> tag_e8{};
    initCutTurnTag(tag_e8.ptr(), 0x101cb1e8u, 0x101cb1ecu);
    if (botw::abi::call<s32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x3bu,
                             nullptr, 0u, 0u, tag_e8.ptr(), 1u) != 0) {
        botw::abi::call<void>(0x02c747b0u, this);
    }

    const void* stick =
        botw::abi::call<const void*>(0x0370eda4u, detail::readPtr(detail::ptrOf(mActor), 0x394));
    const f32 sx = detail::readField<f32>(stick, 0x0);
    const f32 sz = detail::readField<f32>(stick, 0x8);
    const f32 sq_len = std::fmaf(sx, sx, sz * sz);
    const f32 zero = detail::readGlobal<f32>(0x101cb2c4u);
    f32 speed = 0.0f;
    if (sq_len > zero) {
        const f32 three = detail::readGlobal<f32>(0x101cb304u);
        const f32 half = detail::readGlobal<f32>(0x101cb300u);
        speed = cutTurnInvSqrt(sq_len, three, half) * sq_len;
    } else {
        speed = zero * sq_len;
    }

    actor = detail::ptrOf(mActor);
    detail::writeField<f32>(actor, 0x1ae4, speed);
    detail::writeField<f32>(actor, 0x1ae8, speed);

    actor = detail::ptrOf(mActor);
    if (detail::readField<s32>(actor, 0x914) == 2) {
        if (speed != zero) {
            const f32 vx = detail::readField<f32>(stick, 0x0);
            const f32 vz = detail::readField<f32>(stick, 0x8);
            void* target_angle_ptr = detail::fieldPtr(actor, 0x1694);
            const u32 offset_angle = calcCutTurnAngleOffset(vx, vz, zero);
            botw::GuestLocal<be<u32>> base_angle{};
            botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), base_angle.ptr());
            const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
            detail::writeField<u32>(target_angle_ptr, 0x0,
                                    (offset_angle + static_cast<u32>(*base_angle)) & mask);
        }
    } else {
        const f32 scaled =
            detail::readField<f32>(actor, 0x1ae4) * detail::readField<f32>(actor, 0x12b8);
        detail::writeField<f32>(actor, 0x1ae4, scaled);
        detail::writeField<f32>(actor, 0x1ae8, scaled);
    }

    actor = detail::ptrOf(mActor);
    if ((detail::readField<u32>(actor, 0x8e4) & 0x08000000u) != 0u) {
        detail::writeField<f32>(actor, 0x1ae4, zero);
        detail::writeField<f32>(actor, 0x1ae8, zero);
    }

    void* move_ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (move_ctrl != nullptr) {
        botw::GuestLocal<std::array<be<u32>, 3>> pos_bits{};
        if (botw::abi::call<s32>(0x0344a538u, move_ctrl, pos_bits.ptr()) != 0) {
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x12c8, static_cast<u32>((*pos_bits)[0]));
            detail::writeField<u32>(actor, 0x12cc, static_cast<u32>((*pos_bits)[1]));
            detail::writeField<u32>(actor, 0x12d0, static_cast<u32>((*pos_bits)[2]));
        }
        actor = detail::ptrOf(mActor);
        botw::abi::call<void>(0x02d89598u, actor, 0u, detail::readField<f32>(actor, 0x12cc));
    }

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    bool skip_vcall = false;
    if (botw::abi::call<s32>(0x02c19940u, detail::ptrOf(mActor)) != 0) {
        actor = detail::ptrOf(mActor);
        if (detail::readField<s32>(actor, 0x914) == 2 &&
            detail::readField<u8>(actor, 0x12a8) == 0u) {
            skip_vcall = true;
        } else {
            const void* info_a = detail::readPtr(detail::readPtr(actor, 0x39c), 0x78);
            const u32 count_a = detail::readField<u32>(info_a, 0x240);
            const void* arr_a = detail::readPtr(info_a, 0x244);
            if (count_a > 0x15u)
                arr_a = detail::fieldPtr(arr_a, 0x54);
            const f32 val_a = detail::readField<f32>(detail::readPtr(arr_a, 0x0), 0x63c);

            const void* info_b = detail::readPtr(detail::readPtr(actor, 0x39c), 0x78);
            const u32 count_b = detail::readField<u32>(info_b, 0x240);
            const void* arr_b = detail::readPtr(info_b, 0x244);
            if (count_b > 0x15u)
                arr_b = detail::fieldPtr(arr_b, 0x54);
            const f32 val_b = detail::readField<f32>(detail::readPtr(arr_b, 0x0), 0x64c);

            const f32 prod = val_a * val_b;
            detail::writeField<u32>(actor, 0x17ec, c_b2c8_bits);
            detail::writeField<f32>(actor, 0x17e4, prod);
            detail::writeField<f32>(actor, 0x17e8, prod);
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x8e8, detail::readField<u32>(actor, 0x8e8) | 4u);
        }
    }

    actor = detail::ptrOf(mActor);
    if (!skip_vcall && detail::readField<u8>(actor, 0x12a8) != 0u) {
        detail::vcallAt<void>(this, 0xc, 0x104);
        actor = detail::ptrOf(mActor);
    }

    if (botw::abi::call<s32>(0x02d72a38u, actor, 0u, 0u) != 0) {
        detail::setFinished(this);
    }
}

bool PlayerCutTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fea8u, 0x10490f24u, 0x101cb2a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cb298u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cb220u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cb210u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cb200u>>(type);
}

bool PlayerCutTurn::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c74884, &PlayerCutTurn::calc_);
BOTW_EXPORT(0x02c75aa4, &PlayerCutTurn::isChangeable);
BOTW_EXPORT(0x02c75328, &PlayerCutTurn::loadParams_);

BOTW_EXPORT(0x02c75910, &PlayerCutTurn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c75a50, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
