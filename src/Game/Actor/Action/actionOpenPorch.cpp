// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenPorch.h"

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

BOTW_EXPORT(0x023551fc, &OpenPorch::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02354aa8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02354afc, &OpenPorch::init_);
BOTW_EXPORT(0x02354c08, &OpenPorch::leave_);
BOTW_EXPORT(0x02354c0c, &OpenPorch::loadParams_);

} // namespace uking::action
