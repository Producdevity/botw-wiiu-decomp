// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenPickup.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void OpenPickup::loadParams_() {
    getDynamicParam(&mIsAddPorch_d, "IsAddPorch");
    getDynamicParam(&mPorchItemName_d, "PorchItemName");
}

bool OpenPickup::init_(sead::Heap* heap) { return true; }

void OpenPickup::calc_() {}

void OpenPickup::leave_() {}

bool OpenPickup::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a03cu, 0x1048a040u, 0x1008cef4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008cee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008ced4u>>(type);
}

void OpenPickup::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsAddPorch_d), 0x0);
    if (val_1 == 0) {
        botw::abi::call<void>(0x03073c2cu, &mPorchItemName_d);
        detail::setFinished(this);
        mFlags.set(Flag_Changeable);
        return;
    }
    botw::abi::call<void>(0x0339c378u, nullptr, &mPorchItemName_d);
    botw::abi::call<void>(0x03073c2cu, &mPorchItemName_d);
    detail::setFinished(this);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02354048, &OpenPickup::enter_);
BOTW_EXPORT(0x023540b4, &OpenPickup::loadParams_);

BOTW_EXPORT(0x02353fec, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02354040, &OpenPickup::init_);
BOTW_EXPORT(0x023540ac, &OpenPickup::calc_);
BOTW_EXPORT(0x023540b0, &OpenPickup::leave_);
BOTW_EXPORT(0x02354978, &OpenPickup::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
