// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenPorch.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool OpenPorch::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a044u, 0x1048a048u, 0x1008d054u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008d044u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008d034u>>(type);
}

bool OpenPorch::init_(sead::Heap* heap) { return true; }

void OpenPorch::leave_() {}

void OpenPorch::loadParams_() { getDynamicParam(&mRockCategory_d, "RockCategory"); }

void OpenPorch::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x14, static_cast<u8>(0u));
    detail::writeField<u8>(this, 0x15, static_cast<u8>(0u));
}

void OpenPorch::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    u8 val_3 = detail::readField<u8>(this, 0x14);
    if (val_3 == 0) {
        u8 val_4 = detail::readField<u8>(this, 0x15);
        if (val_4 == 0) {
            u32 val_5 = detail::readField<u32>(detail::ptrOf(mRockCategory_d), 0x0);
            if (static_cast<s32>(val_5) == -1) {
                botw::abi::call<void>(0x0307ceacu, nullptr);
                detail::writeField<u8>(this, 0x15, static_cast<u8>(1u));
                return;
            } else {
                botw::abi::call<void>(0x0307cf00u, val_5);
                detail::writeField<u8>(this, 0x15, static_cast<u8>(1u));
                return;
            }
        } else {
            u32 res_6 = botw::abi::call<u32>(0x0307cf5cu, res_2);
            if (res_6 == 0) {
                return;
            }
            detail::writeField<u8>(this, 0x14, static_cast<u8>(1u));
            return;
        }
    } else {
        u32 res_7 = botw::abi::call<u32>(0x0307cf5cu, res_2);
        if (res_7 != 0) {
            return;
        }
        detail::setFinished(this);
        return;
    }
}

BOTW_EXPORT(0x02354b04, &OpenPorch::enter_);
BOTW_EXPORT(0x02354b14, &OpenPorch::calc_);
BOTW_EXPORT(0x023551fc, &OpenPorch::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02354aa8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02354afc, &OpenPorch::init_);
BOTW_EXPORT(0x02354c08, &OpenPorch::leave_);
BOTW_EXPORT(0x02354c0c, &OpenPorch::loadParams_);

} // namespace uking::action
