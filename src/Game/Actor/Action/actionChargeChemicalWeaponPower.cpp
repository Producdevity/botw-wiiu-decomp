// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChargeChemicalWeaponPower.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ChargeChemicalWeaponPower::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e1cu, 0x10486e20u, 0x1000bb18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486e14u, 0x10486e18u, 0x1000bb08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000baf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000bae8u>>(type);
}

bool ChargeChemicalWeaponPower::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02091a48u, this, heap);
}
void ChargeChemicalWeaponPower::leave_() { botw::abi::tail_call<void>(0x02091a6cu, this); }
void ChargeChemicalWeaponPower::loadParams_() { botw::abi::tail_call<void>(0x02091a70u, this); }

void ChargeChemicalWeaponPower::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02091a50u, this);
    auto* gval_1 = detail::readGlobalPtr(0x10486440u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104864a4u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x970);
        if (val_3 == 0) {
            return;
        }
        u8 val_4 = detail::readField<u8>(detail::globalPtr(val_3), 0x10);
        detail::writeField<u8>(detail::globalPtr(val_3), 0x10,
                               static_cast<u8>((val_4 & 0xffffffefu)));
        return;
    } else {
        detail::writeGlobal<u32>(0x10486440u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104864a4u, static_cast<u32>(0x1000bb48u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_5 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104864a4u));
        if (res_5 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0x970);
        if (val_6 == 0) {
            return;
        }
        u8 val_7 = detail::readField<u8>(detail::globalPtr(val_6), 0x10);
        detail::writeField<u8>(detail::globalPtr(val_6), 0x10,
                               static_cast<u8>((val_7 & 0xffffffefu)));
        return;
    }
}

BOTW_EXPORT(0x0206fe1c, &ChargeChemicalWeaponPower::enter_);
BOTW_EXPORT(0x0206fe18, &ChargeChemicalWeaponPower::init_);
BOTW_EXPORT(0x020700f4, &ChargeChemicalWeaponPower::leave_);
BOTW_EXPORT(0x020700f8, &ChargeChemicalWeaponPower::loadParams_);
BOTW_EXPORT(0x0206fdc4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020919f4u>);
BOTW_EXPORT(0x020703c4, &ChargeChemicalWeaponPower::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0206fd60,
            &constructActionWithPad<ChargeChemicalWeaponPower, 0x1000bb74u, 0x02091988u, 0x4u>);

} // namespace uking::action
