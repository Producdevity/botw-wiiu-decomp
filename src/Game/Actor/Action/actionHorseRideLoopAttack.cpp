// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideLoopAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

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

BOTW_EXPORT(0x02299170, &HorseRideLoopAttack::enter_);
BOTW_EXPORT(0x0229982c, &HorseRideLoopAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02299118, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02296800u>);
BOTW_EXPORT(0x0229916c, &HorseRideLoopAttack::init_);
BOTW_EXPORT(0x0229963c, &HorseRideLoopAttack::loadParams_);

} // namespace uking::action
