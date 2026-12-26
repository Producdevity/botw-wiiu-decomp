// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkLynelDrawWeapon.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkLynelDrawWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c08u, 0x10488c0cu, 0x10055900u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100558f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100558e0u>>(type);
}

bool ForkLynelDrawWeapon::init_(sead::Heap* heap) { return true; }

void ForkLynelDrawWeapon::leave_() {}

void ForkLynelDrawWeapon::loadParams_() {
    getStaticParam(&mWeaponIdx0_s, "WeaponIdx0");
    getStaticParam(&mWeaponIdx1_s, "WeaponIdx1");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mASWeaponIdx_s, "ASWeaponIdx");
    getStaticParam(&mASName_s, "ASName");
}

void ForkLynelDrawWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    if (val_1 == 0) {
        detail::setFailed(this);
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mASWeaponIdx_s), 0x0);
    u32 res_3 = botw::abi::call<u32>(0x0294d734u, detail::ptrOf(mActor), val_2);
    if (res_3 == 0) {
        detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mSeqBank_s), 0x0);
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mTargetBone_s), 0x0);
        u32 val_6 = detail::readField<u32>(this, 0x24);
        botw::abi::call<void>(0x037946f0u, this, val_6, 0u, val_5, val_4, -1.0f);
        return;
    }
    u32 res_7 = botw::abi::call<u32>(0x03798bf0u, res_3);
    botw::abi::call<void>(0x0370ee34u, val_1, 0x2cu, res_7, 0x0u);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_8 = detail::readField<u32>(detail::ptrOf(mSeqBank_s), 0x0);
    u32 val_9 = detail::readField<u32>(detail::ptrOf(mTargetBone_s), 0x0);
    u32 val_10 = detail::readField<u32>(this, 0x24);
    botw::abi::call<void>(0x037946f0u, this, val_10, 0u, val_9, val_8, -1.0f);
}

void ForkLynelDrawWeapon::calc_() {
    const u32 as_list = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    if (as_list == 0) {
        detail::setFailed(this);
        return;
    }

    const u32 weapon =
        botw::abi::call<u32>(0x0294d734u, detail::ptrOf(mActor), static_cast<s32>(*mASWeaponIdx_s));
    if (weapon != 0) {
        const u32 value = botw::abi::call<u32>(0x03798bf0u, weapon);
        botw::abi::call<void>(0x0370ee34u, as_list, 0x2cu, value, 0u);
    }

    if (botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 0x53u, 0u,
                             static_cast<s32>(*mTargetBone_s),
                             static_cast<s32>(*mSeqBank_s)) != 0) {
        const s32 first_weapon = *mWeaponIdx0_s;
        if (first_weapon >= 0)
            botw::abi::call<void>(0x02950b50u, detail::ptrOf(mActor), first_weapon);
        const s32 second_weapon = *mWeaponIdx1_s;
        if (second_weapon >= 0)
            botw::abi::call<void>(0x02950b50u, detail::ptrOf(mActor), second_weapon);
    }

    if (botw::abi::call<bool>(0x03794838u, this, static_cast<s32>(*mTargetBone_s),
                              static_cast<s32>(*mSeqBank_s)))
        detail::setFinished(this);
}

BOTW_EXPORT(0x0221214c, &ForkLynelDrawWeapon::enter_);
BOTW_EXPORT(0x02212214, &ForkLynelDrawWeapon::calc_);
BOTW_EXPORT(0x022126e0, &ForkLynelDrawWeapon::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022120f0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02212144, &ForkLynelDrawWeapon::init_);
BOTW_EXPORT(0x02212320, &ForkLynelDrawWeapon::leave_);
BOTW_EXPORT(0x02212324, &ForkLynelDrawWeapon::loadParams_);

} // namespace uking::action
