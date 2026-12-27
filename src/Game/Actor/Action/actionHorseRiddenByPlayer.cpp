// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRiddenByPlayer.h"

#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionHorseAnimalHelpers.h"

namespace uking::action {

namespace {

[[maybe_unused]] bool checkHorseDynamicCast(const void* obj, u32 guard_addr, u32 type_addr,
                                            u32 parent_addr) {
    if (detail::readGlobal<u32>(guard_addr) == 0u) {
        detail::writeGlobal<u32>(guard_addr, 1u);
        detail::writeGlobal<u32>(type_addr, parent_addr);
    }
    if (obj == nullptr)
        return false;
    return detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(type_addr)) != 0u;
}

} // namespace

bool HorseRiddenByPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489480u, 0x1048947cu, 0x1006cd34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006cd24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006cd14u>>(type);
}

bool HorseRiddenByPlayer::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void HorseRiddenByPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.setDirect(static_cast<u8>(mFlags.getDirect() | 4u));
    void* horse_unit = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x41c);
    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    const f32 zero_f = detail::readGlobal<f32>(0x1006cbdcu);
    if (phys != nullptr) {
        botw::abi::call<void>(0x033a7118u, detail::fieldPtr(this, 0x98));
        botw::abi::call<void>(0x033a7118u, detail::fieldPtr(this, 0xe8));
        const f32 speed = botw::abi::call<f32>(0x0344a2c0u, phys);
        detail::writeField<u32>(this, 0x28c, 0u);
        detail::writeField<f32>(this, 0x1d4, (speed >= 0.0f) ? speed : zero_f);
    } else {
        detail::writeField<f32>(this, 0x1d4, zero_f);
        detail::writeField<u32>(this, 0x28c, 0u);
    }
    detail::writeField<u8>(this, 0x28b, 0u);

    void* rigid = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    const f32 one_f = detail::readGlobal<f32>(0x1006ce58u);
    if (rigid != nullptr) {
        detail::writeField<f32>(this, 0x228, detail::readField<f32>(rigid, 0x260));
        const f32 inv_mass = one_f / detail::readField<f32>(rigid, 0x264);
        const f32 limit = detail::readGlobal<f32>(0x1006ce74u);
        if (inv_mass == inv_mass && std::fabs(inv_mass) <= limit &&
            detail::readField<f32>(rigid, 0x260) != inv_mass) {
            botw::abi::call<void>(0x030bb668u, detail::fieldPtr(rigid, 0x198));
            detail::writeField<f32>(rigid, 0x260, inv_mass);
            detail::writeField<u32>(rigid, 0x1d4, detail::readField<u32>(rigid, 0x1d4) | 0x10u);
            botw::abi::call<void>(0x030bb69cu, detail::fieldPtr(rigid, 0x198));
        }
        botw::abi::call<void>(0x030bb668u, detail::fieldPtr(rigid, 0x198));
        detail::writeField<u32>(rigid, 0x1d4, detail::readField<u32>(rigid, 0x1d4) | 0x00010000u);
        detail::writeField<u32>(rigid, 0x1d4, detail::readField<u32>(rigid, 0x1d4) & 0xffdfefffu);
        detail::writeField<u8>(rigid, 0x248, 0u);
        if (detail::readGlobal<u32>(0x10485d38u) == 0u) {
            detail::writeGlobal<u32>(0x10485d38u, 1u);
            detail::writeGlobal<u32>(0x10486b1cu, 0x7fc00000u);
        }
        const u32 nan1 = detail::readGlobal<u32>(0x10486b1cu);
        detail::writeField<u32>(rigid, 0x15c, nan1);
        detail::writeField<u32>(rigid, 0x160, nan1);
        detail::writeField<u32>(rigid, 0x164, nan1);
        if (detail::readGlobal<u32>(0x10485d38u) == 0u) {
            detail::writeGlobal<u32>(0x10485d38u, 1u);
            detail::writeGlobal<u32>(0x10486b1cu, 0x7fc00000u);
        }
        const u32 nan2 = detail::readGlobal<u32>(0x10486b1cu);
        detail::writeField<f32>(rigid, 0x1f0, zero_f);
        detail::writeField<u32>(rigid, 0x168, nan2);
        detail::writeField<f32>(rigid, 0x1f4, zero_f);
        detail::writeField<u32>(rigid, 0x16c, nan2);
        detail::writeField<f32>(rigid, 0x1f8, zero_f);
        detail::writeField<u32>(rigid, 0x170, nan2);
        detail::writeField<u8>(rigid, 0x197, 0u);
        detail::writeField<f32>(rigid, 0x280, zero_f);
        botw::abi::call<void>(0x030bb69cu, detail::fieldPtr(rigid, 0x198));
    }

    const f32 c_ce78 = detail::readGlobal<f32>(0x1006ce78u);
    const f32 c_ce7c = detail::readGlobal<f32>(0x1006ce7cu);
    const f32 c_ce80 = detail::readGlobal<f32>(0x1006ce80u);
    detail::writeField<f32>(this, 0x18c, zero_f);
    detail::writeField<f32>(this, 0x1cc, c_ce78);
    detail::writeField<f32>(this, 0x1b4, zero_f);
    detail::writeField<f32>(this, 0x1dc, zero_f);
    detail::writeField<f32>(this, 0x17c, zero_f);
    detail::writeField<f32>(this, 0x1e4, c_ce7c);
    detail::writeField<f32>(this, 0x180, zero_f);
    detail::writeField<f32>(this, 0x1e8, c_ce7c);
    detail::writeField<f32>(this, 0x160, zero_f);
    detail::writeField<f32>(this, 0x1ec, c_ce7c);
    detail::writeField<f32>(this, 0x150, zero_f);
    detail::writeField<f32>(this, 0x1f0, c_ce7c);
    detail::writeField<f32>(this, 0x1fc, c_ce7c);
    detail::writeField<f32>(this, 0x1e0, zero_f);
    detail::writeField<f32>(this, 0x200, c_ce7c);
    detail::writeField<f32>(this, 0x1f4, c_ce7c);
    detail::writeField<f32>(this, 0x1a8, zero_f);
    detail::writeField<f32>(this, 0x1c0, one_f);
    detail::writeField<f32>(this, 0x1f8, c_ce7c);
    detail::writeField<f32>(this, 0x198, zero_f);
    detail::writeField<f32>(this, 0x154, zero_f);
    detail::writeField<f32>(this, 0x158, zero_f);
    detail::writeField<f32>(this, 0x184, zero_f);
    detail::writeField<f32>(this, 0x20c, c_ce80);
    detail::writeField<f32>(this, 0x210, c_ce7c);
    detail::writeField<f32>(this, 0x204,
                            -static_cast<f32>(*detail::ptrOf(mChargeRecoveryFrames_s)));
    detail::writeField<f32>(this, 0x208, c_ce7c);

    void* sub39c = detail::readPtr(detail::ptrOf(mActor), 0x39c);
    void* sub78 = detail::readPtr(sub39c, 0x78);
    void* arr = detail::readPtr(sub78, 0x244);
    if (detail::readField<u32>(sub78, 0x240) > 47u)
        arr = detail::fieldPtr(arr, 0xbc);
    void* elem47 = detail::readPtr(arr, 0);
    f32 val_214 = c_ce80;
    if (elem47 != nullptr) {
        const f32 min_v = detail::readField<f32>(elem47, 0x70);
        const f32 max_v = detail::readField<f32>(elem47, 0x80);
        if (max_v > min_v) {
            const f32 neg_max = -max_v;
            const f32 neg_min = -min_v;
            const f32 diff = neg_min - neg_max;
            const u32 rng = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
            const u32 bits = (rng >> 9) | 0x3f800000u;
            f32 unit_f{};
            std::memcpy(&unit_f, &bits, sizeof(unit_f));
            val_214 = std::fma(unit_f - one_f, diff, neg_max);
        }
    }
    detail::writeField<f32>(this, 0x21c, zero_f);
    detail::writeField<f32>(this, 0x214, val_214);
    detail::writeField<f32>(this, 0x218, zero_f);
    detail::writeField<f32>(this, 0x224, zero_f);
    detail::writeField<f32>(this, 0x220, zero_f);

    u16 state_288 = 0u;
    if (horse_unit != nullptr)
        state_288 = static_cast<u16>(detail::vcallAt<u32>(horse_unit, 0xfc, 0x9c));
    detail::writeField<u32>(this, 0x22c, 0u);
    detail::writeField<f32>(this, 0x230, zero_f);
    detail::writeField<u16>(this, 0x288, state_288);
    detail::writeField<u8>(this, 0x28a, 0xffu);
    detail::writeField<f32>(this, 0x234, one_f);
    detail::writeField<f32>(this, 0x238, zero_f);

    if (horse_unit != nullptr) {
        if (botw::abi::call<u32>(0x0331df04u, detail::fieldPtr(horse_unit, 0x100)) != 0u) {
            const f32 fam = detail::vcallAt<f32>(horse_unit, 0xfc, 0xfc);
            if (fam == zero_f) {
                u8 b = detail::readField<u8>(horse_unit, 0x0f);
                if (b == 0u)
                    b = detail::readField<u8>(horse_unit, 0x0d);
                if (b != 0u) {
                    detail::writeField<u32>(this, 0x28c,
                                            detail::readField<u32>(this, 0x28c) | 0x4000u);
                }
            }
        }
        botw::abi::call<void>(0x032ffb74u, detail::fieldPtr(horse_unit, 8));
        detail::writeField<f32>(horse_unit, 0x1cc, zero_f);
    }

    void* actor = detail::ptrOf(mActor);
    if (checkHorseDynamicCast(actor, 0x1048688cu, 0x104868f0u, 0x1006cd54u)) {
        botw::abi::call<void>(0x032e6014u, actor, 0u);
    }
}

void HorseRiddenByPlayer::calc_() {
    botw::GuestLocal<detail::LocalStorage<0x228u>> ctx{};
    std::memset(ctx.ptr(), 0, 0x228u);

    void* actor = detail::ptrOf(mActor);
    void* horse_unit = detail::vcallAt<void*>(actor, 0xe8, 0x41c);
    void* phys = botw::abi::call<void*>(0x037966a8u, actor);
    void* rigid = detail::vcallAt<void*>(actor, 0xe8, 0x16c);

    detail::writePtr(ctx.ptr(), 0x00, horse_unit);
    detail::writePtr(ctx.ptr(), 0x04, phys);
    detail::writePtr(ctx.ptr(), 0x08, rigid);

    const u32 zero_bits = detail::readGlobal<u32>(0x1006cbdcu);
    const f32 zero_f = detail::bitsToFloat(zero_bits);
    detail::writeField<u32>(ctx.ptr(), 0x48, zero_bits);
    detail::writeField<u32>(ctx.ptr(), 0x4c, zero_bits);
    botw::abi::call<void>(0x0420cbd8u, detail::fieldPtr(ctx.ptr(), 0x50), 8u, 0x34u, 0x02294e70u);
    botw::abi::call<void>(0x04211384u, detail::fieldPtr(ctx.ptr(), 0x1f0), 0x20u);
    detail::writeField<u32>(ctx.ptr(), 0x210, zero_bits);
    botw::abi::call<void>(0x04211384u, detail::fieldPtr(ctx.ptr(), 0x214), 0x0cu);
    botw::abi::call<void>(0x04211384u, detail::fieldPtr(ctx.ptr(), 0x220), 3u);
    detail::writeField<u32>(ctx.ptr(), 0x224, 0u);

    if (horse_unit == nullptr || phys == nullptr || rigid == nullptr) {
        detail::setFailed(this);
        return;
    }

    u32 flags_28c = detail::readField<u32>(this, 0x28c) & 0xfffd7fffu;
    detail::writeField<u32>(this, 0x28c, flags_28c);
    if (((detail::readField<u32>(horse_unit, 0x00) >> 12) & 1u) != 0u) {
        const f32 rec_frames = static_cast<f32>(*detail::ptrOf(mChargeRecoveryFrames_s));
        detail::writeField<u32>(this, 0x208, detail::readGlobal<u32>(0x1006ce7cu));
        detail::writeField<f32>(this, 0x204, -rec_frames);
        const u32 st_288 = detail::vcallAt<u32>(horse_unit, 0xfc, 0x9c);
        flags_28c = detail::readField<u32>(this, 0x28c);
        detail::writeField<u16>(this, 0x288, static_cast<u16>(st_288));
    }

    const u32 hu_108 = detail::readField<u32>(horse_unit, 0x108);
    void* actor_4fc = detail::readPtr(actor, 0x4fc);
    const bool actor_ok =
        (detail::readField<u32>(actor, 0xfc) == 0u) &&
        (actor_4fc == nullptr || ((detail::readField<u32>(actor_4fc, 0x00) >> 17) & 1u) == 0u);
    if (actor_ok && (hu_108 & 0x28u) == 0u) {
        detail::writeField<u32>(this, 0x28c, flags_28c & ~0x03000000u);
    } else if (((flags_28c >> 25) & 1u) == 0u) {
        if ((hu_108 & 4u) != 0u) {
            detail::writeField<u32>(this, 0x28c, (flags_28c & ~0x01000000u) | 0x02000000u);
        } else {
            botw::abi::call<void>(0x0330beacu, actor, ((flags_28c >> 24) & 1u) ^ 1u);
            detail::writeField<u32>(this, 0x28c, detail::readField<u32>(this, 0x28c) | 0x01000000u);
            botw::abi::call<void>(0x02286af8u, this, horse_unit);
            return;
        }
    }

    actor = detail::ptrOf(mActor);
    botw::abi::call<void>(0x03309c1cu, horse_unit, detail::readPtr(actor, 0x394), phys);
    const f32 spd_raw = botw::abi::call<f32>(0x0344a2c0u, phys);
    const f32 spd = (spd_raw >= 0.0f) ? spd_raw : zero_f;
    botw::abi::call<void>(0x032f6114u, detail::fieldPtr(this, 0x1d0), spd);

    u32 gear_cur = detail::readField<u8>(horse_unit, 0x0f);
    u32 gear_sub = detail::readField<u8>(horse_unit, 0x0e);
    if (gear_cur == 0u)
        gear_cur = detail::readField<u8>(horse_unit, 0x0d);
    void* arr_f4 = detail::readPtr(horse_unit, 0xf4);
    if (gear_cur == 0u || arr_f4 == nullptr) {
        const f32 speed_arg =
            detail::readGlobal<f32>(0x1054d580u) * detail::readField<f32>(horse_unit, 0xec);
        botw::abi::call<void>(0x02286e38u, this, phys, speed_arg);
        botw::abi::call<void>(0x02286e48u, this, horse_unit, detail::fieldPtr(ctx.ptr(), 0x0c));
    } else {
        if (!(static_cast<s32>(gear_sub) < detail::readField<s32>(horse_unit, 0xf8)))
            gear_sub = 0u;
        const s32 elem_off = static_cast<s32>(gear_cur) * 8 + static_cast<s32>(gear_sub) * 32 - 4;
        const f32 speed_arg =
            detail::readField<f32>(arr_f4, elem_off) * detail::readField<f32>(horse_unit, 0xec);
        botw::abi::call<void>(0x02286e38u, this, phys, speed_arg);
        botw::abi::call<void>(0x02286e48u, this, horse_unit, detail::fieldPtr(ctx.ptr(), 0x0c));
    }

    u32 b_0f = detail::readField<u8>(horse_unit, 0x0f);
    if (b_0f == 0u)
        b_0f = detail::readField<u8>(horse_unit, 0x0d);
    detail::writeField<u32>(ctx.ptr(), 0x28, b_0f);

    detail::writeField<u32>(ctx.ptr(), 0x2c, botw::abi::call<u32>(0x02287ad0u, this, ctx.ptr()));
    botw::abi::call<void>(0x02288b7cu, this, ctx.ptr());
    const u32 flags_a = detail::readField<u32>(this, 0x28c);
    detail::writeField<u32>(this, 0x28c, flags_a & 0xffbfffffu);

    if (botw::abi::call<u32>(0x02289ca0u, this, ctx.ptr()) != 0u) {
        detail::writeField<u32>(ctx.ptr(), 0x2c, 0u);
        void* actor_a = detail::ptrOf(mActor);
        detail::writeField<u32>(this, 0x28c, detail::readField<u32>(this, 0x28c) | 0x8000u);
        botw::GuestLocal<sead::Vector3f> pos{};
        detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(actor_a, 0x204));
        detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(actor_a, 0x214));
        detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(actor_a, 0x224));
        botw::GuestLocal<detail::LocalStorage<0x40>> buf_294{};
        botw::abi::call<void>(
            0x036214a4u, buf_294.ptr(), 2u, pos.ptr(), 0u, 0u, detail::globalPtr(0x10549de8u), 1u,
            detail::readGlobal<f32>(0x1006ce58u), detail::readGlobal<f32>(0x1006cfa4u));
        botw::abi::call<void>(0x0361fbb8u, detail::readGlobalPtr(0x1047b444u), buf_294.ptr());
    } else if (((flags_a >> 22) & 1u) != 0u ||
               botw::abi::call<u32>(0x02289e4cu, this, ctx.ptr()) != 0u) {
        detail::writeField<u32>(ctx.ptr(), 0x2c, 0u);
    }

    if (detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u)
        return;

    botw::abi::call<void>(0x0228f384u, this, ctx.ptr());
    botw::abi::call<void>(0x02290d68u, this, ctx.ptr());

    u32 res_2b1c = 0u;
    if (detail::readField<u32>(ctx.ptr(), 0x28) == detail::readField<u32>(ctx.ptr(), 0x2c)) {
        if (detail::readField<u32>(ctx.ptr(), 0x2c) == 4u &&
            detail::readGlobal<u32>(0x104862f8u) == 0u) {
            detail::writeGlobal<u32>(0x104862f8u, 1u);
            detail::writeGlobal<u32>(0x10489470u, 0u);
            detail::writeGlobal<u32>(0x10489474u, 0u);
            void* lock_obj = botw::abi::call<void*>(0x030ac77cu);
            botw::abi::call<void>(0x030bb668u, lock_obj);
            if (detail::readGlobal<u32>(0x10489474u) == 0u) {
                if (detail::readGlobal<u32>(0x104862f4u) == 0u) {
                    detail::writeGlobal<u32>(0x10489458u, 0u);
                    detail::writeGlobal<u32>(0x1048945cu, 1u);
                    detail::writeGlobal<u32>(0x10489460u, 3u);
                    detail::writeGlobal<u32>(0x10489464u, 0xffffffffu);
                    detail::writeGlobal<u32>(0x10489468u, 0xfffffffcu);
                    detail::writeGlobal<u32>(0x1048946cu, 0xfffffffeu);
                    detail::writeGlobal<u32>(0x104862f4u, 1u);
                }
                detail::writeGlobal<u32>(0x10489470u, 6u);
                detail::writeGlobal<u32>(0x10489474u, 0x10489458u);
            }
            botw::abi::call<void>(0x030bb69cu, lock_obj);
        }
        res_2b1c = botw::abi::call<u32>(0x02292b1cu, this, ctx.ptr());
    } else {
        botw::GuestLocal<be<u32>> arg_a(0u);
        botw::GuestLocal<be<u32>> arg_b(detail::readField<u32>(ctx.ptr(), 0x2c));
        botw::abi::call<void>(0x032e1190u, horse_unit, arg_a.ptr(), arg_b.ptr());
        res_2b1c = botw::abi::call<u32>(0x02292b1cu, this, ctx.ptr());
    }

    if (res_2b1c != 0u && ((detail::readField<u32>(horse_unit, 0x00) >> 10) & 1u) != 0u) {
        detail::writeField<u32>(horse_unit, 0x100,
                                detail::readField<u32>(horse_unit, 0x100) | 0x400u);
        detail::setFailed(this);
    }

    botw::abi::call<void>(0x02292ca8u, this, ctx.ptr());
    botw::abi::call<void>(0x02292e54u, this, ctx.ptr());
    botw::abi::call<void>(0x022936fcu, this, ctx.ptr());
    botw::abi::call<void>(0x02286af8u, this, horse_unit);
    botw::abi::call<void>(0x02b11440u, detail::readPtr(detail::ptrOf(mActor), 0x394));

    if (detail::readField<u32>(ctx.ptr(), 0x28) == 3u &&
        detail::readField<u32>(ctx.ptr(), 0x2c) == 4u) {
        if (void* mgr = detail::readGlobalPtr(0x10463fe8u)) {
            botw::GuestLocal<be<u32>> one(1u);
            botw::abi::call<void>(0x02daa580u, mgr, one.ptr());
        }
    }
}

void HorseRiddenByPlayer::loadParams_() {
    getStaticParam(&mMaxAcceleration_s, "MaxAcceleration");
    getStaticParam(&mSlideToCurveRatio_s, "SlideToCurveRatio");
    getStaticParam(&mTiredFramesAfterGearTop_s, "TiredFramesAfterGearTop");
    getStaticParam(&mCheckFramesSootheAtFirstRun_s, "CheckFramesSootheAtFirstRun");
    getStaticParam(&mCheckFramesSootheAfterRun_s, "CheckFramesSootheAfterRun");
    getStaticParam(&mCheckFramesSootheAfterGearTop_s, "CheckFramesSootheAfterGearTop");
    getStaticParam(&mCheckFramesSootheAfterJump_s, "CheckFramesSootheAfterJump");
    getStaticParam(&mCheckFramesSootheAfterResist_s, "CheckFramesSootheAfterResist");
    getStaticParam(&mCheckFramesAccInputAfterResist_s, "CheckFramesAccInputAfterResist");
    getStaticParam(&mMinFramesForRunSoothe_s, "MinFramesForRunSoothe");
    getStaticParam(&mFamiliarityEffectDelayFrames_s, "FamiliarityEffectDelayFrames");
    getStaticParam(&mChargeRecoveryFrames_s, "ChargeRecoveryFrames");
    getStaticParam(&mChargeRecoveryFramesSecondly_s, "ChargeRecoveryFramesSecondly");
    getStaticParam(&mChargePenaltyFrames_s, "ChargePenaltyFrames");
    getStaticParam(&mSwitchFramesByTemperature_s, "SwitchFramesByTemperature");
    getStaticParam(&mForwardBentFramesAtGearTop_s, "ForwardBentFramesAtGearTop");
    getStaticParam(&mFallHeightForPlayingAS_s, "FallHeightForPlayingAS");
    getStaticParam(&mFallHeightForPlayingASInRunning_s, "FallHeightForPlayingASInRunning");
    getStaticParam(&mFallRayCastLength_s, "FallRayCastLength");
    getStaticParam(&mFamiliarityThresholdOfRailTrace_s, "FamiliarityThresholdOfRailTrace");
    getStaticParam(&mFamiliarityThresholdOfResist_s, "FamiliarityThresholdOfResist");
    getStaticParam(&mFamiliarityThresholdOfWaitAngry_s, "FamiliarityThresholdOfWaitAngry");
    getStaticParam(&mResistGearDownProbability_s, "ResistGearDownProbability");
    getStaticParam(&mResistChangeSteeringProbability_s, "ResistChangeSteeringProbability");
    getStaticParam(&mResistChangeSteeringMinFrames_s, "ResistChangeSteeringMinFrames");
    getStaticParam(&mResistChangeSteeringMaxFrames_s, "ResistChangeSteeringMaxFrames");
    getStaticParam(&mResistChangeSteeringInputRange_s, "ResistChangeSteeringInputRange");
    getStaticParam(&mFramesPlayAngryWhileResist_s, "FramesPlayAngryWhileResist");
    getStaticParam(&mDelayFramesResistGearDown_s, "DelayFramesResistGearDown");
    getStaticParam(&mDelayFramesResistChangeSteering_s, "DelayFramesResistChangeSteering");
    getStaticParam(&mStressDecBySoothe_s, "StressDecBySoothe");
    getStaticParam(&mStressIncByImpossibleAcc_s, "StressIncByImpossibleAcc");
    getStaticParam(&mStressIncByEnemy_s, "StressIncByEnemy");
    getStaticParam(&mStressIncByDamage_s, "StressIncByDamage");
}

void HorseRiddenByPlayer::leave_() {
    void* actor = detail::ptrOf(mActor);
    if (void* rider = detail::vcallAt<void*>(actor, 0xe8, 0x16c)) {
        const f32 val = detail::readField<f32>(this, 0x228);
        if (!std::isnan(val) && std::fabs(val) <= 3.402823466e+38f &&
            detail::readField<f32>(rider, 0x260) != val) {
            void* lock = detail::fieldPtr(rider, 0x198);
            botw::abi::call<void>(0x030bb668u, lock);
            detail::writeField<f32>(rider, 0x260, val);
            const u32 bits = detail::readField<u32>(rider, 0x1d4);
            detail::writeField<u32>(rider, 0x1d4, bits | 0x10u);
            botw::abi::call<void>(0x030bb69cu, lock);
        }
        if (void* nav = botw::abi::call<void*>(0x037966a8u, actor)) {
            botw::abi::call<void>(0x03467cfcu, rider, detail::fieldPtr(nav, 0x34));
        }
    }

    if (void* comp = detail::vcallAt<void*>(actor, 0xe8, 0x41c)) {
        botw::abi::call<void>(0x032e0808u, comp);
        botw::abi::call<void>(0x0330008cu, detail::fieldPtr(comp, 0x08));

        auto* s0 = detail::globalPtr<const sead::SafeString>(0x1054d5f0u);
        auto* s1 = detail::globalPtr<const sead::SafeString>(0x1054d5f8u);
        auto* s2 = detail::globalPtr<const sead::SafeString>(0x1054d608u);
        auto* s3 = detail::globalPtr<const sead::SafeString>(0x1054d610u);
        s0->callAssureTermination();
        s1->callAssureTermination();
        s2->callAssureTermination();
        s3->callAssureTermination();
        botw::abi::call<void>(0x02294d58u, comp, s0->cstr(), s1->cstr(), s2->cstr(), s3->cstr(),
                              0u);

        if (((detail::readField<u32>(this, 0x28c) >> 13) & 1u) != 0u) {
            botw::abi::call<void>(0x032fe034u, detail::fieldPtr(comp, 0x08),
                                  detail::globalPtr(0x1054d620u), 0u);
        } else if (detail::readField<u8>(comp, 0x0f) == 0u &&
                   detail::readField<u8>(comp, 0x0d) == 0u) {
            const f32 speed = detail::vcallAt<f32>(comp, 0xfc, 0xfc);
            if (speed < static_cast<f32>(*detail::ptrOf(mFamiliarityThresholdOfWaitAngry_s))) {
                const auto* cur_as = botw::abi::call<const sead::SafeString*>(
                    0x0370e458u, detail::readPtr(actor, 0x394), 0u, 0u);
                auto* target = detail::globalPtr<const sead::SafeString>(0x1054d670u);
                if (!horse_detail::safeStringEqual(*cur_as, *target)) {
                    target->callAssureTermination();
                    if (botw::abi::call<u32>(0x02294de4u, comp, target->cstr(), 0u) == 0u) {
                        botw::abi::call<void>(0x032fe034u, detail::fieldPtr(comp, 0x08),
                                              detail::globalPtr(0x1054d6e0u), 0u);
                    }
                }
            }
        }
    }

    if (void* horse =
            dynamicCastActor<void, 0x1048688cu, 0x104868f0u, 0x1006cd54u>(detail::ptrOf(mActor))) {
        botw::abi::call<void>(0x032e6014u, horse, 1u);
    }
}

BOTW_EXPORT(0x02286660, &HorseRiddenByPlayer::enter_);
BOTW_EXPORT(0x02293904, &HorseRiddenByPlayer::calc_);
BOTW_EXPORT(0x02294070, &HorseRiddenByPlayer::leave_);
BOTW_EXPORT(0x022951f8, &HorseRiddenByPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0229535c, &HorseRiddenByPlayer::init_);
BOTW_EXPORT(0x022943d0, &HorseRiddenByPlayer::loadParams_);

} // namespace uking::action
