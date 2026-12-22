// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwitchPlayerEquipment.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void initDefaultSafeString(sead::SafeString* str) {
#if BOTW_GUEST_LAYOUT
    str->mStringTop = gptr<const char>::from_raw(0x10263a00u);
    str->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#else
    str->mStringTop = "";
#endif
}

} // namespace

SwitchPlayerEquipment* SwitchPlayerEquipment::construct(SwitchPlayerEquipment* self,
                                                        const InitArg* arg) {
    if (!self) {
        self = static_cast<SwitchPlayerEquipment*>(detail::allocObject(0x64u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100ae5bcu);
    self->mUnequipWeapon_d = nullptr;
    self->mUnequipArmorHead_d = nullptr;
    self->mUnequipBow_d = nullptr;
    self->mUnequipArmorUpper_d = nullptr;
    self->mUnequipArmorLower_d = nullptr;
    self->mUnequipShield_d = nullptr;
    initDefaultSafeString(&self->mPorchItemName_Weapon_d);
    initDefaultSafeString(&self->mPorchItemName_Shield_d);
    initDefaultSafeString(&self->mPorchItemName_Bow_d);
    initDefaultSafeString(&self->mPorchItemName_ArmorHead_d);
    initDefaultSafeString(&self->mPorchItemName_ArmorUpper_d);
    initDefaultSafeString(&self->mPorchItemName_ArmorLower_d);
    initDefaultSafeString(&self->mPorchItemName_Arrow_d);
    self->mFlag61 = 0u;
    self->mFlag60 = 0u;
    return self;
}

bool SwitchPlayerEquipment::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void SwitchPlayerEquipment::leave_() {}

void SwitchPlayerEquipment::loadParams_() {
    getDynamicParam(&mUnequipWeapon_d, "UnequipWeapon");
    getDynamicParam(&mUnequipShield_d, "UnequipShield");
    getDynamicParam(&mUnequipBow_d, "UnequipBow");
    getDynamicParam(&mUnequipArmorHead_d, "UnequipArmorHead");
    getDynamicParam(&mUnequipArmorUpper_d, "UnequipArmorUpper");
    getDynamicParam(&mUnequipArmorLower_d, "UnequipArmorLower");
    getDynamicParam(&mPorchItemName_Weapon_d, "PorchItemName_Weapon");
    getDynamicParam(&mPorchItemName_Shield_d, "PorchItemName_Shield");
    getDynamicParam(&mPorchItemName_Bow_d, "PorchItemName_Bow");
    getDynamicParam(&mPorchItemName_ArmorHead_d, "PorchItemName_ArmorHead");
    getDynamicParam(&mPorchItemName_ArmorUpper_d, "PorchItemName_ArmorUpper");
    getDynamicParam(&mPorchItemName_ArmorLower_d, "PorchItemName_ArmorLower");
    getDynamicParam(&mPorchItemName_Arrow_d, "PorchItemName_Arrow");
}

bool SwitchPlayerEquipment::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ab14u, 0x1048ab18u, 0x100ae3e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ae3d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ae3c8u>>(type);
}

void SwitchPlayerEquipment::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    u8 val_3 = detail::readField<u8>(this, 0x60);
    if (val_3 != 0) {
        detail::writeField<u8>(this, 0x60, static_cast<u8>(0u));
        return;
    }
    auto* gval_4 = detail::readGlobalPtr(0x10463708u);
    u32 res_5 = botw::abi::call<u32>(0x02a155e0u, gval_4);
    if (res_5 == 0) {
        return;
    }
    u8 val_6 = detail::readField<u8>(this, 0x61);
    if (val_6 != 0) {
        detail::setFinished(this);
        return;
    } else {
        auto* gval_7 = detail::readGlobalPtr(0x10463f38u);
        u32 res_8 = botw::abi::call<u32>(0x02d497c4u, gval_7);
        if (res_8 == 0) {
            detail::writeField<u8>(this, 0x61, static_cast<u8>(1u));
            detail::setFinished(this);
            return;
        } else {
            botw::abi::call<void>(0x030bb668u, (res_8 + 0x858u));
            u32 val_9 = detail::readField<u32>(detail::globalPtr((res_8 + 0x858u)), 0x3c);
            detail::writeField<u32>(detail::globalPtr((res_8 + 0x858u)), 0x3c,
                                    static_cast<u32>((val_9 | 0x20u)));
            botw::abi::call<void>(0x030bb69cu, (res_8 + 0x858u));
            detail::writeField<u8>(this, 0x61, static_cast<u8>(1u));
            detail::setFinished(this);
            return;
        }
    }
}

BOTW_EXPORT(0x02415408, &SwitchPlayerEquipment::construct);
BOTW_EXPORT(0x02415590, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024155e4, &SwitchPlayerEquipment::init_);
BOTW_EXPORT(0x02416004, &SwitchPlayerEquipment::calc_);
BOTW_EXPORT(0x024160f8, &SwitchPlayerEquipment::leave_);
BOTW_EXPORT(0x024160fc, &SwitchPlayerEquipment::loadParams_);
BOTW_EXPORT(0x02417670, &SwitchPlayerEquipment::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
