// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenPickup.h"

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

BOTW_EXPORT(0x023540b4, &OpenPickup::loadParams_);

BOTW_EXPORT(0x02353fec, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02354040, &OpenPickup::init_);
BOTW_EXPORT(0x023540ac, &OpenPickup::calc_);
BOTW_EXPORT(0x023540b0, &OpenPickup::leave_);
BOTW_EXPORT(0x02354978, &OpenPickup::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
