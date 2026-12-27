// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideLoopAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct HorseRideLoopAttackOffParam {
    be<u32> field00{};
    be<u32> field04{};
    be<f32> field08{};
    be<f32> field0c{};
    be<s32> field10{};
    be<u8> flag14{};
    u8 pad15[3]{};
    be<u32> field18{};
    be<u32> field1c{};
    be<u32> field20{};
    be<u32> field24{};
    be<u8> flag28{};
    u8 pad29[3]{};
};
BOTW_CHECK_SIZE(HorseRideLoopAttackOffParam, 0x2c);

} // namespace

bool HorseRideLoopAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489548u, 0x1048954cu, 0x1006e558u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006e548u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006e538u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006e528u>>(type);
}

bool HorseRideLoopAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02296accu, this, heap);
}

void HorseRideLoopAttack::loadParams_() {
    botw::abi::call<void>(0x02296ae0u, this); // base::loadParams_
    getStaticParam(&mLoopAttackTime_s, "LoopAttackTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIsFinishByAtHit_s, "IsFinishByAtHit");
    getStaticParam(&mIsNoRodAttack_s, "IsNoRodAttack");
    getStaticParam(&mFinishAS_s, "FinishAS");
    getStaticParam(&mASName_s, "ASName");
}

void HorseRideLoopAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02296ad4u, this, params);
    void* ptr_1 = detail::readPtr(this, 0x30);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        u8 val_4 = detail::readField<u8>(this, 0xb);
        detail::writeField<f32>(this, 0x3c, 0.0f);
        detail::writeField<u8>(this, 0xb, static_cast<u8>((val_4 & 0xfffffffbu)));
        detail::writeField<f32>(this, 0x40, 1.0f);
        detail::writeField<u32>(this, 0x44, static_cast<u32>(0u));
        detail::writeField<f32>(this, 0x38, 0.0f);
        return;
    }
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_5 = detail::readField<u32>(this, 0x30);
    botw::abi::call<void>(0x02296894u, this, val_5, 1u);
    u8 val_6 = detail::readField<u8>(this, 0xb);
    detail::writeField<f32>(this, 0x3c, 0.0f);
    detail::writeField<u8>(this, 0xb, static_cast<u8>((val_6 & 0xfffffffbu)));
    detail::writeField<f32>(this, 0x40, 1.0f);
    detail::writeField<u32>(this, 0x44, static_cast<u32>(0u));
    detail::writeField<f32>(this, 0x38, 0.0f);
}

void HorseRideLoopAttack::calc_() {
    botw::abi::call<void>(0x02296ad8u, this);
    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::SafeString> event_name(detail::globalPtr<const char>(0x10263a00u));
    const u32 active = botw::abi::call<u32>(0x02953430u, actor, event_name.ptr(), 0u, 0u);
    const f32 k_f = detail::readGlobal<f32>(0x1006e57cu);
    if (active != 0u) {
        const bool no_rod = detail::readBool(*detail::ptrOf(mIsNoRodAttack_s));
        const s32 weapon_idx = static_cast<s32>(*detail::ptrOf(mWeaponIdx_s));
        if (no_rod) {
            botw::abi::call<void>(0x0294d2d4u, actor, weapon_idx, 1u, event_name.ptr(), 0u, 1u, k_f,
                                  k_f);
        } else {
            botw::abi::call<void>(0x0294d048u, actor, weapon_idx, 1u, event_name.ptr(), 0u, 1u, 1u,
                                  0u, 1u, k_f, k_f);
        }
    } else if (botw::abi::call<u32>(0x02953484u, actor, 0u, 0u, 0u) != 0u) {
        const s32 weapon_idx = static_cast<s32>(*detail::ptrOf(mWeaponIdx_s));
        botw::GuestLocal<HorseRideLoopAttackOffParam> off{};
        off->field00 = 1u;
        off->field04 = 0u;
        off->field08 = k_f;
        off->field0c = k_f;
        off->field10 = -1;
        off->flag14 = 0u;
        off->field18 = 1u;
        off->field1c = 1u;
        off->field20 = 0u;
        off->field24 = 1u;
        off->flag28 = 0u;
        botw::abi::call<void>(0x0294cbccu, actor, weapon_idx, off.ptr());
    }

    const s32 state = detail::readField<s32>(this, 0x44);
    if (state == 0) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x38));
        const f32 loop_time = static_cast<f32>(static_cast<s32>(*detail::ptrOf(mLoopAttackTime_s)));
        const f32 elapsed = detail::readField<f32>(this, 0x38);
        if (elapsed > loop_time ||
            (detail::readBool(*detail::ptrOf(mIsFinishByAtHit_s)) &&
             (botw::abi::call<u32>(0x02c19940u, detail::ptrOf(mActor)) != 0u ||
              botw::abi::call<u32>(0x02299290u, this) != 0u ||
              botw::abi::call<u32>(0x02299364u, this) != 0u))) {
            botw::abi::call<void>(0x02299208u, this);
        }
    } else if (state == 1) {
        if (botw::abi::call<u32>(0x02296aa0u, this) != 0u) {
            detail::setFinished(this);
        }
    }
}

BOTW_EXPORT(0x02299170, &HorseRideLoopAttack::enter_);
BOTW_EXPORT(0x02299374, &HorseRideLoopAttack::calc_);
BOTW_EXPORT(0x0229982c, &HorseRideLoopAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02299118, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02296800u>);
BOTW_EXPORT(0x0229916c, &HorseRideLoopAttack::init_);
BOTW_EXPORT(0x0229963c, &HorseRideLoopAttack::loadParams_);

} // namespace uking::action
