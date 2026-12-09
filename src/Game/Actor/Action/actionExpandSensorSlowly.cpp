// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionExpandSensorSlowly.h"

namespace uking::action {

bool ExpandSensorSlowly::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f18u, 0x10486f14u, 0x1000d81cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000d80cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000d7fcu>>(type);
}

void ExpandSensorSlowly::leave_() { botw::abi::tail_call<void>(0x0207971cu, this); }

void ExpandSensorSlowly::loadParams_() {
    getStaticParam(&mAtkAttrType_s, "AtkAttrType");
    getStaticParam(&mAtkType_s, "AtkType");
    getStaticParam(&mOffLength_s, "OffLength");
    getStaticParam(&mOnLength_s, "OnLength");
    getStaticParam(&mAtExpandStep_s, "AtExpandStep");
}

BOTW_EXPORT(0x0207a5c8, &ExpandSensorSlowly::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0207a3dc, &ExpandSensorSlowly::leave_);
BOTW_EXPORT(0x0207a3e0, &ExpandSensorSlowly::loadParams_);

} // namespace uking::action
