// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRiddenByPlayer.h"

#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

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

BOTW_EXPORT(0x02286660, &HorseRiddenByPlayer::enter_);
BOTW_EXPORT(0x022951f8, &HorseRiddenByPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0229535c, &HorseRiddenByPlayer::init_);
BOTW_EXPORT(0x022943d0, &HorseRiddenByPlayer::loadParams_);

} // namespace uking::action
