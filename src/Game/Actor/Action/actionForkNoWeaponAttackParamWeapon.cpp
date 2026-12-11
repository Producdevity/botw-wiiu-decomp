// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNoWeaponAttackParamWeapon.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkNoWeaponAttackParamWeapon::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mAtkBodyName_s, "AtkBodyName");
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
}

bool ForkNoWeaponAttackParamWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488cb0u, 0x10488cb4u, 0x10057520u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10057510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10057500u>>(type);
}

void ForkNoWeaponAttackParamWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

void ForkNoWeaponAttackParamWeapon::calc_() {
    botw::GuestLocal<sead::SafeString> event_name(detail::globalPtr<const char>(0x10263a00u));
    const s32 target_bone = static_cast<s32>(*detail::ptrOf(mTargetBone_s));
    const s32 seq_bank = static_cast<s32>(*detail::ptrOf(mSeqBank_s));
    if (botw::abi::call<u32>(0x02953430u, detail::ptrOf(mActor), event_name.ptr(), target_bone,
                             seq_bank) != 0) {
        auto* weapon = botw::abi::call<void*>(0x0294d734u, detail::ptrOf(mActor),
                                              static_cast<s32>(*detail::ptrOf(mWeaponIdx_s)));
        if (weapon == nullptr)
            return;

        botw::GuestLocal<be<u32>> intensity(0u);
        const u32 raw_int = static_cast<u32>(*detail::ptrOf(mAttackIntensity_s));
        if (raw_int >= 1u && raw_int <= 3u) {
            *intensity = static_cast<u32>(detail::readGlobal<u8>(0x10057533u + raw_int));
        }

        auto* sensor = botw::abi::call<void*>(0x02c199c0u, detail::ptrOf(mActor));
        const u32 at_type = botw::abi::call<u32>(0x024a03dcu, weapon);
        const u32 at_attr = botw::abi::call<u32>(0x024a03fcu, weapon, intensity.ptr());
        const u32 at_dmg = botw::abi::call<u32>(0x0249f908u, weapon, detail::ptrOf(mActor));
        const f32 at_pwr_f = botw::abi::call<f32>(0x024a0578u, weapon, intensity.ptr());
        const s32 at_pwr = static_cast<s32>(at_pwr_f);
        const u32 at_imp = botw::abi::call<u32>(0x024a0600u, weapon, intensity.ptr());
        const u32 at_dir = botw::abi::call<u32>(0x02c1aa44u, event_name.ptr());
        botw::abi::call<void>(0x02c14f90u, sensor, at_type, at_attr, at_dmg, at_pwr, at_imp, 1u,
                              at_dir, detail::readGlobal<f32>(0x10057530u));

        auto* actor2 = detail::ptrOf(mActor);
        auto* group_key = botw::abi::call<sead::SafeString*>(0x02c1960cu);
        detail::vcallAt<void>(group_key, 0x04, 0x1c);
        detail::vcallAt<void>(&mAtkBodyName_s, 0x04, 0x1c);
        auto* body =
            botw::abi::call<void*>(0x037a7f44u, actor2, group_key->cstr(), mAtkBodyName_s.cstr());
        botw::abi::call<void>(0x02c199ecu, body, 0u);
        return;
    }

    const s32 target_bone2 = static_cast<s32>(*detail::ptrOf(mTargetBone_s));
    const s32 seq_bank2 = static_cast<s32>(*detail::ptrOf(mSeqBank_s));
    if (botw::abi::call<u32>(0x02953484u, detail::ptrOf(mActor), 0u, target_bone2, seq_bank2) !=
        0) {
        auto* actor2 = detail::ptrOf(mActor);
        auto* group_key = botw::abi::call<sead::SafeString*>(0x02c1960cu);
        detail::vcallAt<void>(group_key, 0x04, 0x1c);
        detail::vcallAt<void>(&mAtkBodyName_s, 0x04, 0x1c);
        auto* body =
            botw::abi::call<void*>(0x037a7f44u, actor2, group_key->cstr(), mAtkBodyName_s.cstr());
        botw::abi::call<void>(0x02c19bfcu, body);
    }
}

BOTW_EXPORT(0x022186a4, &ForkNoWeaponAttackParamWeapon::enter_);
BOTW_EXPORT(0x022186b4, &ForkNoWeaponAttackParamWeapon::calc_);
BOTW_EXPORT(0x02218648, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02218950, &ForkNoWeaponAttackParamWeapon::loadParams_);
BOTW_EXPORT(0x02218cec, &ForkNoWeaponAttackParamWeapon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
