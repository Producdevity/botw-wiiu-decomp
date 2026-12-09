// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetRequestAttention.h"

namespace uking::action {

bool SetRequestAttention::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a54cu, 0x1048a550u, 0x1009c264u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009c254u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009c244u>>(type);
}

bool SetRequestAttention::init_(sead::Heap* heap) { return true; }

void SetRequestAttention::leave_() {}

void SetRequestAttention::loadParams_() {
    getStaticParam(&mIsOn_s, "IsOn");
    getStaticParam(&mIsAll_s, "IsAll");
    getStaticParam(&mAttName_s, "AttName");
}

void SetRequestAttention::calc_() {}

BOTW_EXPORT(0x023a9200, &SetRequestAttention::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023a8f90, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a8fe4, &SetRequestAttention::init_);
BOTW_EXPORT(0x023a9088, &SetRequestAttention::leave_);
BOTW_EXPORT(0x023a908c, &SetRequestAttention::loadParams_);

BOTW_EXPORT(0x023a9084, &SetRequestAttention::calc_);

} // namespace uking::action
